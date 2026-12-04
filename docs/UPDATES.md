# Update channel

Qanat checks a small signed file on a server you control. This page explains how it works and how to publish a release.

## How the app decides

1. At start-up and every 6 hours the app downloads `manifest.json` and `manifest.json.sig` from the first working address in `UPDATE_BASE_URLS` (a comma separated list of HTTPS mirrors).
2. It verifies the Ed25519 signature with the public key built into the app. A manifest without a valid signature is ignored.
3. If `version` is newer than the installed version:
   - the update dialog opens once per day, with the description, new features, improvements and bug fixes from the manifest;
   - for a `required` update, the first time the app sees that version starts the grace period (`grace_days`, default 10);
   - when the grace period ends, connecting is paused and the update page opens instead. The user can still open the app and install the update.
4. The installer is downloaded over HTTPS and its SHA-256 must match the value inside the signed manifest. A mismatch deletes nothing, installs nothing and shows a download error.
5. If no mirror can be reached the app keeps working. A grace period that already ended stays in force.

This is a policy gate for normal users. Because the source code is open, anyone can compile a build without it.

## One-time setup

### 1. Create the signing key

```bash
pip install cryptography
python tools/update_server/release_tool.py keygen
```

This writes `update_private.key` and prints a public key.

- Keep `update_private.key` on your own computer only. It is ignored by Git. Back it up somewhere safe: if you lose it, existing installs cannot trust new updates.
- Put the **public key** into the GitHub repository secret `UPDATE_PUBLIC_KEY` (Settings, Secrets and variables, Actions, Secrets).

### 2. Choose where the files live

Any HTTPS static hosting works. Put the files in a folder such as `https://updates.nettfreedaily.xyz/qanat/`. Add the address to the repository variable `UPDATE_BASE_URLS` (Settings, Secrets and variables, Actions, Variables). Use two addresses separated by a comma if you can (for example your VPS and GitHub Pages) so a blocked mirror does not stop updates:

```
https://updates.nettfreedaily.xyz/qanat,https://ahoracapzy.github.io/qanat-updates
```

Example nginx server block for a VPS:

```nginx
server {
    listen 443 ssl http2;
    server_name zimobyte.shop;
    ssl_certificate     /etc/letsencrypt/live/zimobyte.shop/fullchain.pem;
    ssl_certificate_key /etc/letsencrypt/live/zimobyte.shop/privkey.pem;

    root /var/www;
    location /updates/qanat/ {
        add_header Cache-Control "no-cache";
        add_header X-Content-Type-Options nosniff;
        try_files $uri =404;
    }
}
```

Get the certificate with `certbot --nginx -d zimobyte.shop`.

## Publishing a release

1. Build and publish the installers by pushing a tag, for example `git tag v1.0.1.0 && git push origin v1.0.1.0`. The release workflow builds them and attaches them to a GitHub Release.
2. Download the installers from that release into one folder.
3. Write the release notes in `notes.json`:

```json
{
  "description": "Faster reconnects and a new server list.",
  "tags": ["security", "performance"],
  "new_features": ["Signed in-app updates"],
  "improvements": ["Faster start-up"],
  "bug_fixes": ["Fixed a crash when importing a key"]
}
```

4. Create the signed manifest. `--required` makes the update mandatory after the grace period. Leave it out for an optional update.

```bash
python tools/update_server/release_tool.py publish \
  --version 1.0.1.0 \
  --files-url https://updates.nettfreedaily.xyz/qanat/files \
  --windows Qanat_1.0.1.0_windows_x64.exe \
  --linux Qanat_1.0.1.0_linux_x64.run \
  --required --grace-days 10 \
  --notes notes.json
```

5. Upload the content of the `dist` folder (`manifest.json`, `manifest.json.sig`, `files/`) to the server folder. Upload `manifest.json` last, so clients never see a manifest that points to a file that is not there yet.
6. Check it:

```bash
python tools/update_server/release_tool.py verify --public-key <your public key> --manifest dist/manifest.json
```

To give users 20 days, use `--grace-days 20`.

## Hosting the updates on your own server

The update channel does not need GitHub. The app only talks to the addresses in `UPDATE_BASE_URLS`,
so updates keep reaching users even if the repository is unavailable. The installers are built by
GitHub Actions, but once you have them, publishing and serving them is entirely on your server.

**One-time server setup.** Debian or Ubuntu, with a domain whose A record points at the server:

```bash
scp tools/update_server/setup_vps.sh root@YOUR_SERVER:/root/
ssh root@YOUR_SERVER "bash /root/setup_vps.sh updates.example.com root you@example.com"
```

It installs nginx and a free certificate, serves the folder read-only, and **refuses to run if
port 80 or 443 is already used by something else**. A VPN server usually uses 443. In that case use
another server for updates, or any static HTTPS hosting.

**Publishing a release** (after `release_tool.py publish`, see below):

```bash
PUBLIC_KEY=$(python tools/update_server/release_tool.py pubkey) \
BASE_URL=https://updates.example.com/qanat \
bash tools/update_server/deploy.sh dist root@YOUR_SERVER /var/www/updates/qanat
```

`deploy.sh` checks the signature and every installer's SHA-256 before uploading, uploads the
installers first and the manifest last, and finally downloads the manifest from the public address
to confirm the server serves it.

**Check your key before you build a release.** The public key is built into the app. If it does not
belong to your `update_private.key`, installed apps will refuse every update and the only fix is to
reinstall. `python tools/preflight.py` compares the two when the key file is next to it.

## Manifest format

| Field | Meaning |
|---|---|
| `version` | New version, for example `1.0.1.0` |
| `required` | `true` makes the update mandatory after the grace period |
| `grace_days` | Days of daily reminders before connecting is paused (0 to 365) |
| `description`, `tags`, `new_features`, `improvements`, `bug_fixes` | Text shown in the update dialog |
| `downloads.windows / macos / linux` | `url` (HTTPS), `sha256`, `size` of the installer |
| `release_page` | Page opened for platforms that update by store or download page |

## Self-test

`tools/update_server/selftest/verify_test.cpp` runs the same C++ verification code the app uses against a manifest signed by the Python tool. The GitHub workflow `Update channel self-test` runs it on every change to the update code.
