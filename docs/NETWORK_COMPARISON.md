# Client-server against native ICE: the same games, the same networks

The same game played two ways, on the same simulated networks, with the same orders, measured the same way:

- **Client-server**: every player connects to our dedicated server, which runs the game and sends each player what it sees. A *server player* below is a player in such a game.
- **Native ICE**: the players connect straight to each other with our native ICE links (libjuice) and play in lockstep, as FAF games do today: every player runs the whole game and waits for every other player's orders. Its links carry the network code native ICE uses by default (`net_GameChannel`), which needs every player on this engine.
- **Java ICE adapter, 2007 game**, as a third column: what a game through FAF's Java ICE adapter sends, the 2007 game's own packets and send settings. The adapter forwards them unchanged, so they ran over the same native ICE links; the adapter program itself was not run.

Issue #529 asked for this. 123 lab games, run on 2026-12-06; the lab, the players and the measures are under [Method](#method), the tools in `tools/netcompare`.

## Answers

**Is client-server as good as native ICE, or better?** Better for the player in most of what was measured, with one gap to close first.

- **Orders show sooner**: 166-323 ms at the median for round trips of 0-150 ms, against about 545 ms with native ICE, which always waits its 500 ms order delay (`net_Lag`).
- **A bad connection hurts only its own player.** With native ICE every player waits for the slowest link, so one bad line slows everyone.
- **It holds up under heavier random loss**: real time at up to 20 % loss on every connection, where native ICE links start dropping from 8 % and the game runs at half speed at 16-20 %.
- **Where it is weaker**: its views come with short gaps, which the client covers by predicting up to two beats; loss in bursts leaves 320-530 ms a minute of still picture, where native ICE stays still up to 8 %. **A 10-second cut or a changed home address ends the player's game**, because the game client never reconnects; native ICE freezes everyone for about 11 s and goes on. A player's download grows with the game, to about 100 KB/s late in a 4v4.

**Is native ICE better than the Java ICE adapter?** On the network, yes. The adapter forwards the 2007 game's packets unchanged; the adapter program itself was not run, the packets it carries were, over the same native ICE links.

- **The Java ICE adapter's traffic gives way to loss**: 0.6 s a minute of still picture at 1 % loss on every connection, 5.0 s at 3 %, 13.1 s at 5 %, and half speed on the `worst` profile. Native ICE stood still 0 ms a minute in all of these.
- **With a clean network both take the same time**, about 545 ms for an order, set by the 500 ms order delay.
- Native ICE's own network code needs every player on this engine; a link to a player on the 2007 game falls back to the 2007 game's packets.

## Summary

- **Client-server shows an order sooner in nearly every condition.** Median order to screen: 166 ms with no delay and 225-323 ms at RTT 50-150 ms with jitter, against 543-549 ms for native ICE at every round trip; native ICE's figure is the 500 ms `net_Lag` plus up to a beat. They meet only at the bench's `worst` profile on every connection (client-server 534 ms, native ICE 574 ms at the median).
- **In client-server a bad connection hurts only its own player; in native ICE it hurts everyone.** With `worst` on one connection the server's other three players saw 175 ms and nothing standing still; with the adapter's traffic all four players stood still 5 s a minute.
- **Native ICE almost never stood still**: not with jitter up to 120 ms on every connection, random loss up to 5 %, loss in runs up to 8 %, slow, busy or mobile lines, an RTT episode, 2 to 8 players, strict NAT through the relay, or a 40-minute game. Its 500 ms lead absorbs what the network does. **The server's real views paused a little almost everywhere** (0-200 ms a minute on good connections, 0.5-1.4 s a minute under loss, more as a long game grows), but nearly every pause was short enough for the client's two made-up beats to cover: what is left is under 80 ms a minute in every condition except loss in runs (320-530 ms a minute) and a cut line.
- **Where each design breaks:**
  - native ICE: from 8 % random loss each way on every connection, libjuice's consent checks go unanswered for 30 s, the link drops and every player waits 5-12 s for it; at 16-20 % the game ran at half speed. A 10 s cut or an address change froze everyone for 11-12 s and the game went on.
  - Java ICE adapter, 2007 game: from 1 % loss on every connection (616 ms a minute standing still at 1 %, 5.0 s at 3 %, 13.1 s at 5 %; 27.7 s at `worst`, about half speed).
  - client-server: **a 10 s cut or a changed home address ends that player's game**, because the game client never reconnects; a busy line without smart queueing raised that player's median order to 689 ms.
- **Bandwidth:** a server player sends about 1 KB/s and receives the game's views, 20-24 KB/s early and about 100 KB/s late in a 4v4; a native ICE player sends and receives about the same, 5, 23 and 67 KB/s with 2, 4 and 8 players.
- **No native ICE player reported a desync** (288 player logs, `desync-reports=0`), and every server player's views decoded with every checksum matching.

## Test A: how long an order takes to reach the screen

The 4v4 (4 measured players, 4 AIs), 10 minutes of play in each design, the same orders (the typical schedule, about 2,000 measured orders a game), on every home connection the condition in the first column. Each native ICE link crosses two home connections, each server path one.

![Order given to shown on screen, round trip 100 ms with jitter](images/net-comparison/latency_cdf_r100.svg)

![Order to screen by round trip, median](images/net-comparison/latency_p50_by_rtt.svg)

![Order to screen by round trip, 99th percentile](images/net-comparison/latency_p99_by_rtt.svg)

![Order to screen by loss on every home connection, 99th percentile](images/net-comparison/latency_p99_by_loss.svg)

![Time the picture stood still, by condition](images/net-comparison/stall_test_a.svg)

| Condition | Design | Order to screen, median / 90 % / 99 % / worst (ms) | Client-server: view arrived, median / 99 % (ms) | Stood still (ms a minute; server: real views, in brackets with made-up beats) | Pauses per 10 min | Beats a second |
|---|---|---|---|---|---|---|
| RTT 0, clean | Client-server | 166 / 212 / 227 / 271 | 67 / 137 | 51 (0) | 0.0 | 9.99 |
| RTT 0, clean | Native ICE | 543 / 585 / 596 / 601 | - | 0 | 0.0 | 9.99 |
| RTT 0, clean | Java ICE adapter, 2007 game | 543 / 589 / 596 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 50, jitter | Client-server | 225 / 271 / 290 / 369 | 126 / 201 | 67 (0) | 0.0 | 9.99 |
| RTT 50, jitter | Native ICE | 548 / 589 / 598 / 604 | - | 0 | 0.0 | 9.99 |
| RTT 50, jitter | Java ICE adapter, 2007 game | 543 / 585 / 595 / 598 | - | 0 | 0.0 | 9.99 |
| RTT 100, jitter | Client-server | 266 / 310 / 328 / 421 | 167 / 231 | 97 (0) | 0.0 | 9.98 |
| RTT 100, jitter | Native ICE | 544 / 585 / 596 / 600 | - | 0 | 0.0 | 9.99 |
| RTT 100, jitter | Java ICE adapter, 2007 game | 548 / 585 / 598 / 612 | - | 3 | 0.0 | 9.99 |
| RTT 150, jitter | Client-server | 323 / 368 / 407 / 568 | 224 / 311 | 333 (51) | 10.6 | 9.95 |
| RTT 150, jitter | Native ICE | 544 / 585 / 595 / 602 | - | 0 | 0.0 | 10.00 |
| RTT 150, jitter | Java ICE adapter, 2007 game | 544 / 584 / 595 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 100, 1 % loss | Client-server | 283 / 387 / 431 / 472 | 174 / 315 | 1,233 (11) | 6.0 | 9.80 |
| RTT 100, 1 % loss | Native ICE | 548 / 590 / 595 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 100, 1 % loss | Java ICE adapter, 2007 game | 548 / 590 / 708 / 1,235 | - | 616 | 7.9 | 9.89 |
| RTT 100, 3 % loss | Client-server | 362 / 422 / 534 / 700 | 177 / 399 | 834 (8) | 5.4 | 9.87 |
| RTT 100, 3 % loss | Native ICE | 549 / 589 / 595 / 601 | - | 0 | 0.0 | 10.00 |
| RTT 100, 3 % loss | Java ICE adapter, 2007 game | 584 / 789 / 1,321 / 2,387 | - | 5,011 | 98.9 | 9.14 |
| RTT 100, 5 % loss | Client-server | 392 / 495 / 600 / 909 | 187 / 455 | 500 (6) | 2.9 | 9.92 |
| RTT 100, 5 % loss | Native ICE | 545 / 585 / 595 / 601 | - | 0 | 0.0 | 9.99 |
| RTT 100, 5 % loss | Java ICE adapter, 2007 game | 785 / 1,396 / 2,256 / 3,463 | - | 13,060 | 247.4 | 7.80 |

- **Client-server shows an order sooner in every row**: 166 ms at the median with no delay, rising with the round trip to 323 ms at RTT 150, against native ICE's 543-549 ms. Native ICE's figure doesn't move with the round trip: an order goes into the beat `net_Lag` (500 ms) ahead of the one on screen, plus up to one beat's wait, and 500 ms covers every round trip measured here.
- **The server's view buffer adds about 100 ms.** The view holding an order arrived 67-224 ms after it was given (median, RTT 0 to 150); the median order reached the screen 99-101 ms after the median view arrived (164 against 63 ms at RTT 0, 323 against 224 at RTT 150). That is the price of a smooth picture from views that arrive unevenly.
- **Native ICE never stood still**, at any round trip or at up to 5 % loss on every home connection, and kept real time (9.99-10.00 beats a second). Its 500 ms absorbs what the network does, and native ICE repeats each datagram in the next ones, so a lost one costs no resend wait.
- **The Java ICE adapter's traffic** matches native ICE up to RTT 150 with jitter, then breaks down under loss: at 1 % its slowest orders took 1.2 s and the picture stood still 616 ms a minute; at 3 % 5.0 s a minute and the game ran at 9.14 beats a second; at 5 % 13.1 s a minute (22 % of play), 247 pauses in 10 minutes and 7.80 beats a second. A lost datagram there waits at least 100 ms for its resend, and every player waits for the slowest link.
- **The server's real views pause a little at every condition, and the buffer trades that for latency.** With jitter the gaps between real views added up to 67-333 ms a minute; at RTT 150 10.6 times in 10 minutes for 150 ms or more. Under loss the buffer grows: 1,233 ms a minute at 1 %, 834 at 3 %, 500 at 5 %, while the median order took 283, 362 and 392 ms. **Nearly all of these gaps are short**: the client makes up to two beats past the last real view, and with those covering the first 200 ms of each gap at most 0-51 ms a minute is left in any row (in brackets; see [What is measured](#what-is-measured-and-where)). In client-server a player's stalls should come from that player's own path only; Test B checks it with one bad connection.

### Above net_Lag, in beats, and inside bursts

Native ICE's own cost is the time an order took beyond `net_Lag` (shown minus given minus 500 ms). In beats, an order counts from the beat on screen when it was given to the beat that showed it.

| Condition | Native ICE: above net_Lag, median / 90 % / 99 % / worst (ms) | Java ICE adapter, 2007 game: above net_Lag | Beats, median / 99 %: client-server; native ICE; Java ICE adapter |
|---|---|---|---|
| RTT 0, clean | 43 / 85 / 96 / 101 | 43 / 89 / 96 / 100 | 1 / 2; 6 / 6; 6 / 6 |
| RTT 50, jitter | 48 / 89 / 98 / 104 | 43 / 85 / 95 / 98 | 2 / 2; 6 / 6; 6 / 6 |
| RTT 100, jitter | 44 / 85 / 96 / 100 | 48 / 85 / 98 / 112 | 2 / 3; 6 / 6; 6 / 6 |
| RTT 150, jitter | 44 / 85 / 95 / 102 | 44 / 84 / 95 / 100 | 3 / 4; 6 / 6; 6 / 6 |
| RTT 100, 1 % loss | 48 / 90 / 95 / 100 | 48 / 90 / 208 / 735 | 2 / 4; 6 / 6; 6 / 7 |
| RTT 100, 3 % loss | 49 / 89 / 95 / 101 | 84 / 289 / 821 / 1887 | 2 / 4; 6 / 6; 6 / 11 |
| RTT 100, 5 % loss | 45 / 85 / 95 / 101 | 285 / 896 / 1756 / 2963 | 2 / 5; 6 / 6; 6 / 18 |

- **With native ICE the network added nothing**: 43-49 ms above `net_Lag` at the median and 101-104 ms at worst in every row, which is the wait for the next beat (0-100 ms) and no more. Every order showed 6 beats after the one on screen (`net_Lag`'s 5 and the open one).
- **With the adapter's traffic loss shows up here first**: at 1 % the 99th percentile was 208 ms above `net_Lag`, at 3 % 821 ms and at 5 % 1,756 ms (18 beats).
- **Client-server showed an order 1-3 beats later at the median**, rising with the round trip.

Orders inside bursts, taken here as orders given in a second in which that player gave 10 or more, against the rest:

| Run | Design | Orders in bursts: n, median / 99 % (ms) | Other orders: n, median / 99 % (ms) |
|---|---|---|---|
| A-r100-sv | Client-server | 505, 279 / 321 | 1469, 263 / 327 |
| A-r100-ls | Native ICE | 505, 543 / 597 | 1485, 543 / 595 |
| A-r100-lx | Java ICE adapter, 2007 game | 505, 544 / 590 | 1485, 548 / 599 |
| A-l5-sv | Client-server | 505, 409 / 562 | 1466, 387 / 603 |
| A-l5-ls | Native ICE | 504, 544 / 598 | 1482, 548 / 595 |
| A-l5-lx | Java ICE adapter, 2007 game | 573, 819 / 2174 | 1683, 769 / 2304 |
| B-heavy-sv | Client-server | 3462, 282 / 722 | 1858, 262 / 332 |
| B-heavy-ls | Native ICE | 3502, 544 / 595 | 1867, 548 / 595 |
| B-heavy-lx | Java ICE adapter, 2007 game | 3511, 550 / 597 | 1867, 548 / 596 |

- **A burst costs native ICE nothing**: the beat carries the whole burst, so orders in bursts showed as fast as the others.
- **In client-server a burst waits behind itself.** With the typical orders the burst orders took 279 ms at the median against 263 ms. With the `heavy` orders and their 4,065-message action, the 99th percentile of the burst orders was 722 ms against 332 ms for the rest.

Order counts: about 1,970-1,990 measured orders a run (4 players). The Java ICE adapter's traffic at 5 % loss gave 2,256: the schedule runs on the clock, and that game took longer to play its 6,000 beats. Every order given in the measured window reached the screen in every run. No native ICE player reported a desync (all 56 player logs of Test A: `desync-reports=0`).

The RTT 0 server row is a repeat: the first run overlapped another job on the same processors for its first two minutes. The repeat matched it within 2 ms at the median (166 against 164 ms) and stood still 51 ms a minute against 187.

## Test B: how steady the game stays, and whose game a bad connection spoils

4 measured players and 4 AIs, 5 minutes of play a run (the sweeps 3 minutes), the typical orders. Each condition was run twice: on **every** home connection, and on **one** (player 1's) with the others clean. The conditions are the bench's profiles from [NETWORK_MEASUREMENTS.md](NETWORK_MEASUREMENTS.md), set on a home connection with half the bench's one-way delay, so two players with the same profile are the bench's delay apart and a player is half that from the server (`equal0` layout: no delay in the core).

| Profile | Delay each way (ms) | Jitter (ms) | Loss each way |
|---|---|---|---|
| lan | 0.5 | 0.5 | 0 |
| good | 10 | 3 | 0.1 % |
| typical | 20 | 10 | 0.5 % |
| wifi | 15 | 25 | 2 %, in runs of 3 |
| bad | 40 | 30 | 3 %, in runs of 2 |
| worst | 75 | 50 | 5 % |

### Every home connection

![Time the picture stood still, conditions on every home connection](images/net-comparison/stall_all_all.svg)

| Profile | Client-server: order to screen, median / 99 % (ms) | Client-server: stood still (ms a minute; with made-up beats) | Native ICE: median / 99 % | stood still | Java ICE adapter, 2007 game: median / 99 % | stood still | beats a second |
|---|---|---|---|---|---|---|---|
| lan | 166 / 224 | 11 (0) | 539 / 595 | 0 | 554 / 595 | 0 | 10.00 |
| good | 176 / 239 | 29 (0) | 555 / 599 | 0 | 553 / 600 | 0 | 9.99 |
| typical | 202 / 272 | 40 (0) | 548 / 599 | 0 | 544 / 595 | 0 | 9.99 |
| wifi | 202 / 334 | 683 (79) | 549 / 595 | 0 | 544 / 646 | 467 | 9.92 |
| bad | 350 / 544 | 466 (31) | 549 / 595 | 0 | 711 / 2,118 | 10,670 | 8.19 |
| worst | 534 / 962 | 518 (40) | 574 / 715 | 1,817 | 1,734 / 4,791 | 27,673 | 5.37 |

The last column is the adapter traffic's rate; client-server kept 9.90-10.00 beats a second and native ICE 9.66-10.00.

- **Client-server still shows orders sooner**, up to `worst`, where its median (534 ms) meets native ICE's (574 ms) and its 99th percentile (962 ms) passes it (715 ms).
- **Native ICE stood still only at `worst`**: 1,817 ms a minute and 9.66 beats a second. There a player-to-player path has a 300 ms round trip, 50 ms of jitter on each of its two connections and about 10 % loss each way, and some beats come after the 500 ms lead is spent. Every link stayed up (no ICE restart in the run).
- **The server's real views paused 466-683 ms a minute from `wifi` on**, a little under 1 % of play, with 6.5-12.9 pauses of 150 ms or more in 10 minutes; the client's made-up beats would leave 31-79 ms a minute of it.
- **The Java ICE adapter's traffic breaks down from `bad` on**: 10.7 s a minute at `bad` and 27.7 s a minute (46 % of play) at `worst`, where the game ran at 5.37 beats a second, about half speed.

### One home connection: that player, and the others

![Time the picture stood still for the player on the bad connection](images/net-comparison/stall_one_bad.svg)

![Time the picture stood still for the other players](images/net-comparison/stall_one_others.svg)

| Profile on player 1 | Client-server: player 1, median order (ms) / stood still (with made-up beats) | Client-server: the others, median / stood still | Native ICE: player 1 / the others stood still | Java ICE adapter, 2007 game: player 1 / the others stood still |
|---|---|---|---|---|
| wifi | 220 / 724 (25) | 173 / 0 | 0 / 0 | 0 / 0 |
| bad | 375 / 309 (43) | 173 / 24 | 0 / 0 | 142 / 156 |
| worst | 512 / 588 (50) | 175 / 0 | 0 / 0 | 5,061 / 5,022 |

`lan`, `good` and `typical` on one connection gave no stall over 5 ms a minute in any design.

- **In client-server only the player on the bad connection pays**: their orders take longer and their picture stands still, while the other three see 173-175 ms and nothing standing still.
- **In native ICE everyone pays alike, because every player waits for the slowest link.** With native ICE there was nothing to pay up to `worst` on one connection. With the adapter's traffic one `worst` connection made all four players stand still 5 s a minute.

### Where each design starts to stall

Jitter or loss on every home connection, round trip 100 ms (25 ms each way on every connection), 3 minutes a run. Loss comes in two kinds: independent (each datagram lost on its own) and in runs of 4 on average (Gilbert-Elliott, as Wi-Fi and a congested line lose). The Java ICE adapter's traffic was left out of the sweeps: Test A and the tables above already show where it gives way.

![Time the picture stood still as jitter grows](images/net-comparison/sweep_j_stall.svg)

![Order to screen, 99th percentile, as jitter grows](images/net-comparison/sweep_j_p99.svg)

![Time the picture stood still as loss grows](images/net-comparison/sweep_l_stall.svg)

![Order to screen, 99th percentile, as loss grows](images/net-comparison/sweep_l_p99.svg)

![Time the picture stood still as loss in runs grows](images/net-comparison/sweep_b_stall.svg)

![Order to screen, 99th percentile, as loss in runs grows](images/net-comparison/sweep_b_p99.svg)

- **Jitter never stalled native ICE** up to 120 ms on every connection (0 ms a minute, 99th percentile 595-596 ms). The server's buffer gives way gradually: 28 ms a minute at 20 ms jitter, about 100 at 40-60, 213 at 80 and 406 at 120 (at most 5 ms a minute with made-up beats), with its 99th percentile rising from 318 to 610 ms.
- **Loss stalls native ICE from 8 % on.** Up to 5 % each way on every connection (about 10 % on a player-to-player path) it stood still 0 ms a minute. At 8 %, 4.7 s a minute and the slowest orders 12.9 s. The beats still got through while a link was up: **the ICE links dropped.** libjuice declared a working direct link lost ("Lost connectivity"), and the link spent 5-12 s reconnecting while every player waited. At 16 and 20 % that happened again and again: the picture stood still 19.0 and 30.3 s a minute and the game ran at 6.83 and 4.93 beats a second ([Problems found](#problems-found), 2).
- **The server held up under loss** with 476-1,443 ms a minute of gaps between real views from 2 to 20 % (6-68 ms a minute left with made-up beats) and kept 9.78-9.93 beats a second. Its buffer grows with loss, so the picture stands still less at 5 % than at 2 % while orders take longer (median 288 ms at 2 %, 630 ms at 20 %).
- **Loss in runs turns it round.** Native ICE stood still 0 ms a minute up to 5 %, 15 at 8 % and 694 at 12 %, with no link lost. The server's real views paused 1.3-1.8 s a minute at every rate from 2 % on, from 5 % on two to four times as much as with the same loss spread out, and these gaps are long: 320-530 ms a minute is left with made-up beats, and its slowest orders took 0.5-1.1 s (99th percentile): a run of lost datagrams holds up every view behind it until the resend.

### Slow and busy lines

On player 1's connection only. `dsl`: 6 Mbit/s down, 768 kbit/s up, 300-400 ms of router buffer. `slow2m`: 2 Mbit/s down, 512 kbit/s up. `mobile`: 8 / 2 Mbit/s, 35 ms each way, 15 ms jitter, 0.5 % loss, 500 ms of buffer. `busyline`: 20 / 2 Mbit/s with 300 ms of buffer, and another device in the same home downloading and uploading as fast as the line allows. **With SQM** the router shares the line fairly between flows and keeps its queue short (fq_codel), as routers with smart queue management do; the other device still got 18.6 Mbit/s down and 1.43 Mbit/s up.

| Line | Client-server: player 1, median / 99 % (ms), stood still (with made-up beats) | Native ICE: player 1, median / 99 %, stood still |
|---|---|---|
| dsl | 188 / 247, 0 | 545 / 595, 0 |
| slow2m | 186 / 436, 0 | 534 / 595, 0 |
| mobile | 271 / 390, 527 (0) | 549 / 596, 0 |
| busyline | 689 / 856, 151 (22) | 554 / 595, 19 |
| busyline, router with SQM | 208 / 250, 22 (0) | 544 / 595, 0 |

- **Neither design needs much line for one player.** A 512 kbit/s upload carried both on player 1's connection (the bandwidth chart below shows what each sends; with 8 players a native ICE player sends 67 KB/s, more than such a line carries).
- **A busy line hurts the server player more.** The other device fills the router's buffer, and the views wait in it: the server player's median order took 689 ms, against 166 ms for the other players. Native ICE's 500 ms lead absorbed the same queue (554 ms, standing still 19 ms a minute). **A router with SQM removes it:** the server player's median went back to 208 ms.

### Events on one connection

Player 1's connection, typical otherwise.

| Event | Client-server: player 1 | Client-server: the others | Native ICE (everyone) | Java ICE adapter, 2007 game (everyone) |
|---|---|---|---|---|
| 3 minutes of 100 ms more delay and 40 ms jitter | median 523 ms, stood still 638 ms a minute (61 with made-up beats) | 164 ms, 0 | 534-540 ms, 0 | 543-560 ms, 936-956 ms a minute |
| The connection cut for 3 s at 1:00, then for 10 s at 2:30 | 3 s: views up to 3.1 s late, then on; **10 s: lost for good** (the link gives up after 10 s of silence and the client doesn't come back) | 174 ms, 0 | everyone stood still 2.7-2.8 s, then 11.7 s; the game went on | the same: 2.9-3.4 s, then 11.7 s |
| The home's public address changes (router restart, mobile handover) | **lost for good**: the game client has no reconnect | 176 ms, 14 ms a minute | ICE reconnected; everyone stood still about 11 s | the same, about 11 s |

- **An RTT episode stays with its player on the server** (523 ms median for that player for the 3 minutes) and **disappears into native ICE's 500 ms lead**.
- **A cut of 10 s or a changed address ends a server player's game.** The client's link counts the server as gone after 10 s without a datagram (`NetChannel` `timeoutUs`), and the game client connects to the server once and has no way back in (`ServerConnect`). The server keeps the seat for 60 s ("Seat 1001 lost the connection: 60 s to come back") and then takes it out ("didn't come back in time"). A 3 s cut cost the server player 3 s and nobody else anything. The native ICE links noticed the silence, ran ICE again and came back on the new address, at the cost of an 11 s freeze for all four players. Client-server needs a reconnect in the client before it can match that.

### Connecting

| | Client-server | Native ICE (both columns) |
|---|---|---|
| Games where every player connected | every one (205 test players, each joined once) | every one (72 games, 898 link ends) |
| Time to connect | each test player's handshake: median 0.3 s, 90 % 0.5 s, 99 % 1.3 s, worst 8.9 s | each link: median 1.03 s, 90 % 1.77 s, 99 % 6.82 s, worst 21.4 s |
| Links through the TURN relay | none needed: players connect out to the server | 94 of 886 link ends behind the ordinary home routers (11 %), every one of the 12 behind symmetric NAT |
| Second attempts | none | 9 of 898 link ends needed a second ICE attempt |

The run that never connected a server player (the first SQM run) was the lab's fault and is left out ([Method](#the-network)). Links that dropped mid-game are in [Problems found](#problems-found), 2.

### Distances, player counts, heavy orders and strict NAT

Jitter on every home connection (5 ms), 10 minutes a run (symmetric NAT 3 minutes). `equal25` is Test A's RTT 100 layout. `nearfar`: the players 40 ms apart (round trip), the server 120 ms from each. `spread`: the players 10, 25, 45 and 80 ms from the core each way, so 70-250 ms apart, and the server 5 ms from the core. `heavy`: every player gives the 99th-percentile orders of the schedule table, with one action of 4,065 messages. Symmetric NAT: every home router gives each destination its own port, so no direct link can form.

| Run | Client-server: median / 99 % order (ms), stood still (ms a minute; with made-up beats) | Native ICE: median / 99 %, stood still |
|---|---|---|
| RTT 100 with jitter, 4 players (Test A) | 266 / 328, 97 (0) | 544 / 596, 0 |
| 2 players | 264 / 329, 196 (0) | 554 / 595, 0 |
| 8 players (no AIs: a quiet game) | 262 / 317, 0 | 544 / 595, 0 |
| `nearfar` | 290 / 353, 67 (0) | 544 / 595, 0 |
| `spread` | 255 / 392, 39 (0) | 549 / 595, 0 |
| `heavy` orders | 273 / 711, 38 (0) | 545 / 595, 0 |
| symmetric NAT | 263 / 320, 9 (0) | 549 / 596, 0 |

- **Distance moves the server's figure and not native ICE's.** Players close together and far from the server (`nearfar`) still got their orders sooner on the server (290 against 544 ms): 120 ms of round trip plus the server's beat and buffer stays under native ICE's 500 ms lead.
- **A flood of orders slows the server's slowest orders:** with the 4,065-message action the server's 99th percentile went from 328 to 711 ms; native ICE's stayed at 595, and at 596 with the adapter's traffic, which also stood still 0 ms a minute.
- **Strict NAT costs neither design anything here.** With symmetric NAT every native ICE link went through the TURN relay (each of the 12 link ends reported a path through the relay, `player-*.out`), and the game stood still 0 ms a minute. The server's players connect out to it, so NAT never matters to them.
- No native ICE link dropped and no player reported a desync in any of these runs (`desync-reports=0`).

### A 40-minute game

The 4v4 for 40 minutes with the busy orders (the 90th-percentile player), `typical` on every home connection.

| Design | Order to screen, median / 99 % / worst (ms) | Stood still (ms a minute) | Beats a second | Each player received / sent (KB/s, mean) |
|---|---|---|---|---|
| Client-server | 234 / 350 / 514 | 592 (5 with made-up beats) | 9.90 | 56.6 / 1.8 |
| Native ICE | 549 / 596 / 636 | 2 | 10.00 | about 17.2 / 17.2 |

The server played 40:00 of game time in 40:01 of real time (`server.out`), but **the gaps between its players' real views grew with the game**: 0.1-0.4 s in the first 5 minutes, 2.2-3.0 s in minutes 10-15 and 5.1-6.7 s in minutes 35-40 for each player. Over the same time a player's download grew from 10 KB/s on the wire in the first 5 minutes to 65 KB/s in minutes 15-20 and 101 KB/s in minutes 35-40 (the test player's rate lines). The 5-minute `typical` run (9.99 beats a second, 40 ms a minute) saw only the start of this. The gaps stayed short: with the client's made-up beats 5 ms a minute is left over the 40 minutes, so a player would mostly see predicted motion, not a still picture. Native ICE stood still 0.1-0.7 s in its first 5 minutes and almost nothing after, at any size of game.

### What each player sends and receives

![What a player sends and receives](images/net-comparison/bandwidth.svg)

Round trip 100 ms with jitter, 10 minutes. A server player receives the views of the game and sends its orders, about 1 KB/s whatever the game. A native ICE player sends every beat to every other player and receives as much, so its traffic grows with the number of players: 5 KB/s with 2, 23 with 4 and 67 with 8, native ICE's repeats included. The server player's download grows with the game instead (20-24 KB/s in these 10-minute games, 101 KB/s in the last 5 minutes of the 40-minute game).

## Problems found

1. **A 10-second cut or a changed address ends a server player's game.** The client's link counts the server as gone after 10 s without a datagram, and the game client connects to the server once (`ServerConnect`), so a player whose line drops for 10 s, or whose home gets a new public address mid-game (a router restart, a mobile handover), is out for the rest of the game. The server keeps the seat for 60 s; nothing comes back. The client's link can start over (`CClientLink::Reconnect`), but only the test player calls it. Native ICE came through both: the 10 s cut froze every player for 11.7 s, and after the address change the links ran ICE again and came back on the new address, with an 11 s freeze for every player. Client-server needs the client to reconnect on its own before it holds up as well here.
2. **Native ICE links drop under heavy loss.** libjuice keeps a link only while the other side answers its consent checks (RFC 7675: one check every 4-6 s; the link is given up after 30 s without an answer). A check and its answer cross four lossy home connections, so at 8 % loss each way on every connection about 28 % of checks go unanswered (1 - 0.92⁴), and five or six in a row happened 0-3 times in each 3-minute 4-player game (three games at 8 %). The link then runs ICE again, which took 5-12 s, and every player waits for it. In a run of the same condition with libjuice's debug log, the longest wait between answers was 15-21 s on each link. Ways out: retransmit a consent check that got no answer, as libjuice already does for connectivity checks; or keep the game on the old path while a new ICE attempt runs. Below 8 % no link dropped in any run; at 16 and 20 % it happened again and again and the game ran at 6.83 and 4.93 beats a second, while the server kept 9.91-9.93.
3. **The Java ICE adapter's traffic gives way to loss.** The 2007 game's packets and send settings, what a game through FAF's Java ICE adapter carries, stood still 5.0 s a minute at 3 % loss and 13.1 s at 5 % on every connection (Test A), 10.7 s at `bad` and 27.7 s at `worst` (Test B). One `worst` connection made all four players stand still 5 s a minute. Native ICE stood still 0 ms a minute in all of these.
4. **A busy line hurts a server player.** With another device filling the router's buffer, the server player's median order took 689 ms (the others 166 ms): the views wait in the router's queue. Native ICE's lead absorbed the same queue. A router with smart queue management (fq_codel) brought the server player back to 208 ms.
5. **The server's real views pause a little everywhere.** Gaps between real views added up to 0-196 ms a minute on clean or near-clean connections, up to 1.4 s a minute at 1-2 % loss and 1.3-1.8 s with loss in runs; the longest single gap was 1.12 s (8 % loss in runs) and 0.53 s with spread-out loss. The buffer grows under loss, which trades pauses for latency (more loss, fewer pauses, slower orders). The client's two made-up beats cover nearly all of it (under 80 ms a minute left everywhere but loss in runs, 320-530, and cut lines); how those made-up beats look on a real screen, where units move on a guess and are corrected when the view comes, was not checked.
6. **The server's real views pause more as a game grows.** In the 40-minute game on `typical` connections the gaps added up to 0.1-0.4 s in the first 5 minutes and 5.1-6.7 s in the last 5 (5 ms a minute left with made-up beats over the whole game), while a player's download grew from 10 to 101 KB/s and the server kept real time. Native ICE stood still almost nothing after its first 5 minutes. The server's own processor was not the cause: a beat took 45 ms at the median and 64 ms at most of its 100 ms (the server's status lines). Why the stalls follow the size of the views was not measured further; more datagrams per view, each one a chance for a loss to hold the view up, is the likely reason. The test players' own processor is not: 20 minutes of the same game with one processor for each test player instead of one for two grew the same way (0.1-0.4 s in the first 5 minutes, 2.9-3.9 s in minutes 10-15, against 2.2-3.0 s with shared processors).

## Not done

- **The Java ICE adapter's own process.** What it carries ran (the 2007 game's packets and send settings over native ICE links); its NAT handling, its relay choice, its keepalives and dropped-player timeout, and its process between the game and the network did not. Where native ICE links dropped under heavy loss ([Problems found](#problems-found), 2), that is libjuice's consent check, so it describes the native links, not the adapter. The comparison's native ICE is the native mode (`/nativenet`).
- **The real internet.** Every figure here is from the lab. [SERVER_NETWORK_MEASUREMENTS.md](SERVER_NETWORK_MEASUREMENTS.md) has server games over one real internet path; native ICE games over the real internet were not measured the same way.
- **Real game clients.** Neither the test player nor the native ICE player draws; a Windows client's frame time comes on top of both designs' figures alike. The end points differ slightly: the server figure goes through the client's display model, which takes beats on 60 fps frames, and the native ICE figure ends when the beat reaches the session, without that rounding (up to 17 ms).
- **A real client's clock.** The native ICE player takes one beat every 100 ms and does not make up a late one (`--pace 100`), and kept 9.99-10.00 beats a second wherever the network allowed. A real client with the default clock ran 103.9 ms a beat in an idle 2-player game (issue #287), which would add about 20 ms to native ICE's figures here (5 beats of `net_Lag` in about 520 ms) and run the game about 4 % slow.
- **Repeats of each run.** Each condition was played once (seed 1). Three conditions ran twice. 5 % loss with RTT 100 in Test A (10 minutes) and in the loss sweep (3 minutes): the server's median order 392 and 377 ms and its gaps 500 and 476 ms a minute, native ICE's median 545 and 549 ms and 0 both times. The server at 1 % and 3 % loss again with another order schedule (seed 2): median 285 against 283 ms and 365 against 362 ms, gaps 1,134 against 1,233 and 755 against 834 ms a minute (7-9 against 8-11 with made-up beats). Run-to-run spread beyond that was not measured.
- **Rejoining.** Native ICE's rejoin (`net_RejoinAccept`) is off by default and was off here; client-server's player has no reconnect (problem 1).
- **Orders inside bursts measured on their own**, **uneven delay each way**, and **router rules by port or a priority mark (DSCP)**: the runs cover bursts of orders (the schedules and the `heavy` run), equal delay each way and a router that shares its queue fairly (SQM), not these.
- **A distant relay.** The lab's TURN server sits at the core with no delay of its own, so a relayed link took no detour; a real relay adds path length, most in layouts like `nearfar` and `spread`.
- **The real client after a cut.** That a server player stays out after a 10 s cut or an address change was run with the test player and read from the game client's code (it builds the same link with the same 10 s limit and never calls `Reconnect`); the game client itself was not run through a cut.
- **Slow lines on every connection.** The slow, mobile and busy lines ran on player 1's connection only, and the bench's 256 kbit/s uplink not at all; with every player on a slow uplink, native ICE's upload, which grows with the player count, would meet the limit first.
- **Other work on the machine.** Each run's container was pinned to its own processors, but other containers on the same machine (up to 18 processors' worth, not pinned) could use the same ones; only the RTT 0 server run is known to have overlapped another job, and it was repeated.
- **Separate machines.** Every place in the lab ran on one machine, each process pinned to its own processors ([The machine](#the-machine)); the RTT 0 rows show what the machine adds (native ICE 0 ms a minute standing still, the server 51).
- **More player counts under bad conditions.** Test A ran with 4 measured players; 2 and 8 players ran once each, with jitter only, and the 8-player match has no AIs, so its server game is quiet. A busy 8-player server game on a 2 Mbit/s line was not run.

## Method

Both designs ran in the same lab, one game at a time, with the same match, the same orders and the same networks, and each was measured at the same two points: when a player gave an order, and when the beat holding it reached that player's screen.

### The network

The lab is a small simulated internet on one server (`tools/netcompare/lab.py`). Every box below is a Linux network namespace, not a real machine: each player's game sits in a simulated home behind a simulated home router, and the server and a STUN/TURN relay sit on the simulated internet.

![The lab's simulated network, and how each design connects its players](images/net-comparison/lab_network.svg)

- **Every simulated home has its own router** that translates addresses (NAT) and drops unasked-for traffic, as a real home router does, so native ICE's links have to cross NAT as players' links do. Native ICE players find each other through ICE (libjuice, the native links), with a STUN and TURN server on the internet side; a link that can't go direct goes through the relay. With `--nat symmetric` every router gives each destination its own port, as mobile and carrier-grade NAT do, so direct links fail. Server players connect out to the server's address.
- **Distances.** A layout gives each place a one-way delay to the internet's core. In the `equal` layouts every place, the server included, is the same distance away, so both designs see the same round trip: two players are as far apart as a player and the server. `nearfar` puts the players 40 ms apart and 120 ms from the server; `spread` puts them 40 to 180 ms apart and the server in the middle.
- **Conditions are set on the home connection**, both ways: delay, jitter (netem's paretonormal: mostly small, now and then large), loss (independent, or in runs: a Gilbert-Elliott model), a bandwidth with the router's buffer (tbf), and on one line another device downloading and uploading as fast as it can (iperf3). A router with smart queue management shapes its own line with fq_codel, and that line's delay, jitter and loss then sit one hop further, in a bridge standing for the modem: on Linux 6.1 fq_codel below netem stops the line for good the first time fq_codel drops a datagram. The server's data-centre link has only its delay. So a native ICE link crosses two home connections, the server path one: that is where the two designs differ in reality too.
- **Timed events** on one player's connection, timed from when the lab started the players. Play began about 4 s after that in client-server and about 22 s after in native ICE (its links and loading), so an event at 60 s fell about 56 s into a server game and 38 s into a native ICE game: outages of 3 and 10 s, a 3-minute stretch of 100 ms more delay with 40 ms jitter (an RTT episode, as one flow had in the internet runs of [SERVER_NETWORK_MEASUREMENTS.md](SERVER_NETWORK_MEASUREMENTS.md)), and a change of the home's public address.

### The game and the players

The match files (`tools/netcompare/matches.py`) are Seton's Clutch with 2, 4 or 8 measured players and AIs in the other spots, seed 5151, sandbox victory so the game runs its whole length; the 4-player one is the 4v4 of the server's earlier runs. Each measured player is:

- **Client-server:** `server --match` on the server's address and one test player (`faf_server_probe`) per seat in that player's home. The test player decodes every view as a client does and checks it against the server's checksums.
- **Native ICE:** one `headless --live-match` per seat in that player's home. It builds the launch from the same match file as every player of a lobby does (`BuildLaunchInfo`), links every other player over the native links, and plays from beat 1 at the game's own pace (`--pace 100`, one beat per 100 ms as a live session takes them). The links carry native ICE's own network code (`net_GameChannel`, on by default); **the Java ICE adapter's traffic** runs the same links with the 2007 game's packets and send settings (`net_GameChannel=0`, `net_NativeNetRedundancy=0`, `net_FlushBeats=0`, `net_FastRetransmit=0`, `net_MaxSendRate=2048`, `net_MaxBacklog=2048`). That is what a game through FAF's Java ICE adapter carries today: the adapter forwards the game's datagrams unchanged, so the transport inside is the part that decides how the game holds up; the adapter's own process and its NAT handling were not run.

`net_Lag` stays at the shipped 500 ms: FAF's `lua/userInit.lua` blocks it in the console, so 500 ms is what players get. The other switches are at their defaults.

### The orders

Every measured player gives the same orders in both designs, from one schedule file per player (`tools/netcompare/schedule.py`). A schedule follows the per-player figures of 270 FAF games quoted in issue #529: actions at the player's average rate, one unit most of the time and a selection now and then (the game sends one message per unit); one 10-second peak at the busiest-10-second rate with the busiest second's flood inside it; and smaller bursts and floods through the game. Each order moves one of the player's units 8 world units east or west, the units in turn.

| Profile | Orders a minute | Busiest 10 s, a minute | Busiest second | Used in |
|---|---|---|---|---|
| typical (the median player) | 51-54 | 408-540 | 50-54 | every run unless said |
| busy (90th percentile) | 93-99 | 870-1,086 | 101-104 | the 40-minute game |
| heavy (99th percentile), plus one action of 4,065 messages | 148-155 before the big action | 2,946-3,216 | 4,065 | the order-load run |

The table's figures are the generated schedules', 10 minutes, seeds 1-3. The big action is the largest one in the sample (271 factories each queueing 15 bombers).

### What is measured, and where

| | Native ICE | Client-server |
|---|---|---|
| An order is given | the player's process issues it at its scheduled time (`ISTIDriver::IssueCommand`), any time within a beat | the test player sends it at its scheduled time |
| It runs in beat B | the beat it was put in (the open beat, `net_Lag` ahead of the one on screen) | the beat the server's answer names |
| It is on screen | beat B is handed to the session (the sync after the sim ran it) | the game client's display starts showing beat B: the arrivals measured, played through the client's own view buffer at its defaults (`remote/client/DisplayModel`) |
| The picture stands still | a beat comes more than 125 ms after the one before it | the display model has a real beat more than 125 ms after the one before it; given twice, as measured and with the made-up beats (below) |

The test player and the native ICE player both draw nothing, so neither figure includes a frame's drawing time, which both designs pay alike. The server's figure includes the view buffer, which only client-server has. The `arrived` figure, when the first view holding the order came, is the server's figure without the buffer.

Figures leave out the first 20 s of play (loading, the first whole view of the map, the buffer's start) and the last 10 s. **Stall** is the time past 100 ms between beats shown, counting only gaps of more than 125 ms (a frame and a half at 60 fps: the display takes beats on frames, so 117 ms is rounding), per minute of play; 60 ms a minute is 0.1 % of play, the threshold [NETWORK_MEASUREMENTS.md](NETWORK_MEASUREMENTS.md) uses. A **pause** is one stall of 150 ms or more. **Beats a second** is beats shown over the time they took: 10 is real time.

**Made-up beats (server only).** When the next real view is late, the game client goes on for up to two beats past the last one it has, predicting the motion (`net_ClientExtrapolateBeats`, 2 by default), and corrects when the real view comes. The display model logs real beats only, so the server's stall is given twice: as the gaps between real views, and in brackets with the first 200 ms of each gap counted as covered by made-up beats, the most they can hide. What a player sees lies between the two: the picture moves through a short gap, on a guess. Native ICE makes nothing up; its figure is the only one.

### The machine

Everything ran on one home high-performance server: two Intel Xeon Gold 6144 (8 cores each at 3.5 GHz, 32 logical processors in all), 46 GB of memory, Debian 12 with Linux 6.1. Two runs went at a time, each in its own container pinned to its own 12 processors and limited to 20 GB of memory, every process inside pinned to its own (a native ICE player two in the 4-player game, five in the 2-player and one in the 8-player; the server two; two test players share one). The round trip 0 runs, with no delay, jitter or loss anywhere, show what the machine itself adds.

## Repeating the runs

[tools/netcompare/README.md](../tools/netcompare/README.md) has the build, the lab image, one run by hand and the report and chart commands. Each run is one `lab.py` call with a design, a match, a length, a layout, a profile on every connection or one, and timed events; the lab writes them into the run's `run.json`.
