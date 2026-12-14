# libjuice 1.7.6 patch: no relay pairs from a public relay to a private address

Baseline: the libjuice 1.7.6 release archive with `libjuice_1_7_6_scfa_turn_release.patch` and `libjuice_1_7_6_scfa_consent_requests.patch` applied. `cmake/ScfaDependencies.cmake` applies the three at configure time, in that order.

## Patch scope

| File | Change | Load-bearing? |
|---|---|---|
| `src/addr.c`, `src/addr.h` | `addr_is_private`: the ranges a relay on the internet can't reach: unspecified, loopback, link-local, RFC 1918 (10/8, 172.16/12, 192.168/16), shared address space (100.64/10, RFC 6598), 0/8, 192.0.0/24, benchmarking (198.18/15), multicast and reserved (224/4, 240/4), unique local (fc00::/7), site-local (fec0::/10), IPv6 multicast (ff00::/8), and the IPv4-mapped forms. The documentation ranges count as public: tests use them for public addresses. `addr_relay_can_reach(relayed, remote)`: same family, and not a public relayed address with a private remote one | **Yes** |
| `src/agent.c` | `agent_add_local_relayed_candidate` and `agent_add_candidate_pairs_for_remote` pair a relayed local candidate with a remote one only when `addr_relay_can_reach` allows it, where they compared the families alone | **Yes** |

Pairs without a relayed local candidate (host and server-reflexive, which libjuice sends from its own socket) are untouched, so two players on one LAN still connect directly.

## Why

libjuice pairs every local relayed candidate with every remote candidate of the same family, the peer's LAN host candidates included. For such a pair it sends a TURN CreatePermission and then data (Send indications) toward the peer's private address through the relay. A TURN server on the internet can't deliver that, and coturn on a host with no route to the address fails the send with ENETUNREACH and deletes the client's whole allocation. Every later request on it gets 438 or 400, and the link can't connect through TURN at all, though both players have a working relay.

Reported by FAForever/juice-ice-adapter (an adapter on the same libjuice), `tests/e2e/LIBJUICE_TURN_REPORT.md`: coturn's log shows `udp send: Network is unreachable` and the allocation closed; with the same filter, the Java ice-adapter's NAT traversal and TURN integration suites passed 21 of 21, from 13 of 21. Their patch is the same rule; this one keeps it in one function the engine's tests can call.

Not reproduced against FAF's own TURN servers: a host with a default route sends the datagram on and loses it upstream instead of failing the send, and a coturn that refuses private peers (`denied-peer-ip`) answers the CreatePermission with 403, which libjuice only logs. On every server the pair can't carry anything, so dropping it costs no connection and saves its checks.

A relay on a private address (a TURN server on the LAN, or on loopback as in tests) still pairs with every remote candidate.

## Tests

`tests/netlink/RelayPairingTests.cpp` (in `scfa_netlink_tests`, which the "Network links" workflow builds and runs on Windows x64; no workflow builds it for x86 or Linux) checks `addr_is_private` at both edges of each range and `addr_relay_can_reach` for public and private relays, both families, and IPv4-mapped addresses. Through `tests/netlink/RelayPairingProbe.c` it also runs libjuice's own pairing on an agent that never gathers: one relayed candidate, added before and after a remote description with a LAN host, a loopback host and a public server-reflexive candidate. A public relay pairs with the server-reflexive candidate alone; a relay on loopback pairs with all three.

## Upstream

libjuice 1.7.6 pairs relayed candidates by family alone. Not reported upstream yet.
