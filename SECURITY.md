# Security policy

## Reporting a vulnerability

Please do not open a public issue for a security problem.

- Use GitHub's private reporting: **Security, Report a vulnerability** on this repository.
- Or email [zimobyte@gmail.com](mailto:zimobyte@gmail.com) with the subject `Qanat security`.

Include the version, your operating system and steps to reproduce. You will get a first answer within 7 days.

## What never to post publicly

Do not paste any of these into an issue, a screenshot or a log: `vpn://` keys, server passwords, SSH private keys, your server's real IP address, the update signing key (`update_private.key`).

## Supply-chain protections in this project

- Release installers are built by GitHub Actions from a tagged commit and published with a `SHA256SUMS.txt` file.
- The in-app updater accepts only a manifest signed with the project's Ed25519 key, requires HTTPS, and checks the installer's SHA-256 before running it.
- The signing key is never stored in the repository. The public key is injected at build time from the `UPDATE_PUBLIC_KEY` secret.
- Windows installers are not yet code-signed, so Windows SmartScreen may warn on first run. Verify the checksum before you run an installer.

## Supported versions

Only the latest release receives security fixes.
