# libjuice patch: wait for a direct path before settling on a relay

Baseline: the release archive of libjuice with `libjuice_scfa_turn_release.patch` and `libjuice_scfa_consent_requests.patch` applied. `cmake/ScfaDependencies.cmake` applies them at configure time, in the order of `cmake/settings/tools.cmake`. Written against 1.7.6.

## Patch scope

| File | Change | Load-bearing? |
|---|---|---|
| `include/juice/juice.h` | `juice_config_t.prefer_direct`, off by default | No: off, libjuice behaves as released |
| `src/agent.h` | `juice_agent_t.direct_check_deadline` | Only with the option |
| `src/agent.c` | `juice_create` copies the option; the controlling agent nominates a path over TURN only when no direct check is pending any more, or 5 s after it first had one | **Yes** for Auto in native mode |

## Why

libjuice nominates the best path about 2 s after the first one answers. Behind some routers a direct check gets its answer only with its next retry, at about 3.5 s, so the link stayed on the relay for the whole game although a direct path was there. Data goes over the relay while it waits, so nobody waits for the game.

The engine turns the option on while a link's path is Auto (`src/netlink/Link.cpp`). `NetlinkTests.cpp`, `PreferDirectWhileRelayIsAvailable`, tries both ends of it: a direct path that answers late is taken, and one that never answers leaves the relay.
