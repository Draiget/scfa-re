# FAF libjuice 1.7.4 patch: consent from the peer's checks

Baseline: the libjuice 1.7.4 release archive with `libjuice_1_7_4_faf_turn_release.patch` applied. `cmake/FafDependencies.cmake` applies both at configure time, in that order.

## Patch scope

| File | Change | Load-bearing? |
|---|---|---|
| `include/juice/juice.h` | `juice_config_t.consent_from_requests`, off by default | No: off, libjuice behaves as released |
| `src/agent.c` | `juice_create` copies the option; after answering an authenticated STUN Binding request from the peer on a succeeded pair, the option renews that pair's consent (`consent_expiry`) as an answer to our own check does | **Yes** for native mode under loss, with `net_NativeNetConsent 1` |

## Why

libjuice keeps a link only while its own consent checks (one every 4 to 6 s, each sent once) get answers; after 30 s without one the pair fails and the link runs ICE again, which freezes every player of a lockstep game for 5 to 12 s. On a lossy path a check and its answer each cross the network, so at 12 % loss on each home connection about 40 % of checks go unanswered, and five or six in a row happen about 1.4 times per 3-minute 4-player game: in seven lab games at 12 % loss there were 10 link failures, every one "Consent expired", while the links still carried the game (docs/NETWORK_COMPARISON.md, Problems found, 2).

The peer sends its own consent checks on the same pair, authenticated with the session's short-term credentials (checked before the request is handled), so each one that arrives shows the peer is still there and still wants this pair's traffic, the thing consent exists to establish. Counting them as well, a working link is dropped only when both directions lose every check for 30 s.

RFC 7675 section 5.1 counts only responses to our own requests, so the option is off by default and the engine turns it on for its native links (`net_NativeNetConsent`, default 1; `Link.h` `consentFromRequests`).

## Result

Lab, 4 players on native ICE, 12 % loss on every home connection, five seeds each played with `net_NativeNetConsent` 0 and 1: with 0, 15 "ICE failed" link drop lines and 6,708 ms a minute frozen on average; with 1, no link drop and 361 ms a minute.

Not reported upstream yet: replayed requests (an on-path attacker resending a captured check) and the RFC text need checking first.
