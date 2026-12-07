<p align="center">
  <img src="brand/assets/banner.png" alt="Qanat - free self-hosted VPN client for Windows and Linux" width="100%">
</p>

<p align="center">
  <a href="https://github.com/ahoracapzy/Qanat/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/ahoracapzy/Qanat?color=8B5CF6&label=release&style=for-the-badge"></a>
  <a href="LICENSE"><img alt="License GPL-3.0" src="https://img.shields.io/badge/license-GPL--3.0-C4B5FD?style=for-the-badge"></a>
  <img alt="Platforms: Windows and Linux" src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux-4F46E5?style=for-the-badge">
</p>

<p align="center"><a href="#lang-en">English</a> &nbsp;|&nbsp; <a href="#lang-es">Español</a> &nbsp;|&nbsp; <a href="#lang-fr">Français</a> &nbsp;|&nbsp; <a href="#lang-ru">Русский</a> &nbsp;|&nbsp; <a href="#lang-uk">Українська</a> &nbsp;|&nbsp; <a href="#lang-ar">العربية</a> &nbsp;|&nbsp; <a href="#lang-ur">اردو</a> &nbsp;|&nbsp; <a href="#lang-hi">हिन्दी</a> &nbsp;|&nbsp; <a href="#lang-id">Bahasa Indonesia</a> &nbsp;|&nbsp; <a href="#lang-ko">한국어</a> &nbsp;|&nbsp; <a href="#lang-th">ไทย</a> &nbsp;|&nbsp; <a href="#lang-my">မြန်မာ</a> &nbsp;|&nbsp; <a href="#lang-zh">中文</a> &nbsp;|&nbsp; <a href="#lang-fa">فارسی</a></p>

<a id="lang-en"></a>

# Qanat: free self-hosted VPN client for Windows and Linux

**Qanat is a free, open-source VPN client for Windows and Linux that installs a VPN on your own server (VPS) over SSH and connects to it with AmneziaWG and other protocols. It is built for networks that block or throttle VPNs, and it repairs itself when a blocked tunnel stops passing data.** No account, no subscription, no third-party VPN provider: your server, your keys.

Use Qanat as a self-hosted VPN app with a graphical interface, as a WireGuard client with obfuscation that resists deep packet inspection (DPI), or as a free way to bypass internet censorship with a server you control.

## Download

<p align="center">
  <a href="https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe"><img alt="Download for Windows (.exe)" src="https://img.shields.io/badge/Windows-installer%20.exe-4F46E5?style=for-the-badge&logo=windows&logoColor=white"></a>
  <a href="https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi"><img alt="Download for Windows (.msi)" src="https://img.shields.io/badge/Windows-package%20.msi-6D28D9?style=for-the-badge&logo=windows&logoColor=white"></a>
  <a href="https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run"><img alt="Download for Linux (.run)" src="https://img.shields.io/badge/Linux-installer%20.run-8B5CF6?style=for-the-badge&logo=linux&logoColor=white"></a>
</p>

Always download from this repository's [Releases page](https://github.com/ahoracapzy/Qanat/releases) and check the file before you run it (see [Verify your download](#verify-your-download)).

| Qanat at a glance | |
|---|---|
| **Price** | Free |
| **License** | GPL-3.0, open source |
| **Systems** | Windows (x64), Linux (x64) |
| **Protocols** | AmneziaWG, WireGuard, OpenVPN, XRay (VLESS with REALITY) |
| **Account needed** | No |
| **Server** | Your own VPS (Linux, SSH access), set up by the app |
| **App languages** | English · Español · Français · Русский · Українська · ‎العربية‎ · ‎اردو‎ · हिन्दी · Bahasa Indonesia · 한국어 · ไทย · မြန်မာ · 中文 · ‎فارسی‎ |
| **Updates** | Signed, delivered from a server you control |

## Why Qanat

- **Your own server.** Set up AmneziaWG (and other protocols) on a VPS from inside the app. Nothing is routed through a third party.
- **Built for restrictive networks.** AmneziaWG obfuscates WireGuard handshakes and packet sizes, so deep packet inspection has less to match on. XRay with REALITY makes VPN traffic look like ordinary web traffic.
- **Repairs itself on blocked networks (new).** Censors often let a VPN connect and then silently drop the traffic: the app says "Connected" while nothing loads. Qanat notices that no data comes back, reconnects, and if that does not help it switches to another protocol already installed on your server, then remembers what worked. Both steps can be turned off. See [Smart connection](#smart-connection-stays-online-on-blocked-networks).
- **Live traffic (new).** Download and upload speed, data used and connection time on the home screen.
- **Updates from your own server (new).** The update channel runs on a server you control, not on GitHub, so updates keep working if the repository is ever unavailable. See [docs/UPDATES.md](docs/UPDATES.md).
- **Split tunneling.** Send only the apps or sites you choose through the VPN.
- **KillSwitch.** Blocks network traffic when the VPN is not connected.
- **Share access safely.** Connect with a `vpn://` key, a config file or a QR code, and give other people access without giving them admin rights.
- **Signed updates.** The app verifies an Ed25519 signature and a SHA-256 checksum and never installs an unsigned file.
- **14 languages** and a dark violet interface.

## Who is it for?

- People on networks that block or throttle VPNs and plain WireGuard, including countries with heavy internet filtering such as Iran, Russia and China, who want a VPN on a server they control.
- Anyone who runs a VPS and wants a graphical app instead of editing config files.
- Families, friends and small teams who share one server and need to hand out access safely.
- People who do not want a subscription, an account or a provider that can see their traffic.

## Quick start

You need a VPS (any Linux server you can log in to over SSH) and the Qanat installer.

1. **Install Qanat** from the [latest release](https://github.com/ahoracapzy/Qanat/releases/latest) and check the file ([how](#verify-your-download)).
2. **Add your server.** Choose **Self-hosted VPN**, enter the server IP, the SSH user and the password or key. Qanat installs the VPN over SSH. Or paste a `vpn://` key that someone shared with you.
3. **Press Connect.** Switch servers from the name at the bottom of the home screen.

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="Enter the server IP address and SSH login to set up your own VPN with Qanat" width="460"></p>
<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="Qanat connected, with live download and upload speed, data used and connection time" width="460"></p>

## Screen-by-screen guide

Every picture is numbered: the numbers match the list under it. The pictures are rendered from the app's real interface code with example data (the IP address `203.0.113.10` is a documentation example, not a real server). How they are made: [tools/screenshots](tools/screenshots/README.md).

### Add a connection (start screen)
Every connection begins here: paste a key someone shared with you, or set up your own server.
<p align="center"><img src="docs/screenshots/01-add-connection.png" alt="Add a connection (start screen) (numbered arrows)" width="620"></p>
1. Paste a `vpn://` key that someone shared with you and press **Insert**.
2. **Self-hosted VPN**: set up Qanat on your own server (VPS) from scratch.
3. **Restore from backup**: bring your servers back from a backup file.
4. **File with connection settings**: import a configuration file.
5. **QR code**: scan a code shown on another device.
6. **I have nothing**: step-by-step help to get a server.
7. The bottom bar: **Home**, **Settings** and **Add** (the plus). A **Share** tab appears when you manage a server yourself.

### Set up your server over SSH
Qanat logs in to your VPS over SSH and installs the VPN for you. You need a Linux server with a public IP address.
<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="Set up your server over SSH (numbered arrows)" width="620"></p>
1. **Server IP address.** Add `:port` if SSH does not use port 22.
2. **SSH user name**, usually `root`.
3. **Password or SSH private key.** The eye icon shows what you typed.
4. Which keys work: **ED25519** and **RSA** in PEM format, pasted with the BEGIN and END lines.
5. **How to run your VPN server**: a guide to getting a VPS and the connection details.
6. **Continue** starts the installation. The text below the button says the data you enter stays confidential.

### Home screen
One big button. The active server is at the bottom.
<p align="center"><img src="docs/screenshots/03-home.png" alt="Home screen (numbered arrows)" width="620"></p>
1. **Connect.** Tap once to connect, again to disconnect.
2. **Split tunneling** status. Tap it to choose which sites use the VPN.
3. Name of the **active server**. Tap to open the list of servers.
4. The **protocol and IP address** of the active server.
5. **Home** tab.

### Connected: live speed and data used (new)
While connected, a panel shows what is happening right now.
<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="Connected: live speed and data used (new) (numbered arrows)" width="620"></p>
1. The button shows **Connected**. Tap it to disconnect.
2. **Download** speed, and the data downloaded in this session.
3. **Upload** speed, and the data uploaded in this session.
4. **Connected** time.
5. Split tunneling status.

### Your servers
Pull the bottom panel up to see all servers. You can switch server only while disconnected.
<p align="center"><img src="docs/screenshots/05-servers.png" alt="Your servers (numbered arrows)" width="620"></p>
1. The **active server**.
2. The **protocol drop-down** for this server.
3. The selected server (filled circle).
4. The **gear** opens server settings: installed protocols, sharing access with other people, backup and removing the server.
5. Tap another server to make it the active one.

### Choose a protocol
Install more than one protocol on your server. If one is blocked on your network, Qanat can switch to another one by itself (see Smart connection below).
<p align="center"><img src="docs/screenshots/06-protocols.png" alt="Choose a protocol (numbered arrows)" width="620"></p>
1. **AmneziaWG**, the current protocol (filled circle).
2. **XRay with REALITY**: makes VPN traffic look like ordinary web traffic.
3. **OpenVPN**: the classic, widely supported protocol.
4. A **download icon** means the protocol is not installed on the server yet. Tap it to install it over SSH.

### Settings menu
<p align="center"><img src="docs/screenshots/07-settings.png" alt="Settings menu (numbered arrows)" width="620"></p>
1. **Servers**: your servers and their protocols.
2. **Connection**: DNS, split tunneling, auto-repair and KillSwitch.
3. **Application**: autostart, language and logging.
4. **Backup**: save and restore your servers.
5. **About Qanat**: contacts, version and update check.
6. **Close application** quits the app and its tray icon.

### Connection settings (new: auto-repair)
<p align="center"><img src="docs/screenshots/08-connection.png" alt="Connection settings (new: auto-repair) (numbered arrows)" width="620"></p>
1. **Use QanatDNS**: use the DNS service installed on your own server.
2. **DNS servers**: set your own DNS servers.
3. **Site-based split tunneling**: choose which sites use the VPN.
4. **App-based split tunneling** (Windows): choose which apps use the VPN.
5. **Auto-repair connection** (new): if the VPN stays connected but no data comes back, reconnect automatically.
6. **Switch protocol automatically** (new): if reconnecting does not help, try another protocol installed on your server.
7. **KillSwitch**: blocks network traffic when the VPN is not connected.

### KillSwitch
<p align="center"><img src="docs/screenshots/09-killswitch.png" alt="KillSwitch (numbered arrows)" width="620"></p>
1. The **main switch**.
2. What it does: network traffic must go through the VPN tunnel, so your IP address and DNS queries are not exposed if the connection drops.
3. **Soft KillSwitch**: internet access is blocked if the VPN disconnects unexpectedly.
4. **DNS Exceptions**: DNS servers that stay reachable while KillSwitch is active.

### DNS servers
Used when QanatDNS is not used or not installed.
<p align="center"><img src="docs/screenshots/10-dns.png" alt="DNS servers (numbered arrows)" width="620"></p>
1. **Primary DNS**.
2. **Secondary DNS**.
3. **Restore default** removes your values.
4. **Save**.

### Application settings
<p align="center"><img src="docs/screenshots/11-application.png" alt="Application settings (numbered arrows)" width="620"></p>
1. **Auto start**: open Qanat when the computer starts.
2. **Auto connect**: connect as soon as the app opens.
3. **Start minimized**: start hidden in the tray (works with Auto start).
4. **Language**: change the language of the app.
5. **Logging**: save logs you can attach to a bug report.
6. The red option removes all servers and settings from the app.

### Backup
<p align="center"><img src="docs/screenshots/12-backup.png" alt="Backup (numbered arrows)" width="620"></p>
1. Read this: the backup contains the **passwords and private keys** of your servers. Keep the file safe.
2. **Make a backup**: save the file.
3. **Restore from backup**: load a file you saved earlier.

### About
<p align="center"><img src="docs/screenshots/13-about.png" alt="About (numbered arrows)" width="620"></p>
1. The app name and logo.
2. **Telegram group**: questions and news.
3. **Support email** for reviews and bug reports.
4. **GitHub**: the source code.
5. **Website**.
6. The **installed version**, with a button that copies it.
7. **Check for updates** looks for a new version right away.
8. **Privacy Policy**.

### Update window
When a new version is published, Qanat shows this window once a day. The update is signed: the app accepts only files that really come from the Qanat developers. The release notes in this picture are an example.
<p align="center"><img src="docs/screenshots/14-update.png" alt="Update window (numbered arrows)" width="620"></p>
1. The **version**, the date and a tag.
2. **New version available.**
3. **New**: what was added.
4. **Improved**.
5. **Fixed**.
6. **Update app** downloads the installer, checks its SHA-256 and installs it. If the update is required, the window also shows how many days are left before connecting is paused.

## Smart connection: stays online on blocked networks

On networks that filter the internet, a VPN often fails quietly: it connects, the app says "Connected", and then nothing loads. Blocking also differs from one provider to the next and changes over time, so the protocol that works today at home may not work tomorrow on a mobile network.

Qanat handles this in the app, with no change on your server:

1. **Watches** how many bytes are sent and received, every second.
2. **Detects a stalled tunnel:** the app keeps sending but nothing comes back for 15 seconds (or nothing at all for 75 seconds while keep-alives go out).
3. **Reconnects once** with the same protocol.
4. **Switches protocol** if that did not help, or if the tunnel never came up within 30 seconds. It only uses protocols that are already installed and ready on the same server. It prefers a different kind of traffic first: if UDP (AmneziaWG) is dropped, it tries XRay, which looks like ordinary HTTPS.
5. **Remembers** the protocol that worked: after 45 seconds of stable use it becomes the default for that server.

Each protocol is tried at most once per attempt, and pressing Disconnect always ends the process. Settings → Connection has two switches (both on by default): **Auto-repair connection** and **Switch protocol automatically**.

What it cannot do: it does not help when everything from your server is blocked (for example when the server's IP address is blocked). XRay does not report traffic counters, so a stalled XRay tunnel is not detected, and the live speed panel shows only the time for XRay. The thresholds are design choices that were tested with simulated traffic, not yet on real censored networks. Details: [docs/SMART_CONNECT.md](docs/SMART_CONNECT.md).

## Verify your download

Each release contains a `SHA256SUMS.txt` file. Compare the checksum of the file you downloaded with the line in that file.

```powershell
# Windows (PowerShell)
Get-FileHash .\Qanat-windows_x64.exe -Algorithm SHA256
```

```bash
# Linux
sha256sum -c SHA256SUMS.txt --ignore-missing
```

The in-app updater does this check for you and also verifies a signature made with a private key that only the maintainers hold.

## Updates

The app asks the maintainers' update server for a small signed `manifest.json`. A required update shows a reminder once a day for the grace period (10 days by default). After that, connecting is paused until the app is updated. If the update server is unreachable, the app keeps working and tries again later. Details, server setup and the signing tool: [docs/UPDATES.md](docs/UPDATES.md).

## How Qanat compares

| | Qanat | Commercial VPN app | Plain WireGuard client |
|---|---|---|---|
| Server | Your own VPS | Provider's shared servers | Your own server |
| Setup | Automatic over SSH | None, but you trust the provider | Manual config files |
| Cost | Free app, you pay only for your VPS | Subscription | Free |
| Traffic obfuscation against DPI | Yes: AmneziaWG, XRay with REALITY | Varies by provider | No |
| Repairs a stalled tunnel by itself | Yes: reconnect, then switch protocol | Varies | No |
| Third-party account or logs | None | Yes | None |
| Open source | GPL-3.0 | Usually not | Yes |

## Frequently asked questions

**What is Qanat?**
A desktop VPN client for people who run their own VPN server. It sets the server up for you over SSH and then connects to it.

**Is Qanat free?**
Yes. It is open source under GPL-3.0. You only pay for your own VPS.

**How do I set up a VPN on my own server (VPS)?**
Install Qanat, choose Self-hosted VPN, then enter the server IP address, the SSH user and the SSH password or key. The app installs and configures the VPN over SSH, which usually takes a few minutes. You need a Linux VPS with a public IP address, for example Ubuntu 22.04.

**Which protocols does it use?**
AmneziaWG by default, plus WireGuard, OpenVPN and XRay (VLESS with REALITY).

**What is AmneziaWG and how is it different from WireGuard?**
AmneziaWG is a WireGuard-based protocol that changes handshake and packet patterns so deep packet inspection has less to match. It keeps WireGuard's design and adds obfuscation, which helps on networks that block or throttle plain WireGuard.

**Does it work where VPNs or WireGuard are blocked?**
Qanat is designed for that, but no VPN can promise it will always work: results depend on the network and on your server's IP address. Install more than one protocol on your server so Qanat can switch when one is blocked.

**What happens when my VPN says "Connected" but nothing loads?**
Qanat reconnects after about 15 seconds without incoming data, and if that does not help it tries another protocol installed on your server. See [Smart connection](#smart-connection-stays-online-on-blocked-networks).

**Which systems are supported?**
Windows and Linux builds are published in Releases. Other platforms are not published yet.

**Does Qanat see my traffic or my server password?**
The app runs on your computer and talks to your server directly. Server credentials are stored by the app on your device. This build ships without any third-party VPN gateway or account service.

**How do I give another person access?**
In the app open your server, then *Management*, and create a connection for that person. Treat the `vpn://` key like a password.

**Is Qanat the same as AmneziaVPN?**
No. Qanat is an independent, branded fork of the open-source AmneziaVPN client under GPL-3.0, with its own interface, smart connection, live traffic and update channel. AmneziaWG is the name of the protocol it uses.

**Has Qanat had a security audit?**
Not yet. There is no independent audit, so treat it like any open-source project: the full source is public for review, releases ship with SHA-256 checksums and updates are verified with an Ed25519 signature.

**How do I report a bug or a security issue?**
Use [GitHub Issues](https://github.com/ahoracapzy/Qanat/issues) for bugs. For security problems read [SECURITY.md](SECURITY.md) and do not post details publicly.

## Build from source

Requirements: Qt 6.10 or newer, CMake, Python 3 with Conan 2, and the platform compiler (MSVC on Windows, GCC on Linux).

```bash
git clone https://github.com/ahoracapzy/Qanat.git
cd Qanat
deploy/build.sh              # Linux
deploy\build.bat             # Windows
```

Releases are built by [GitHub Actions](.github/workflows/release.yml) when a tag such as `v1.1.0.0` is pushed. The tag becomes the version inside the app. Before you release, run `python tools/preflight.py`. Update-channel details: [docs/UPDATES.md](docs/UPDATES.md).

## Contributing and support

Issues and pull requests are welcome. Questions and news: [Telegram](https://t.me/zimobyte). Please do not post server passwords or `vpn://` keys in public issues.

## License and credits

Qanat is licensed under **GPL-3.0** ([LICENSE](LICENSE)). It is a fork of the open-source [AmneziaVPN client](https://github.com/amnezia-vpn/amnezia-client) (GPL-3.0); see [NOTICE.md](NOTICE.md). Qanat is not affiliated with the Amnezia project or with WireGuard. WireGuard is a registered trademark of Jason A. Donenfeld.

---
<a id="lang-es"></a>
<details>
<summary><b>Español</b> &nbsp;·&nbsp; Cliente VPN gratuito y de código abierto</summary>

<div lang="es">

## Qanat: cliente VPN gratuito para Windows y Linux con tu propio servidor

**Qanat es un cliente VPN gratuito y de código abierto para Windows y Linux que instala una VPN en tu propio servidor (VPS) por SSH y se conecta con AmneziaWG y otros protocolos.** Está pensado para redes que bloquean o limitan las VPN, para evitar la censura y el bloqueo de internet, y se repara solo cuando un túnel bloqueado deja de pasar datos.

**Tu servidor, tus claves, sin cuenta ni suscripción.**

- **Tu propio servidor (VPS):** la app lo configura por SSH. Nada pasa por terceros.
- **Hecho para redes restrictivas:** AmneziaWG ofusca WireGuard frente a la inspección profunda de paquetes (DPI); XRay con REALITY imita tráfico web normal.
- **Se repara solo (nuevo):** si la VPN dice «Conectado» pero no llega nada, reconecta y, si hace falta, cambia a otro protocolo instalado en tu servidor.
- **Tráfico en vivo (nuevo):** velocidad de descarga y subida, datos usados y tiempo conectado.
- **Actualizaciones desde tu propio servidor** y firmadas (Ed25519 y SHA-256).
- **Túnel dividido, KillSwitch, claves `vpn://` y códigos QR** para compartir el acceso.

**Descargar:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**Inicio rápido**

1. Instala Qanat desde la [última versión](https://github.com/ahoracapzy/Qanat/releases/latest) y comprueba el archivo (SHA256).
2. Elige **Self-hosted VPN** e introduce la IP del servidor, el usuario SSH y la contraseña o clave. O pega una clave `vpn://`.
3. Pulsa **Connect**.

**Pantallas principales (los números coinciden con las flechas)**

**Configurar el servidor por SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**Configurar el servidor por SSH**" width="520"></p>

1. Dirección IP del servidor (añade `:puerto` si SSH no usa el 22).
2. Usuario SSH, normalmente `root`.
3. Contraseña o clave privada SSH (ED25519 o RSA).
4. Qué claves sirven: ED25519 y RSA en formato PEM.
5. Guía para conseguir un servidor (VPS).
6. **Continue** inicia la instalación.

**Conectado: velocidad en vivo**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**Conectado: velocidad en vivo**" width="520"></p>

1. El botón muestra **Connected**; púlsalo para desconectar.
2. Velocidad de descarga y datos descargados.
3. Velocidad de subida y datos subidos.
4. Tiempo conectado.
5. Túnel dividido.

**Ajustes de conexión**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**Ajustes de conexión**" width="520"></p>

1. Usar QanatDNS (el DNS de tu servidor).
2. Servidores DNS.
3. Túnel dividido por sitios.
4. Túnel dividido por aplicaciones (Windows).
5. **Reparar la conexión automáticamente** (nuevo).
6. **Cambiar de protocolo automáticamente** (nuevo).
7. KillSwitch: bloquea el tráfico si la VPN se cae.

**Preguntas frecuentes**

**¿Qanat es gratis?**  
Sí, es de código abierto (GPL-3.0). Solo pagas tu propio VPS.

**¿Funciona donde bloquean WireGuard o las VPN?**  
Está diseñado para eso, pero ninguna VPN puede garantizarlo: depende de la red y de la IP de tu servidor. Instala más de un protocolo para que Qanat pueda cambiar.

**¿Cómo configuro una VPN en mi propio servidor?**  
Elige Self-hosted VPN, introduce IP, usuario SSH y contraseña o clave. La app instala todo por SSH en unos minutos. Necesitas un VPS Linux con IP pública.

**¿Es lo mismo que AmneziaVPN?**  
No. Es un fork independiente del cliente de código abierto AmneziaVPN (GPL-3.0) con reparación automática, tráfico en vivo y su propio canal de actualizaciones.

Guía completa con todas las pantallas: [English](#lang-en).

</div>

</details>

<a id="lang-fr"></a>
<details>
<summary><b>Français</b> &nbsp;·&nbsp; Client VPN gratuit et open source</summary>

<div lang="fr">

## Qanat : client VPN gratuit pour Windows et Linux, sur votre propre serveur

**Qanat est un client VPN gratuit et open source pour Windows et Linux. Il installe un VPN sur votre propre serveur (VPS) via SSH et s’y connecte avec AmneziaWG et d’autres protocoles.** Il est conçu pour les réseaux qui bloquent ou brident les VPN, pour contourner la censure et le blocage d’Internet, et il se répare tout seul quand un tunnel bloqué ne laisse plus passer de données.

**Votre serveur, vos clés, sans compte ni abonnement.**

- **Votre propre serveur (VPS) :** l’application le configure par SSH. Rien ne passe par un tiers.
- **Conçu pour les réseaux restrictifs :** AmneziaWG obscurcit WireGuard face à l’inspection approfondie des paquets (DPI) ; XRay avec REALITY ressemble à du trafic web ordinaire.
- **Réparation automatique (nouveau) :** si le VPN affiche « Connecté » mais que rien ne charge, Qanat se reconnecte puis, si besoin, bascule sur un autre protocole installé sur votre serveur.
- **Trafic en direct (nouveau) :** débit descendant et montant, données utilisées, durée de connexion.
- **Mises à jour depuis votre propre serveur**, signées (Ed25519 et SHA-256).
- **Tunnel fractionné, KillSwitch, clés `vpn://` et codes QR** pour partager l’accès.

**Télécharger:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**Démarrage rapide**

1. Installez Qanat depuis la [dernière version](https://github.com/ahoracapzy/Qanat/releases/latest) et vérifiez le fichier (SHA256).
2. Choisissez **Self-hosted VPN**, saisissez l’IP du serveur, l’utilisateur SSH et le mot de passe ou la clé. Ou collez une clé `vpn://`.
3. Appuyez sur **Connect**.

**Écrans principaux (les numéros correspondent aux flèches)**

**Configurer le serveur par SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**Configurer le serveur par SSH**" width="520"></p>

1. Adresse IP du serveur (ajoutez `:port` si SSH n’utilise pas le 22).
2. Utilisateur SSH, souvent `root`.
3. Mot de passe ou clé privée SSH (ED25519 ou RSA).
4. Clés acceptées : ED25519 et RSA au format PEM.
5. Guide pour obtenir un serveur (VPS).
6. **Continue** lance l’installation.

**Connecté : débit en direct**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**Connecté : débit en direct**" width="520"></p>

1. Le bouton affiche **Connected** ; touchez-le pour vous déconnecter.
2. Débit descendant et données reçues.
3. Débit montant et données envoyées.
4. Durée de connexion.
5. Tunnel fractionné.

**Paramètres de connexion**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**Paramètres de connexion**" width="520"></p>

1. Utiliser QanatDNS (le DNS de votre serveur).
2. Serveurs DNS.
3. Tunnel fractionné par sites.
4. Tunnel fractionné par applications (Windows).
5. **Réparer la connexion automatiquement** (nouveau).
6. **Changer de protocole automatiquement** (nouveau).
7. KillSwitch : bloque le trafic si le VPN se coupe.

**Questions fréquentes**

**Qanat est-il gratuit ?**  
Oui, il est open source (GPL-3.0). Vous ne payez que votre VPS.

**Fonctionne-t-il là où WireGuard ou les VPN sont bloqués ?**  
C’est son but, mais aucun VPN ne peut le garantir : cela dépend du réseau et de l’adresse IP de votre serveur. Installez plusieurs protocoles pour que Qanat puisse basculer.

**Comment installer un VPN sur mon propre serveur ?**  
Choisissez Self-hosted VPN, saisissez IP, utilisateur SSH et mot de passe ou clé. L’application installe tout par SSH en quelques minutes. Il faut un VPS Linux avec une IP publique.

**Est-ce la même chose qu’AmneziaVPN ?**  
Non. C’est un fork indépendant du client open source AmneziaVPN (GPL-3.0), avec réparation automatique, trafic en direct et son propre canal de mises à jour.

Guide complet avec tous les écrans : [English](#lang-en).

</div>

</details>

<a id="lang-ru"></a>
<details>
<summary><b>Русский</b> &nbsp;·&nbsp; Бесплатный VPN-клиент с открытым кодом</summary>

<div lang="ru">

## Qanat: бесплатный VPN-клиент для Windows и Linux на вашем собственном сервере

**Qanat — бесплатный VPN-клиент с открытым кодом для Windows и Linux. Он сам устанавливает VPN на ваш сервер (VPS) по SSH и подключается к нему через AmneziaWG и другие протоколы.** Создан для сетей, где VPN блокируют или замедляют: помогает обходить блокировки и цензуру, а при зависании заблокированного туннеля чинит соединение сам.

**Ваш сервер, ваши ключи. Без аккаунта и подписки.**

- **Собственный сервер (VPS):** приложение настраивает его по SSH. Трафик не проходит через третьих лиц.
- **Для сетей с ограничениями:** AmneziaWG маскирует WireGuard от глубокого анализа пакетов (DPI), а XRay с REALITY выглядит как обычный веб-трафик.
- **Само чинит соединение (новое):** если VPN показывает «Подключено», но страницы не открываются, Qanat переподключается, а при необходимости переключается на другой протокол, установленный на вашем сервере.
- **Живой трафик (новое):** скорость загрузки и отдачи, объём данных, время подключения.
- **Обновления с вашего собственного сервера**, с подписью (Ed25519 и SHA-256).
- **Раздельное туннелирование, KillSwitch, ключи `vpn://` и QR-коды** для доступа других людей.

**Скачать:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**Быстрый старт**

1. Установите Qanat из [последнего релиза](https://github.com/ahoracapzy/Qanat/releases/latest) и проверьте файл (SHA256).
2. Выберите **Self-hosted VPN**, введите IP сервера, SSH-пользователя и пароль или ключ. Либо вставьте ключ `vpn://`.
3. Нажмите **Connect**.

**Главные экраны (номера совпадают со стрелками)**

**Настройка сервера по SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**Настройка сервера по SSH**" width="520"></p>

1. IP-адрес сервера (добавьте `:порт`, если SSH не на порту 22).
2. SSH-пользователь, обычно `root`.
3. Пароль или приватный SSH-ключ (ED25519 или RSA).
4. Какие ключи подходят: ED25519 и RSA в формате PEM.
5. Инструкция, где взять сервер (VPS).
6. **Continue** запускает установку.

**Подключено: скорость в реальном времени**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**Подключено: скорость в реальном времени**" width="520"></p>

1. Кнопка показывает **Connected**; нажмите, чтобы отключиться.
2. Скорость загрузки и объём принятых данных.
3. Скорость отдачи и объём отправленных данных.
4. Время подключения.
5. Раздельное туннелирование.

**Настройки соединения**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**Настройки соединения**" width="520"></p>

1. Использовать QanatDNS (DNS вашего сервера).
2. DNS-серверы.
3. Раздельное туннелирование по сайтам.
4. Раздельное туннелирование по приложениям (Windows).
5. **Автовосстановление соединения** (новое).
6. **Автоматически менять протокол** (новое).
7. KillSwitch: блокирует трафик, если VPN отключился.

**Частые вопросы**

**Qanat бесплатный?**  
Да, это открытый код (GPL-3.0). Вы платите только за свой VPS.

**Работает ли он там, где блокируют WireGuard или VPN?**  
Он создан для этого, но ни один VPN не может обещать, что будет работать всегда: всё зависит от сети и от IP-адреса вашего сервера. Установите несколько протоколов, чтобы Qanat мог переключаться.

**Как поднять VPN на собственном сервере?**  
Выберите Self-hosted VPN, введите IP, SSH-пользователя и пароль или ключ. Приложение всё установит по SSH за несколько минут. Нужен Linux VPS с публичным IP.

**Это то же самое, что AmneziaVPN?**  
Нет. Это независимый форк клиента AmneziaVPN с открытым кодом (GPL-3.0): с автовосстановлением, живым трафиком и собственным каналом обновлений.

Полное руководство со всеми экранами: [English](#lang-en).

</div>

</details>

<a id="lang-uk"></a>
<details>
<summary><b>Українська</b> &nbsp;·&nbsp; Безкоштовний VPN-клієнт з відкритим кодом</summary>

<div lang="uk">

## Qanat: безкоштовний VPN-клієнт для Windows і Linux на вашому власному сервері

**Qanat — безкоштовний VPN-клієнт з відкритим кодом для Windows і Linux. Він сам встановлює VPN на ваш сервер (VPS) через SSH і підключається до нього через AmneziaWG та інші протоколи.** Створений для мереж, де VPN блокують або сповільнюють: допомагає обходити блокування та цензуру, а коли заблокований тунель перестає пропускати дані, сам відновлює з’єднання.

**Ваш сервер, ваші ключі. Без облікового запису й підписки.**

- **Власний сервер (VPS):** застосунок налаштовує його через SSH. Трафік не проходить через третіх осіб.
- **Для мереж з обмеженнями:** AmneziaWG маскує WireGuard від глибокого аналізу пакетів (DPI), а XRay з REALITY виглядає як звичайний вебтрафік.
- **Сам відновлює з’єднання (нове):** якщо VPN показує «Підключено», але сторінки не відкриваються, Qanat перепідключається, а за потреби перемикається на інший протокол, встановлений на вашому сервері.
- **Трафік наживо (нове):** швидкість завантаження й віддачі, обсяг даних, час підключення.
- **Оновлення з вашого власного сервера**, із підписом (Ed25519 і SHA-256).
- **Роздільне тунелювання, KillSwitch, ключі `vpn://` та QR-коди** для доступу інших людей.

**Завантажити:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**Швидкий старт**

1. Встановіть Qanat з [останнього релізу](https://github.com/ahoracapzy/Qanat/releases/latest) і перевірте файл (SHA256).
2. Оберіть **Self-hosted VPN**, введіть IP сервера, SSH-користувача та пароль або ключ. Або вставте ключ `vpn://`.
3. Натисніть **Connect**.

**Головні екрани (номери збігаються зі стрілками)**

**Налаштування сервера через SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**Налаштування сервера через SSH**" width="520"></p>

1. IP-адреса сервера (додайте `:порт`, якщо SSH не на порту 22).
2. SSH-користувач, зазвичай `root`.
3. Пароль або приватний SSH-ключ (ED25519 чи RSA).
4. Які ключі підходять: ED25519 і RSA у форматі PEM.
5. Інструкція, де взяти сервер (VPS).
6. **Continue** запускає встановлення.

**Підключено: швидкість наживо**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**Підключено: швидкість наживо**" width="520"></p>

1. Кнопка показує **Connected**; натисніть, щоб відключитися.
2. Швидкість завантаження й обсяг отриманих даних.
3. Швидкість віддачі й обсяг надісланих даних.
4. Час підключення.
5. Роздільне тунелювання.

**Налаштування з’єднання**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**Налаштування з’єднання**" width="520"></p>

1. Використовувати QanatDNS (DNS вашого сервера).
2. DNS-сервери.
3. Роздільне тунелювання за сайтами.
4. Роздільне тунелювання за застосунками (Windows).
5. **Автовідновлення з’єднання** (нове).
6. **Автоматично змінювати протокол** (нове).
7. KillSwitch: блокує трафік, якщо VPN відключився.

**Поширені запитання**

**Qanat безкоштовний?**  
Так, це відкритий код (GPL-3.0). Ви платите лише за власний VPS.

**Чи працює він там, де блокують WireGuard або VPN?**  
Він створений саме для цього, але жоден VPN не може обіцяти, що працюватиме завжди: усе залежить від мережі та IP-адреси вашого сервера. Встановіть кілька протоколів, щоб Qanat міг перемикатися.

**Як розгорнути VPN на власному сервері?**  
Оберіть Self-hosted VPN, введіть IP, SSH-користувача та пароль або ключ. Застосунок усе встановить через SSH за кілька хвилин. Потрібен Linux VPS із публічною IP-адресою.

**Це те саме, що AmneziaVPN?**  
Ні. Це незалежний форк клієнта AmneziaVPN з відкритим кодом (GPL-3.0): з автовідновленням, трафіком наживо та власним каналом оновлень.

Повний посібник з усіма екранами: [English](#lang-en).

</div>

</details>

<a id="lang-ar"></a>
<details>
<summary><b>العربية</b> &nbsp;·&nbsp; عميل VPN مجاني ومفتوح المصدر</summary>

<div dir="rtl" align="right" lang="ar">

## Qanat: عميل VPN مجاني لنظامي Windows وLinux على خادمك الخاص

**Qanat عميل VPN مجاني ومفتوح المصدر لنظامي Windows وLinux، يثبّت VPN على خادمك الخاص (VPS) عبر SSH ويتصل به باستخدام AmneziaWG وبروتوكولات أخرى.** صُمّم للشبكات التي تحجب الـ VPN أو تبطئه، لتجاوز الحجب والرقابة على الإنترنت، ويُصلح نفسه تلقائياً عندما يتوقف نفق محجوب عن تمرير البيانات.

**خادمك ومفاتيحك، دون حساب أو اشتراك.**

- **خادمك الخاص (VPS):** يهيّئه التطبيق عبر SSH. لا يمرّ شيء عبر طرف ثالث.
- **مصمَّم للشبكات المقيِّدة:** يموّه AmneziaWG بروتوكول WireGuard أمام الفحص العميق للحزم (DPI)، ويبدو XRay مع REALITY كحركة مرور ويب عادية.
- **يُصلح نفسه (جديد):** إذا ظهر «متصل» لكن لا شيء يُحمَّل، يعيد Qanat الاتصال، وعند الحاجة ينتقل إلى بروتوكول آخر مثبّت على خادمك.
- **حركة المرور مباشرة (جديد):** سرعة التنزيل والرفع، والبيانات المستخدمة، ومدة الاتصال.
- **تحديثات من خادمك الخاص**، موقّعة (Ed25519 وSHA-256).
- **النفق المقسّم وKillSwitch ومفاتيح `vpn://` ورموز QR** لمشاركة الوصول.

**تنزيل:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**بدء سريع**

1. ثبّت Qanat من [أحدث إصدار](https://github.com/ahoracapzy/Qanat/releases/latest) وتحقق من الملف (SHA256).
2. اختر **Self-hosted VPN** وأدخل عنوان IP للخادم ومستخدم SSH وكلمة المرور أو المفتاح. أو الصق مفتاح `vpn://`.
3. اضغط **Connect**.

**الشاشات الرئيسية (الأرقام تطابق الأسهم)**

**إعداد الخادم عبر SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**إعداد الخادم عبر SSH**" width="520"></p>

1. عنوان IP للخادم (أضف `:المنفذ` إذا لم يكن SSH على المنفذ 22).
2. مستخدم SSH، عادةً `root`.
3. كلمة المرور أو مفتاح SSH الخاص (ED25519 أو RSA).
4. المفاتيح المقبولة: ED25519 وRSA بصيغة PEM.
5. دليل للحصول على خادم (VPS).
6. **Continue** يبدأ التثبيت.

**متصل: السرعة مباشرة**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**متصل: السرعة مباشرة**" width="520"></p>

1. يعرض الزر **Connected**؛ اضغط عليه لقطع الاتصال.
2. سرعة التنزيل والبيانات المنزَّلة.
3. سرعة الرفع والبيانات المرفوعة.
4. مدة الاتصال.
5. النفق المقسّم.

**إعدادات الاتصال**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**إعدادات الاتصال**" width="520"></p>

1. استخدام QanatDNS (DNS الخادم الخاص بك).
2. خوادم DNS.
3. النفق المقسّم حسب المواقع.
4. النفق المقسّم حسب التطبيقات (Windows).
5. **الإصلاح التلقائي للاتصال** (جديد).
6. **تبديل البروتوكول تلقائياً** (جديد).
7. KillSwitch: يحظر الحركة إذا انقطع الـ VPN.

**الأسئلة الشائعة**

**هل Qanat مجاني؟**  
نعم، مفتوح المصدر (GPL-3.0). تدفع فقط ثمن خادمك VPS.

**هل يعمل حيث يُحجب WireGuard أو الـ VPN؟**  
صُمّم لذلك، لكن لا يستطيع أي VPN أن يضمن النجاح دائماً: يعتمد على الشبكة وعنوان IP لخادمك. ثبّت أكثر من بروتوكول ليتمكن Qanat من التبديل.

**كيف أُعدّ VPN على خادمي الخاص؟**  
اختر Self-hosted VPN وأدخل IP ومستخدم SSH وكلمة المرور أو المفتاح. يثبّت التطبيق كل شيء عبر SSH في بضع دقائق. تحتاج إلى VPS بنظام Linux وعنوان IP عام.

**هل هو نفس AmneziaVPN؟**  
لا. هو نسخة مستقلة (fork) من عميل AmneziaVPN مفتوح المصدر (GPL-3.0) مع إصلاح تلقائي وحركة مرور مباشرة وقناة تحديثات خاصة.

الدليل الكامل بجميع الشاشات: [English](#lang-en).

</div>

</details>

<a id="lang-ur"></a>
<details>
<summary><b>اردو</b> &nbsp;·&nbsp; مفت اور اوپن سورس VPN کلائنٹ</summary>

<div dir="rtl" align="right" lang="ur">

## Qanat: ونڈوز اور لینکس کے لیے مفت VPN کلائنٹ، آپ کے اپنے سرور پر

**Qanat ونڈوز اور لینکس کے لیے مفت اور اوپن سورس VPN کلائنٹ ہے جو SSH کے ذریعے آپ کے اپنے سرور (VPS) پر VPN انسٹال کرتا ہے اور AmneziaWG اور دیگر پروٹوکولز سے اس سے جڑتا ہے۔** یہ ان نیٹ ورکس کے لیے بنایا گیا ہے جہاں VPN بلاک یا سست کر دیے جاتے ہیں، تاکہ انٹرنیٹ کی پابندیاں اور سنسرشپ عبور کی جا سکے، اور جب بلاک شدہ ٹنل ڈیٹا گزارنا بند کر دے تو یہ خود اپنی مرمت کر لیتا ہے۔

**آپ کا سرور، آپ کی چابیاں۔ نہ اکاؤنٹ، نہ سبسکرپشن۔**

- **آپ کا اپنا سرور (VPS):** ایپ اسے SSH کے ذریعے ترتیب دیتی ہے۔ کچھ بھی کسی تیسرے فریق سے نہیں گزرتا۔
- **پابندیوں والے نیٹ ورکس کے لیے:** AmneziaWG، WireGuard کو ڈیپ پیکٹ انسپیکشن (DPI) سے چھپاتا ہے، اور REALITY کے ساتھ XRay عام ویب ٹریفک جیسا لگتا ہے۔
- **خود مرمت (نیا):** اگر VPN «Connected» دکھائے مگر کچھ لوڈ نہ ہو تو Qanat دوبارہ جڑتا ہے، اور ضرورت ہو تو آپ کے سرور پر نصب کسی دوسرے پروٹوکول پر چلا جاتا ہے۔
- **لائیو ٹریفک (نیا):** ڈاؤن لوڈ اور اپ لوڈ کی رفتار، استعمال شدہ ڈیٹا اور کنکشن کا وقت۔
- **اپنے سرور سے اپ ڈیٹس**، دستخط شدہ (Ed25519 اور SHA-256)۔
- **اسپلٹ ٹنلنگ، KillSwitch، `vpn://` کیز اور QR کوڈز** تاکہ رسائی شیئر کی جا سکے۔

**ڈاؤن لوڈ:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**فوری آغاز**

1. [تازہ ترین ریلیز](https://github.com/ahoracapzy/Qanat/releases/latest) سے Qanat انسٹال کریں اور فائل کی جانچ کریں (SHA256)۔
2. **Self-hosted VPN** منتخب کریں اور سرور کا IP، SSH صارف اور پاس ورڈ یا کلید درج کریں۔ یا `vpn://` کلید پیسٹ کریں۔
3. **Connect** دبائیں۔

**اہم اسکرینیں (نمبر تیروں سے ملتے ہیں)**

**SSH کے ذریعے سرور کی ترتیب**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**SSH کے ذریعے سرور کی ترتیب**" width="520"></p>

1. سرور کا IP ایڈریس (اگر SSH پورٹ 22 پر نہیں تو `:پورٹ` شامل کریں)۔
2. SSH صارف، عموماً `root`۔
3. پاس ورڈ یا SSH پرائیویٹ کلید (ED25519 یا RSA)۔
4. کون سی کلیدیں چلتی ہیں: PEM فارمیٹ میں ED25519 اور RSA۔
5. سرور (VPS) حاصل کرنے کی رہنمائی۔
6. **Continue** انسٹالیشن شروع کرتا ہے۔

**جڑا ہوا: لائیو رفتار**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**جڑا ہوا: لائیو رفتار**" width="520"></p>

1. بٹن **Connected** دکھاتا ہے؛ منقطع کرنے کے لیے دبائیں۔
2. ڈاؤن لوڈ کی رفتار اور ڈاؤن لوڈ شدہ ڈیٹا۔
3. اپ لوڈ کی رفتار اور اپ لوڈ شدہ ڈیٹا۔
4. کنکشن کا وقت۔
5. اسپلٹ ٹنلنگ۔

**کنکشن کی سیٹنگز**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**کنکشن کی سیٹنگز**" width="520"></p>

1. QanatDNS استعمال کریں (آپ کے سرور کا DNS)۔
2. DNS سرورز۔
3. ویب سائٹس کے مطابق اسپلٹ ٹنلنگ۔
4. ایپس کے مطابق اسپلٹ ٹنلنگ (Windows)۔
5. **کنکشن کی خودکار مرمت** (نیا)۔
6. **پروٹوکول خودکار تبدیل کریں** (نیا)۔
7. KillSwitch: VPN ٹوٹنے پر ٹریفک روک دیتا ہے۔

**اکثر پوچھے جانے والے سوالات**

**کیا Qanat مفت ہے؟**  
جی ہاں، یہ اوپن سورس ہے (GPL-3.0)۔ آپ صرف اپنے VPS کی قیمت دیتے ہیں۔

**کیا یہ وہاں کام کرتا ہے جہاں WireGuard یا VPN بلاک ہوں؟**  
یہ اسی مقصد کے لیے بنا ہے، لیکن کوئی VPN ہر بار کام کرنے کی ضمانت نہیں دے سکتا: یہ نیٹ ورک اور آپ کے سرور کے IP پر منحصر ہے۔ ایک سے زیادہ پروٹوکول انسٹال کریں تاکہ Qanat بدل سکے۔

**اپنے سرور پر VPN کیسے بناؤں؟**  
Self-hosted VPN منتخب کریں، IP، SSH صارف اور پاس ورڈ یا کلید درج کریں۔ ایپ چند منٹ میں SSH کے ذریعے سب کچھ انسٹال کر دیتی ہے۔ آپ کو عوامی IP والا Linux VPS چاہیے۔

**کیا یہ AmneziaVPN جیسا ہی ہے؟**  
نہیں۔ یہ اوپن سورس AmneziaVPN کلائنٹ (GPL-3.0) کا آزاد فورک ہے، جس میں خودکار مرمت، لائیو ٹریفک اور اپنا اپ ڈیٹ چینل ہے۔

تمام اسکرینوں کے ساتھ مکمل گائیڈ: [English](#lang-en)۔

</div>

</details>

<a id="lang-hi"></a>
<details>
<summary><b>हिन्दी</b> &nbsp;·&nbsp; मुफ़्त और ओपन-सोर्स VPN क्लाइंट</summary>

<div lang="hi">

## Qanat: Windows और Linux के लिए मुफ़्त VPN क्लाइंट, आपके अपने सर्वर पर

**Qanat Windows और Linux के लिए एक मुफ़्त, ओपन-सोर्स VPN क्लाइंट है जो SSH के ज़रिए आपके अपने सर्वर (VPS) पर VPN इंस्टॉल करता है और AmneziaWG व अन्य प्रोटोकॉल से उससे जुड़ता है।** यह उन नेटवर्क के लिए बना है जहाँ VPN ब्लॉक या धीमे कर दिए जाते हैं, ताकि इंटरनेट पर रोक और सेंसरशिप को बायपास किया जा सके; और जब ब्लॉक हुआ टनल डेटा देना बंद कर देता है तो यह ख़ुद को ठीक कर लेता है।

**आपका सर्वर, आपकी कुंजियाँ। न खाता, न सब्सक्रिप्शन।**

- **आपका अपना सर्वर (VPS):** ऐप उसे SSH से सेट करता है। कुछ भी किसी तीसरे पक्ष से होकर नहीं जाता।
- **पाबंदी वाले नेटवर्क के लिए:** AmneziaWG, WireGuard को डीप पैकेट इंस्पेक्शन (DPI) से छुपाता है; REALITY वाला XRay सामान्य वेब ट्रैफ़िक जैसा दिखता है।
- **ख़ुद को ठीक करता है (नया):** अगर VPN «Connected» दिखाए पर कुछ लोड न हो, तो Qanat दोबारा जुड़ता है और ज़रूरत पड़ने पर आपके सर्वर पर इंस्टॉल किसी दूसरे प्रोटोकॉल पर चला जाता है।
- **लाइव ट्रैफ़िक (नया):** डाउनलोड और अपलोड की गति, इस्तेमाल हुआ डेटा और कनेक्शन का समय।
- **अपने सर्वर से अपडेट**, हस्ताक्षरित (Ed25519 और SHA-256)।
- **स्प्लिट टनलिंग, KillSwitch, `vpn://` कुंजियाँ और QR कोड**, ताकि पहुँच साझा की जा सके।

**डाउनलोड:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**त्वरित शुरुआत**

1. [नवीनतम रिलीज़](https://github.com/ahoracapzy/Qanat/releases/latest) से Qanat इंस्टॉल करें और फ़ाइल जाँचें (SHA256)।
2. **Self-hosted VPN** चुनें और सर्वर का IP, SSH यूज़र और पासवर्ड या कुंजी डालें। या `vpn://` कुंजी पेस्ट करें।
3. **Connect** दबाएँ।

**मुख्य स्क्रीन (नंबर तीरों से मेल खाते हैं)**

**SSH से सर्वर सेट करना**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**SSH से सर्वर सेट करना**" width="520"></p>

1. सर्वर का IP पता (अगर SSH पोर्ट 22 पर नहीं है तो `:पोर्ट` जोड़ें)।
2. SSH यूज़र, आमतौर पर `root`।
3. पासवर्ड या SSH प्राइवेट कुंजी (ED25519 या RSA)।
4. कौन-सी कुंजियाँ चलती हैं: PEM फ़ॉर्मैट में ED25519 और RSA।
5. सर्वर (VPS) पाने की गाइड।
6. **Continue** इंस्टॉलेशन शुरू करता है।

**कनेक्टेड: लाइव गति**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**कनेक्टेड: लाइव गति**" width="520"></p>

1. बटन **Connected** दिखाता है; डिस्कनेक्ट करने के लिए दबाएँ।
2. डाउनलोड गति और डाउनलोड हुआ डेटा।
3. अपलोड गति और अपलोड हुआ डेटा।
4. कनेक्शन का समय।
5. स्प्लिट टनलिंग।

**कनेक्शन सेटिंग्स**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**कनेक्शन सेटिंग्स**" width="520"></p>

1. QanatDNS इस्तेमाल करें (आपके सर्वर का DNS)।
2. DNS सर्वर।
3. वेबसाइट के अनुसार स्प्लिट टनलिंग।
4. ऐप के अनुसार स्प्लिट टनलिंग (Windows)।
5. **कनेक्शन की स्वतः मरम्मत** (नया)।
6. **प्रोटोकॉल अपने-आप बदलें** (नया)।
7. KillSwitch: VPN कटने पर ट्रैफ़िक रोक देता है।

**अक्सर पूछे जाने वाले सवाल**

**क्या Qanat मुफ़्त है?**  
हाँ, यह ओपन-सोर्स है (GPL-3.0)। आप सिर्फ़ अपने VPS का ख़र्च देते हैं।

**क्या यह वहाँ काम करता है जहाँ WireGuard या VPN ब्लॉक हैं?**  
यह इसी के लिए बना है, पर कोई भी VPN हर बार चलने की गारंटी नहीं दे सकता: यह नेटवर्क और आपके सर्वर के IP पर निर्भर है। एक से ज़्यादा प्रोटोकॉल इंस्टॉल करें ताकि Qanat बदल सके।

**अपने सर्वर पर VPN कैसे बनाऊँ?**  
Self-hosted VPN चुनें, IP, SSH यूज़र और पासवर्ड या कुंजी डालें। ऐप कुछ मिनटों में SSH से सब कुछ इंस्टॉल कर देता है। आपको पब्लिक IP वाला Linux VPS चाहिए।

**क्या यह AmneziaVPN ही है?**  
नहीं। यह ओपन-सोर्स AmneziaVPN क्लाइंट (GPL-3.0) का स्वतंत्र फ़ॉर्क है, जिसमें स्वतः मरम्मत, लाइव ट्रैफ़िक और अपना अपडेट चैनल है।

सभी स्क्रीन के साथ पूरी गाइड: [English](#lang-en)।

</div>

</details>

<a id="lang-id"></a>
<details>
<summary><b>Bahasa Indonesia</b> &nbsp;·&nbsp; Klien VPN gratis dan sumber terbuka</summary>

<div lang="id">

## Qanat: klien VPN gratis untuk Windows dan Linux di server Anda sendiri

**Qanat adalah klien VPN gratis dan sumber terbuka untuk Windows dan Linux yang memasang VPN di server Anda sendiri (VPS) lewat SSH dan terhubung dengan AmneziaWG serta protokol lain.** Dibuat untuk jaringan yang memblokir atau memperlambat VPN, untuk menembus pemblokiran dan sensor internet, dan memperbaiki dirinya sendiri saat terowongan yang diblokir berhenti meneruskan data.

**Server Anda, kunci Anda. Tanpa akun, tanpa langganan.**

- **Server Anda sendiri (VPS):** aplikasi menyiapkannya lewat SSH. Tidak ada yang lewat pihak ketiga.
- **Untuk jaringan yang membatasi:** AmneziaWG menyamarkan WireGuard dari inspeksi paket mendalam (DPI); XRay dengan REALITY tampak seperti lalu lintas web biasa.
- **Memperbaiki diri (baru):** jika VPN menampilkan «Connected» tetapi tidak ada yang termuat, Qanat menyambung ulang dan, bila perlu, beralih ke protokol lain yang terpasang di server Anda.
- **Lalu lintas langsung (baru):** kecepatan unduh dan unggah, data terpakai, dan lama terhubung.
- **Pembaruan dari server Anda sendiri**, bertanda tangan (Ed25519 dan SHA-256).
- **Split tunneling, KillSwitch, kunci `vpn://` dan kode QR** untuk membagikan akses.

**Unduh:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**Mulai cepat**

1. Pasang Qanat dari [rilis terbaru](https://github.com/ahoracapzy/Qanat/releases/latest) dan periksa berkasnya (SHA256).
2. Pilih **Self-hosted VPN**, masukkan IP server, pengguna SSH, dan kata sandi atau kunci. Atau tempel kunci `vpn://`.
3. Tekan **Connect**.

**Layar utama (nomor sesuai dengan panah)**

**Menyiapkan server lewat SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**Menyiapkan server lewat SSH**" width="520"></p>

1. Alamat IP server (tambahkan `:port` jika SSH tidak memakai port 22).
2. Pengguna SSH, biasanya `root`.
3. Kata sandi atau kunci privat SSH (ED25519 atau RSA).
4. Kunci yang bisa dipakai: ED25519 dan RSA berformat PEM.
5. Panduan mendapatkan server (VPS).
6. **Continue** memulai pemasangan.

**Terhubung: kecepatan langsung**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**Terhubung: kecepatan langsung**" width="520"></p>

1. Tombol menampilkan **Connected**; ketuk untuk memutus.
2. Kecepatan unduh dan data yang diunduh.
3. Kecepatan unggah dan data yang diunggah.
4. Lama terhubung.
5. Split tunneling.

**Pengaturan koneksi**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**Pengaturan koneksi**" width="520"></p>

1. Gunakan QanatDNS (DNS di server Anda).
2. Server DNS.
3. Split tunneling berdasarkan situs.
4. Split tunneling berdasarkan aplikasi (Windows).
5. **Perbaikan koneksi otomatis** (baru).
6. **Ganti protokol otomatis** (baru).
7. KillSwitch: memblokir lalu lintas jika VPN terputus.

**Pertanyaan yang sering diajukan**

**Apakah Qanat gratis?**  
Ya, sumber terbuka (GPL-3.0). Anda hanya membayar VPS Anda sendiri.

**Apakah berfungsi di tempat WireGuard atau VPN diblokir?**  
Dibuat untuk itu, tetapi tidak ada VPN yang bisa menjamin selalu berhasil: bergantung pada jaringan dan alamat IP server Anda. Pasang lebih dari satu protokol agar Qanat bisa beralih.

**Bagaimana memasang VPN di server saya sendiri?**  
Pilih Self-hosted VPN, masukkan IP, pengguna SSH, dan kata sandi atau kunci. Aplikasi memasang semuanya lewat SSH dalam beberapa menit. Anda butuh VPS Linux dengan IP publik.

**Apakah sama dengan AmneziaVPN?**  
Tidak. Ini fork independen dari klien sumber terbuka AmneziaVPN (GPL-3.0) dengan perbaikan otomatis, lalu lintas langsung, dan saluran pembaruan sendiri.

Panduan lengkap dengan semua layar: [English](#lang-en).

</div>

</details>

<a id="lang-ko"></a>
<details>
<summary><b>한국어</b> &nbsp;·&nbsp; 무료 오픈소스 VPN 클라이언트</summary>

<div lang="ko">

## Qanat: 내 서버에 설치하는 Windows·Linux용 무료 VPN 클라이언트

**Qanat은 SSH로 내 서버(VPS)에 VPN을 설치하고 AmneziaWG 등의 프로토콜로 연결하는 Windows·Linux용 무료 오픈소스 VPN 클라이언트입니다.** VPN을 차단하거나 속도를 제한하는 네트워크에서 인터넷 차단과 검열을 우회하도록 만들어졌으며, 차단된 터널이 데이터를 통과시키지 못할 때 스스로 복구합니다.

**내 서버, 내 키. 계정도 구독도 필요 없습니다.**

- **내 서버(VPS):** 앱이 SSH로 설정합니다. 제3자를 거치지 않습니다.
- **제한된 네트워크용:** AmneziaWG는 WireGuard를 심층 패킷 검사(DPI)로부터 위장하고, REALITY를 쓴 XRay는 일반 웹 트래픽처럼 보입니다.
- **스스로 복구(신규):** VPN이 «Connected»인데 아무것도 열리지 않으면 Qanat이 재연결하고, 필요하면 서버에 설치된 다른 프로토콜로 전환합니다.
- **실시간 트래픽(신규):** 다운로드·업로드 속도, 사용한 데이터, 연결 시간.
- **내 서버에서 제공하는 업데이트**, 서명됨 (Ed25519, SHA-256).
- **스플릿 터널링, KillSwitch, `vpn://` 키, QR 코드**로 접근을 공유합니다.

**다운로드:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**빠른 시작**

1. [최신 릴리스](https://github.com/ahoracapzy/Qanat/releases/latest)에서 Qanat을 설치하고 파일을 확인하세요(SHA256).
2. **Self-hosted VPN**을 선택하고 서버 IP, SSH 사용자, 비밀번호 또는 키를 입력하세요. 또는 `vpn://` 키를 붙여넣으세요.
3. **Connect**를 누르세요.

**주요 화면 (번호는 화살표와 일치합니다)**

**SSH로 서버 설정**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**SSH로 서버 설정**" width="520"></p>

1. 서버 IP 주소 (SSH가 22번 포트가 아니면 `:포트`를 추가).
2. SSH 사용자, 보통 `root`.
3. 비밀번호 또는 SSH 개인 키 (ED25519 또는 RSA).
4. 사용 가능한 키: PEM 형식의 ED25519, RSA.
5. 서버(VPS)를 구하는 방법 안내.
6. **Continue**를 누르면 설치가 시작됩니다.

**연결됨: 실시간 속도**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**연결됨: 실시간 속도**" width="520"></p>

1. 버튼에 **Connected**가 표시됩니다. 누르면 연결이 끊어집니다.
2. 다운로드 속도와 받은 데이터.
3. 업로드 속도와 보낸 데이터.
4. 연결 시간.
5. 스플릿 터널링.

**연결 설정**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**연결 설정**" width="520"></p>

1. QanatDNS 사용 (내 서버의 DNS).
2. DNS 서버.
3. 사이트별 스플릿 터널링.
4. 앱별 스플릿 터널링 (Windows).
5. **연결 자동 복구** (신규).
6. **프로토콜 자동 전환** (신규).
7. KillSwitch: VPN이 끊기면 트래픽을 차단합니다.

**자주 묻는 질문**

**Qanat은 무료인가요?**  
네, 오픈소스(GPL-3.0)입니다. 본인 VPS 비용만 내시면 됩니다.

**WireGuard나 VPN이 차단된 곳에서도 작동하나요?**  
그 목적으로 만들었지만 어떤 VPN도 항상 작동한다고 보장할 수 없습니다. 네트워크와 서버 IP 주소에 따라 다릅니다. Qanat이 전환할 수 있도록 프로토콜을 둘 이상 설치하세요.

**내 서버에 VPN을 어떻게 설치하나요?**  
Self-hosted VPN을 선택하고 IP, SSH 사용자, 비밀번호 또는 키를 입력하세요. 앱이 몇 분 안에 SSH로 모두 설치합니다. 공인 IP가 있는 Linux VPS가 필요합니다.

**AmneziaVPN과 같은 건가요?**  
아니요. 오픈소스 AmneziaVPN 클라이언트(GPL-3.0)의 독립 포크로, 자동 복구, 실시간 트래픽, 자체 업데이트 채널이 있습니다.

모든 화면이 담긴 전체 가이드: [English](#lang-en).

</div>

</details>

<a id="lang-th"></a>
<details>
<summary><b>ไทย</b> &nbsp;·&nbsp; ไคลเอนต์ VPN ฟรีและโอเพนซอร์ส</summary>

<div lang="th">

## Qanat: ไคลเอนต์ VPN ฟรีสำหรับ Windows และ Linux บนเซิร์ฟเวอร์ของคุณเอง

**Qanat คือไคลเอนต์ VPN ฟรีและโอเพนซอร์สสำหรับ Windows และ Linux ที่ติดตั้ง VPN บนเซิร์ฟเวอร์ของคุณเอง (VPS) ผ่าน SSH แล้วเชื่อมต่อด้วย AmneziaWG และโปรโตคอลอื่น** ออกแบบมาสำหรับเครือข่ายที่บล็อกหรือทำให้ VPN ช้าลง เพื่อหลีกเลี่ยงการบล็อกและการเซ็นเซอร์อินเทอร์เน็ต และซ่อมแซมตัวเองเมื่ออุโมงค์ที่ถูกบล็อกหยุดส่งข้อมูล

**เซิร์ฟเวอร์ของคุณ กุญแจของคุณ ไม่ต้องมีบัญชี ไม่มีการสมัครสมาชิก**

- **เซิร์ฟเวอร์ของคุณเอง (VPS):** แอปตั้งค่าให้ผ่าน SSH ไม่มีอะไรผ่านบุคคลที่สาม
- **สำหรับเครือข่ายที่จำกัด:** AmneziaWG พรางตัว WireGuard จากการตรวจสอบแพ็กเก็ตเชิงลึก (DPI) ส่วน XRay ที่ใช้ REALITY ดูเหมือนทราฟฟิกเว็บทั่วไป
- **ซ่อมแซมตัวเอง (ใหม่):** หาก VPN แสดง «Connected» แต่เปิดอะไรไม่ได้ Qanat จะเชื่อมต่อใหม่ และถ้าจำเป็นจะสลับไปใช้โปรโตคอลอื่นที่ติดตั้งบนเซิร์ฟเวอร์ของคุณ
- **ทราฟฟิกแบบสด (ใหม่):** ความเร็วดาวน์โหลดและอัปโหลด ข้อมูลที่ใช้ และเวลาที่เชื่อมต่อ
- **อัปเดตจากเซิร์ฟเวอร์ของคุณเอง** พร้อมลายเซ็น (Ed25519 และ SHA-256)
- **Split tunneling, KillSwitch, คีย์ `vpn://` และรหัส QR** สำหรับแชร์การเข้าถึง

**ดาวน์โหลด:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**เริ่มต้นอย่างรวดเร็ว**

1. ติดตั้ง Qanat จาก[รุ่นล่าสุด](https://github.com/ahoracapzy/Qanat/releases/latest) และตรวจสอบไฟล์ (SHA256)
2. เลือก **Self-hosted VPN** แล้วกรอก IP ของเซิร์ฟเวอร์ ผู้ใช้ SSH และรหัสผ่านหรือคีย์ หรือวางคีย์ `vpn://`
3. กด **Connect**

**หน้าจอหลัก (หมายเลขตรงกับลูกศร)**

**ตั้งค่าเซิร์ฟเวอร์ผ่าน SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**ตั้งค่าเซิร์ฟเวอร์ผ่าน SSH**" width="520"></p>

1. ที่อยู่ IP ของเซิร์ฟเวอร์ (เพิ่ม `:พอร์ต` หาก SSH ไม่ได้ใช้พอร์ต 22)
2. ผู้ใช้ SSH ปกติคือ `root`
3. รหัสผ่านหรือคีย์ส่วนตัว SSH (ED25519 หรือ RSA)
4. คีย์ที่ใช้ได้: ED25519 และ RSA รูปแบบ PEM
5. คู่มือการหาเซิร์ฟเวอร์ (VPS)
6. **Continue** เริ่มการติดตั้ง

**เชื่อมต่อแล้ว: ความเร็วแบบสด**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**เชื่อมต่อแล้ว: ความเร็วแบบสด**" width="520"></p>

1. ปุ่มแสดง **Connected** แตะเพื่อตัดการเชื่อมต่อ
2. ความเร็วดาวน์โหลดและข้อมูลที่ดาวน์โหลด
3. ความเร็วอัปโหลดและข้อมูลที่อัปโหลด
4. เวลาที่เชื่อมต่อ
5. Split tunneling

**การตั้งค่าการเชื่อมต่อ**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**การตั้งค่าการเชื่อมต่อ**" width="520"></p>

1. ใช้ QanatDNS (DNS ของเซิร์ฟเวอร์คุณ)
2. เซิร์ฟเวอร์ DNS
3. Split tunneling ตามเว็บไซต์
4. Split tunneling ตามแอป (Windows)
5. **ซ่อมแซมการเชื่อมต่ออัตโนมัติ** (ใหม่)
6. **สลับโปรโตคอลอัตโนมัติ** (ใหม่)
7. KillSwitch: บล็อกทราฟฟิกเมื่อ VPN หลุด

**คำถามที่พบบ่อย**

**Qanat ฟรีหรือไม่?**  
ใช่ เป็นโอเพนซอร์ส (GPL-3.0) คุณจ่ายเฉพาะค่า VPS ของคุณเอง

**ใช้ได้ในที่ที่บล็อก WireGuard หรือ VPN หรือไม่?**  
ออกแบบมาเพื่อสิ่งนี้ แต่ไม่มี VPN ใดรับประกันได้ว่าจะใช้ได้เสมอ ขึ้นอยู่กับเครือข่ายและที่อยู่ IP ของเซิร์ฟเวอร์ ติดตั้งมากกว่าหนึ่งโปรโตคอลเพื่อให้ Qanat สลับได้

**ติดตั้ง VPN บนเซิร์ฟเวอร์ของฉันเองอย่างไร?**  
เลือก Self-hosted VPN แล้วกรอก IP ผู้ใช้ SSH และรหัสผ่านหรือคีย์ แอปจะติดตั้งทุกอย่างผ่าน SSH ในไม่กี่นาที ต้องมี VPS Linux ที่มี IP สาธารณะ

**เหมือนกับ AmneziaVPN หรือไม่?**  
ไม่ใช่ เป็นฟอร์กอิสระของไคลเอนต์ AmneziaVPN โอเพนซอร์ส (GPL-3.0) พร้อมการซ่อมแซมอัตโนมัติ ทราฟฟิกแบบสด และช่องทางอัปเดตของตัวเอง

คู่มือฉบับเต็มพร้อมทุกหน้าจอ: [English](#lang-en)

</div>

</details>

<a id="lang-my"></a>
<details>
<summary><b>မြန်မာ</b> &nbsp;·&nbsp; အခမဲ့ open-source VPN client</summary>

<div lang="my">

## Qanat: သင့်ကိုယ်ပိုင်ဆာဗာပေါ်တွင် Windows နှင့် Linux အတွက် အခမဲ့ VPN client

**Qanat သည် Windows နှင့် Linux အတွက် အခမဲ့ open-source VPN client ဖြစ်ပြီး SSH မှတစ်ဆင့် သင့်ကိုယ်ပိုင်ဆာဗာ (VPS) ပေါ်တွင် VPN ကို တပ်ဆင်ပေးကာ AmneziaWG နှင့် အခြား protocol များဖြင့် ချိတ်ဆက်ပေးပါသည်။** VPN များကို ပိတ်ဆို့ခြင်း သို့မဟုတ် နှေးကွေးစေသော ကွန်ရက်များအတွက် ဖန်တီးထားပြီး အင်တာနက်ပိတ်ဆို့မှုနှင့် ဆင်ဆာကို ကျော်လွှားနိုင်ရန်ဖြစ်သည်။ ပိတ်ဆို့ခံရသော tunnel က ဒေတာမဖြတ်တော့သည့်အခါ ကိုယ်တိုင် ပြန်လည်ပြင်ဆင်ပေးသည်။

**သင့်ဆာဗာ၊ သင့်သော့များ။ အကောင့်မလို၊ subscription မလို။**

- **သင့်ကိုယ်ပိုင်ဆာဗာ (VPS):** အက်ပ်က SSH ဖြင့် တပ်ဆင်ပေးသည်။ ပြင်ပအဖွဲ့အစည်းတစ်ခုမှ မဖြတ်သန်းပါ။
- **ကန့်သတ်ထားသော ကွန်ရက်များအတွက်:** AmneziaWG က WireGuard ကို deep packet inspection (DPI) မှ ဖုံးကွယ်ပေးပြီး REALITY ပါသော XRay သည် ပုံမှန်ဝဘ်အသွားအလာကဲ့သို့ မြင်ရသည်။
- **ကိုယ်တိုင်ပြင်ဆင်ခြင်း (အသစ်):** VPN က «Connected» ပြသော်လည်း ဘာမျှမပွင့်ပါက Qanat က ပြန်ချိတ်ပြီး လိုအပ်လျှင် သင့်ဆာဗာတွင်ရှိသော အခြား protocol သို့ ပြောင်းပေးသည်။
- **တိုက်ရိုက် traffic (အသစ်):** download နှင့် upload အမြန်နှုန်း၊ အသုံးပြုထားသောဒေတာ၊ ချိတ်ဆက်ထားသောအချိန်။
- **သင့်ကိုယ်ပိုင်ဆာဗာမှ update များ**၊ လက်မှတ်ရေးထိုးထားသည် (Ed25519 နှင့် SHA-256)။
- **Split tunneling၊ KillSwitch၊ `vpn://` key များနှင့် QR code များ** ဖြင့် အသုံးပြုခွင့်ကို မျှဝေနိုင်သည်။

**ဒေါင်းလုဒ်:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**အမြန်စတင်ရန်**

1. [နောက်ဆုံးထွက်ရှိသောဗားရှင်း](https://github.com/ahoracapzy/Qanat/releases/latest) မှ Qanat ကို တပ်ဆင်ပြီး ဖိုင်ကို စစ်ဆေးပါ (SHA256)။
2. **Self-hosted VPN** ကိုရွေးပြီး ဆာဗာ IP၊ SSH အသုံးပြုသူနှင့် စကားဝှက် သို့မဟုတ် key ကို ထည့်ပါ။ သို့မဟုတ် `vpn://` key ကို paste လုပ်ပါ။
3. **Connect** ကိုနှိပ်ပါ။

**အဓိက မျက်နှာပြင်များ (နံပါတ်များသည် မြားများနှင့် ကိုက်ညီသည်)**

**SSH ဖြင့် ဆာဗာတပ်ဆင်ခြင်း**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**SSH ဖြင့် ဆာဗာတပ်ဆင်ခြင်း**" width="520"></p>

1. ဆာဗာ IP လိပ်စာ (SSH သည် port 22 မဟုတ်ပါက `:port` ထည့်ပါ)။
2. SSH အသုံးပြုသူ၊ ပုံမှန်အားဖြင့် `root`။
3. စကားဝှက် သို့မဟုတ် SSH private key (ED25519 သို့မဟုတ် RSA)။
4. အသုံးပြုနိုင်သော key များ: PEM ပုံစံ ED25519 နှင့် RSA။
5. ဆာဗာ (VPS) ရယူနည်း လမ်းညွှန်။
6. **Continue** က တပ်ဆင်မှုကို စတင်သည်။

**ချိတ်ဆက်ပြီး: တိုက်ရိုက်အမြန်နှုန်း**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**ချိတ်ဆက်ပြီး: တိုက်ရိုက်အမြန်နှုန်း**" width="520"></p>

1. ခလုတ်တွင် **Connected** ပြသည်၊ ဖြတ်တောက်ရန် နှိပ်ပါ။
2. Download အမြန်နှုန်းနှင့် download လုပ်ထားသောဒေတာ။
3. Upload အမြန်နှုန်းနှင့် upload လုပ်ထားသောဒေတာ။
4. ချိတ်ဆက်ထားသောအချိန်။
5. Split tunneling။

**ချိတ်ဆက်မှု ဆက်တင်များ**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**ချိတ်ဆက်မှု ဆက်တင်များ**" width="520"></p>

1. QanatDNS ကိုသုံးပါ (သင့်ဆာဗာ၏ DNS)။
2. DNS ဆာဗာများ။
3. ဝဘ်ဆိုက်အလိုက် split tunneling။
4. အက်ပ်အလိုက် split tunneling (Windows)။
5. **ချိတ်ဆက်မှု အလိုအလျောက်ပြင်ဆင်ခြင်း** (အသစ်)။
6. **Protocol အလိုအလျောက်ပြောင်းခြင်း** (အသစ်)။
7. KillSwitch: VPN ပြတ်သွားပါက traffic ကို ပိတ်ပေးသည်။

**မကြာခဏမေးလေ့ရှိသော မေးခွန်းများ**

**Qanat သည် အခမဲ့လား?**  
ဟုတ်ကဲ့၊ open-source (GPL-3.0) ဖြစ်သည်။ သင့်ကိုယ်ပိုင် VPS အတွက်သာ ပေးရသည်။

**WireGuard သို့မဟုတ် VPN ပိတ်ထားသောနေရာတွင် အလုပ်လုပ်သလား?**  
ထိုအတွက် ဖန်တီးထားသော်လည်း VPN မည်သည့်အရာမျှ အမြဲအလုပ်လုပ်မည်ဟု အာမမခံနိုင်ပါ။ ကွန်ရက်နှင့် သင့်ဆာဗာ၏ IP လိပ်စာပေါ် မူတည်သည်။ Qanat ပြောင်းနိုင်စေရန် protocol တစ်ခုထက်ပို၍ တပ်ဆင်ပါ။

**ကိုယ်ပိုင်ဆာဗာပေါ်တွင် VPN ကို မည်သို့တပ်ဆင်ရမည်နည်း?**  
Self-hosted VPN ကိုရွေးပြီး IP၊ SSH အသုံးပြုသူနှင့် စကားဝှက် သို့မဟုတ် key ကို ထည့်ပါ။ အက်ပ်က မိနစ်အနည်းငယ်အတွင်း SSH ဖြင့် အားလုံးတပ်ဆင်ပေးသည်။ အများသုံး IP ရှိသော Linux VPS လိုအပ်သည်။

**AmneziaVPN နှင့် တူသလား?**  
မတူပါ။ Open-source AmneziaVPN client (GPL-3.0) ၏ လွတ်လပ်သော fork ဖြစ်ပြီး အလိုအလျောက်ပြင်ဆင်မှု၊ တိုက်ရိုက် traffic နှင့် ကိုယ်ပိုင် update channel ပါသည်။

မျက်နှာပြင်အားလုံးပါသော အပြည့်အစုံလမ်းညွှန်: [English](#lang-en)။

</div>

</details>

<a id="lang-zh"></a>
<details>
<summary><b>中文</b> &nbsp;·&nbsp; 免费开源 VPN 客户端</summary>

<div lang="zh-CN">

## Qanat：适用于 Windows 和 Linux 的免费 VPN 客户端，连接你自己的服务器

**Qanat 是适用于 Windows 和 Linux 的免费开源 VPN 客户端，通过 SSH 在你自己的服务器（VPS）上安装 VPN，并使用 AmneziaWG 等协议连接。** 它为封锁或限速 VPN 的网络而设计，用于翻墙、绕过互联网封锁和审查；当被封锁的隧道不再传输数据时，还能自动修复。

**你的服务器，你的密钥。无需账号，无需订阅。**

- **你自己的服务器（VPS）：** 应用通过 SSH 为你配置，流量不经过任何第三方。
- **为受限网络而设计：** AmneziaWG 让 WireGuard 躲避深度包检测（DPI）；使用 REALITY 的 XRay 看起来像普通网页流量。
- **自动修复（新）：** 如果 VPN 显示“Connected”但网页打不开，Qanat 会重新连接，必要时切换到你服务器上已安装的其他协议。
- **实时流量（新）：** 下载和上传速度、已用流量、连接时长。
- **来自你自己服务器的更新**，带签名（Ed25519 和 SHA-256）。
- **分流（Split tunneling）、KillSwitch、`vpn://` 密钥和二维码**，方便共享访问。

**下载:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**快速开始**

1. 从[最新版本](https://github.com/ahoracapzy/Qanat/releases/latest)安装 Qanat，并校验文件（SHA256）。
2. 选择 **Self-hosted VPN**，输入服务器 IP、SSH 用户名和密码或密钥。或者粘贴 `vpn://` 密钥。
3. 点击 **Connect**。

**主要界面（编号与箭头一致）**

**通过 SSH 配置服务器**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**通过 SSH 配置服务器**" width="520"></p>

1. 服务器 IP 地址（SSH 不是 22 端口时加上 `:端口`）。
2. SSH 用户名，通常是 `root`。
3. 密码或 SSH 私钥（ED25519 或 RSA）。
4. 可用的密钥：PEM 格式的 ED25519 和 RSA。
5. 获取服务器（VPS）的指南。
6. **Continue** 开始安装。

**已连接：实时速度**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**已连接：实时速度**" width="520"></p>

1. 按钮显示 **Connected**；点击即可断开。
2. 下载速度和已下载的数据。
3. 上传速度和已上传的数据。
4. 连接时长。
5. 分流（Split tunneling）。

**连接设置**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**连接设置**" width="520"></p>

1. 使用 QanatDNS（你服务器上的 DNS）。
2. DNS 服务器。
3. 按网站分流。
4. 按应用分流（Windows）。
5. **自动修复连接**（新）。
6. **自动切换协议**（新）。
7. KillSwitch：VPN 断开时阻断流量。

**常见问题**

**Qanat 免费吗？**  
是的，它是开源的（GPL-3.0）。你只需支付自己的 VPS 费用。

**在封锁 WireGuard 或 VPN 的地方能用吗？**  
它正是为此设计的，但没有任何 VPN 能保证始终可用：取决于网络和你服务器的 IP 地址。请安装多个协议，以便 Qanat 在需要时切换。

**如何在自己的服务器上搭建 VPN？**  
选择 Self-hosted VPN，输入 IP、SSH 用户名和密码或密钥。应用会在几分钟内通过 SSH 完成全部安装。你需要一台有公网 IP 的 Linux VPS。

**它和 AmneziaVPN 一样吗？**  
不一样。它是开源 AmneziaVPN 客户端（GPL-3.0）的独立分支，增加了自动修复、实时流量和自己的更新渠道。

包含所有界面的完整指南：[English](#lang-en)。

</div>

</details>

<a id="lang-fa"></a>
<details>
<summary><b>فارسی</b> &nbsp;·&nbsp; کلاینت VPN رایگان و متن‌باز</summary>

<div dir="rtl" align="right" lang="fa">

## Qanat: کلاینت VPN رایگان برای ویندوز و لینوکس، روی سرور اختصاصی خودتان

**Qanat یک کلاینت VPN رایگان و متن‌باز برای ویندوز و لینوکس است که از طریق SSH روی سرور (VPS) خودتان VPN نصب می‌کند و با AmneziaWG و پروتکل‌های دیگر به آن وصل می‌شود.** برای شبکه‌هایی ساخته شده که VPN را مسدود یا کند می‌کنند؛ یعنی برای دور زدن فیلترینگ و سانسور اینترنت (فیلترشکن شخصی). وقتی تونلِ مسدودشده دیگر داده عبور نمی‌دهد، برنامه خودش را ترمیم می‌کند.

**سرور شما، کلیدهای شما. بدون حساب کاربری و بدون اشتراک.**

- **سرور اختصاصی خودتان (VPS):** برنامه آن را با SSH راه‌اندازی می‌کند. هیچ چیز از شخص ثالث عبور نمی‌کند.
- **ساخته‌شده برای شبکه‌های محدودشده:** AmneziaWG نشانه‌های WireGuard را از بازرسی عمیق بسته‌ها (DPI) پنهان می‌کند و XRay با REALITY شبیه ترافیک وب معمولی است.
- **خودترمیمی (جدید):** اگر VPN «متصل» نشان بدهد ولی چیزی باز نشود، Qanat دوباره وصل می‌شود و در صورت نیاز به پروتکل دیگری که روی سرور شما نصب است می‌رود.
- **ترافیک زنده (جدید):** سرعت دانلود و آپلود، حجم مصرفی و مدت اتصال.
- **آپدیت از سرور خودتان**، با امضای دیجیتال (Ed25519 و SHA-256).
- **Split tunneling، KillSwitch، کلید `vpn://` و QR** برای اشتراک‌گذاری دسترسی.

**دانلود:** [Windows (.exe)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.exe) · [Windows (.msi)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-windows_x64.msi) · [Linux (.run)](https://github.com/ahoracapzy/Qanat/releases/latest/download/Qanat-linux_x64.run) · [Releases](https://github.com/ahoracapzy/Qanat/releases)

**شروع سریع**

1. Qanat را از [آخرین نسخه](https://github.com/ahoracapzy/Qanat/releases/latest) نصب کنید و فایل را بررسی کنید (SHA256).
2. **Self-hosted VPN** را انتخاب کنید و IP سرور، کاربر SSH و رمز یا کلید را وارد کنید. یا یک کلید `vpn://` را جای‌گذاری کنید.
3. روی **Connect** بزنید.

**صفحه‌های اصلی (شماره‌ها با فلش‌ها یکی است)**

**راه‌اندازی سرور با SSH**

<p align="center"><img src="docs/screenshots/02-server-ssh.png" alt="**راه‌اندازی سرور با SSH**" width="520"></p>

1. آدرس IP سرور (اگر SSH روی پورت 22 نیست `:پورت` اضافه کنید).
2. کاربر SSH، معمولاً `root`.
3. رمز عبور یا کلید خصوصی SSH (ED25519 یا RSA).
4. کلیدهای قابل‌استفاده: ED25519 و RSA با فرمت PEM.
5. راهنمای تهیه سرور (VPS).
6. **Continue** نصب را شروع می‌کند.

**متصل: سرعت زنده**

<p align="center"><img src="docs/screenshots/04-home-connected.png" alt="**متصل: سرعت زنده**" width="520"></p>

1. دکمه **Connected** را نشان می‌دهد؛ برای قطع اتصال بزنید.
2. سرعت دانلود و حجم دانلودشده.
3. سرعت آپلود و حجم آپلودشده.
4. مدت اتصال.
5. Split tunneling.

**تنظیمات اتصال**

<p align="center"><img src="docs/screenshots/08-connection.png" alt="**تنظیمات اتصال**" width="520"></p>

1. استفاده از QanatDNS (DNS روی سرور شما).
2. سرورهای DNS.
3. Split tunneling بر اساس سایت.
4. Split tunneling بر اساس برنامه (ویندوز).
5. **ترمیم خودکار اتصال** (جدید).
6. **تغییر خودکار پروتکل** (جدید).
7. KillSwitch: اگر VPN قطع شود ترافیک را مسدود می‌کند.

**پرسش‌های متداول**

**Qanat رایگان است؟**  
بله، متن‌باز است (GPL-3.0). فقط هزینه VPS خودتان را می‌دهید.

**جایی که WireGuard یا VPN مسدود است هم کار می‌کند؟**  
برای همین ساخته شده، ولی هیچ VPN‌ای نمی‌تواند تضمین کند همیشه کار کند: به شبکه و IP سرور شما بستگی دارد. بیش از یک پروتکل نصب کنید تا Qanat بتواند بینشان جابه‌جا شود.

**چطور روی سرور خودم VPN راه بیندازم؟**  
Self-hosted VPN را انتخاب کنید و IP، کاربر SSH و رمز یا کلید را وارد کنید. برنامه در چند دقیقه همه‌چیز را با SSH نصب می‌کند. یک VPS لینوکسی با IP عمومی لازم است.

**با AmneziaVPN یکی است؟**  
نه. شاخه‌ی مستقل (fork) از کلاینت متن‌باز AmneziaVPN (GPL-3.0) است، با ترمیم خودکار، ترافیک زنده و کانال آپدیت مخصوص خودش.

راهنمای کامل با همه‌ی صفحه‌ها: [English](#lang-en).

</div>

</details>

<p align="center"><sub>Qanat is a project by <a href="https://zimobyte.shop">ZimoByte</a>.</sub></p>
