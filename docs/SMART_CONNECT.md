# Smart connection

On networks that filter the internet, a VPN often fails in a quiet way: it connects, the app says
"Connected", and then nothing loads, because the censor lets the first packets through and drops
the rest. Blocking also differs from one provider to the next and changes over time, so the
protocol that works today at home may not work tomorrow on a phone network.

Qanat handles this in the client, without any change on your server.

## What it does

1. **Watches the tunnel.** Every second it reads how many bytes were sent and received.
2. **Detects a stalled tunnel.** If the app keeps sending but nothing comes back for 15 seconds, or
   nothing at all comes back for 75 seconds while keep-alives go out, the tunnel counts as dead.
   The first 20 seconds after connecting are ignored, and so is the time right after the
   computer wakes from sleep.
3. **Reconnects once** with the same protocol.
4. **Switches protocol** if that did not help, or if the tunnel never came up within 30 seconds.
   It only uses protocols that are already installed and ready on the same server.
5. **Remembers** the protocol that worked: after 45 seconds of stable use it becomes the
   default for that server.

Each protocol is tried at most once per attempt, so it cannot loop. Pressing Disconnect always ends
the process.

## Which protocol comes next

The order follows one idea: if a UDP tunnel was dropped, another UDP tunnel will probably be
dropped too. So Qanat prefers a different kind of traffic first, and among equal choices the one
that is harder to recognise.

| Rank | Protocol | Looks like |
|---|---|---|
| 1 | XRay (VLESS + REALITY) | Ordinary HTTPS to a normal website |
| 2 | AmneziaWG 2 | Randomised UDP |
| 3 | AmneziaWG | Randomised UDP (older) |
| 4 | OpenVPN | OpenVPN over TCP |
| 5 | WireGuard | Plain WireGuard (easy to block) |

Example: AmneziaWG fails, so XRay is tried next. If XRay also fails, OpenVPN comes before the older
AmneziaWG, because UDP has already failed.

For this to help, **install more than one protocol on your server** (Servers, your server, add a protocol).

## Settings

Settings, Connection:

- **Auto-repair connection**: detect a stalled tunnel and reconnect.
- **Switch protocol automatically**: the protocol change. Off means it only reconnects.

Both are on by default.

## What it cannot do

- It does not help if everything from your server is blocked: for example when the server's IP
  address is blocked, or on networks that only allow a list of approved websites. Then you need a
  different server address.
- XRay does not report traffic counters, so a stalled XRay tunnel is not detected. Qanat still
  switches away from XRay when the connection never comes up.
- Only self-hosted servers have several protocols to switch between.
- The thresholds (15, 75, 20, 30 and 45 seconds) are design choices, tested with simulated traffic
  and not yet on real censored networks. If they are too slow or too eager for your network, open an issue.

## For developers

- `client/core/utils/connectionHealth.*`: stall detector, plain C++, no Qt.
- `client/core/utils/protocolFallback.*`: chooses the next protocol.
- `client/core/controllers/smartConnectController.*`: ties them to the connection.
- Tests: `client/tests/standalone/run.sh` and `run_state_test.sh` (need g++ and Qt 6 Core only).
