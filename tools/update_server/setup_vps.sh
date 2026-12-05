#!/usr/bin/env bash
# One-time setup of a small, locked-down update server on a Debian or Ubuntu VPS.
#
#   sudo bash setup_vps.sh updates.example.com [upload-user] [admin-email]
#
# What it does: installs nginx and certbot, serves /var/www/updates over HTTPS (read only,
# no directory listing), gets a free certificate, and makes upload-user the owner of the
# folder so deploy.sh can upload without root.
#
# Before you run it, the domain must already point to this server (an A record).
#
# SAFETY: it refuses to run if something other than nginx already uses port 80 or 443.
# A VPN server often uses 443. Taking that port would break the VPN.
set -euo pipefail

domain="${1:-}"
upload_user="${2:-${SUDO_USER:-root}}"
email="${3:-}"
slug="${SLUG:-qanat}"
webroot="/var/www/updates"

fail() { echo "ERROR: $*" >&2; exit 1; }

[ "$(id -u)" -eq 0 ] || fail "Run this as root (sudo bash $0 ...)."
[ -n "$domain" ] || fail "Usage: sudo bash $0 updates.example.com [upload-user] [admin-email]"
case "$domain" in *[!A-Za-z0-9.-]*|.*|*.) fail "That does not look like a domain name." ;; esac
case "$slug" in *[!a-z0-9-]*|'') fail "SLUG may only contain a-z, 0-9 and -" ;; esac
id "$upload_user" >/dev/null 2>&1 || fail "The user '$upload_user' does not exist."
command -v apt-get >/dev/null 2>&1 || fail "This script supports Debian and Ubuntu (apt-get) only."

# Refuse to take over a port that another service (for example a VPN) already uses.
# This uses bash's own /dev/tcp, so it does not depend on ss or netstat being installed.
port_in_use() { (exec 3<>"/dev/tcp/127.0.0.1/$1") 2>/dev/null; }
for p in ${CHECK_PORTS:-80 443}; do
    if port_in_use "$p" && ! pgrep -x nginx >/dev/null 2>&1; then
        fail "Port $p is already used by another program (not nginx). A VPN server often uses 443. Use a different server for updates, or free the port first."
    fi
done

# If nginx already serves this domain (a server that hosts other projects), do not add a second,
# conflicting site. The existing one only needs a new folder.
NGINX_BIN="${NGINX_BIN:-nginx}"
if command -v "$NGINX_BIN" >/dev/null 2>&1; then
    if "$NGINX_BIN" -T 2>/dev/null | grep -Eq "^[[:space:]]*server_name[^;]*[[:space:]]${domain//./\\.}[[:space:];]"; then
        cat >&2 <<MSG

nginx on this server already answers for ${domain}. Running this script would add a second,
conflicting site, so it stops here and changes nothing.

Use the existing site instead:
  1. See which folder it serves:   nginx -T | grep -B2 -A12 "server_name.*${domain}"
  2. Create the folder inside it:  mkdir -p <that folder>/${slug}/files
  3. Upload with deploy.sh to:     <that folder>/${slug}
The update address stays  https://${domain}/${slug}
MSG
        exit 1
    fi
fi

echo "Installing nginx and certbot..."
DEBIAN_FRONTEND=noninteractive apt-get update -y
DEBIAN_FRONTEND=noninteractive apt-get install -y nginx certbot python3-certbot-nginx

mkdir -p "$webroot/$slug/files"
chown -R "$upload_user":"$upload_user" "$webroot"
chmod -R u=rwX,go=rX "$webroot"

conf="/etc/nginx/conf.d/${slug}-updates.conf"
cat > "$conf" <<NGINX
limit_req_zone \$binary_remote_addr zone=${slug}_updates:10m rate=20r/s;

server {
    listen 80;
    listen [::]:80;
    server_name ${domain};

    server_tokens off;
    root ${webroot};

    location /${slug}/ {
        limit_req zone=${slug}_updates burst=40 nodelay;
        limit_except GET HEAD { deny all; }
        autoindex off;
        add_header Cache-Control "no-cache";
        add_header X-Content-Type-Options "nosniff" always;
        try_files \$uri =404;
    }

    location / {
        return 404;
    }
}
NGINX

nginx -t
systemctl enable --now nginx
systemctl reload nginx

echo "Requesting a certificate for ${domain}..."
certbot_args=(--nginx -d "$domain" --non-interactive --agree-tos --redirect)
if [ -n "$email" ]; then
    certbot_args+=(-m "$email")
else
    certbot_args+=(--register-unsafely-without-email)
fi
certbot "${certbot_args[@]}"

echo
echo "Done. Your update address is:  https://${domain}/${slug}"
echo "Upload releases with:          deploy.sh dist ${upload_user}@${domain} ${webroot}/${slug}"
