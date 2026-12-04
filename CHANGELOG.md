# Changelog

## 1.1.0.0

New
- Smart connection: detects a tunnel that is connected but passes no data, reconnects, and switches to another installed protocol if needed. See `docs/SMART_CONNECT.md`.
- Live traffic on the home screen: download and upload speed, data used, connection time.
- Two new settings: Auto-repair connection, Switch protocol automatically.
- Update channel tools for your own server: `setup_vps.sh`, `deploy.sh`, and `release_tool.py pubkey`.
- `tools/preflight.py`: checks the project for common build and release mistakes in a few seconds.
- Translations of the new texts: Persian, Russian, Arabic, Chinese.

Fixed
- The version inside the app is now taken from the release tag. Before, every build said 1.0.0.0, so the app would offer the same update again and again.
- Traffic counters of AmneziaWG/WireGuard are now read every second (they were read once).
- Counter reset after a reconnect could produce a huge number.
- The downloaded installer is checked again against the signed SHA-256 right before it runs.
- `release_tool.py` refuses versions that are not four numbers.

Security
- Third-party GitHub Actions are pinned to exact commits.
