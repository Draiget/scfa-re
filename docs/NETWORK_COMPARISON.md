# Dedicated server against lockstep: the same games, the same networks

Issue #529. Results are being collected; the sections below the method follow when the runs are in.

## Test A: how long an order takes to reach the screen

The 4v4 (4 measured players, 4 AIs), 10 minutes of play in each design, the same orders (the typical schedule, about 2,000 measured orders a game), on every home connection the condition in the first column. Each lockstep link crosses two home connections, each server path one.

![Order given to shown on screen, round trip 100 ms with jitter](images/net-comparison/latency_cdf_r100.svg)

![Order to screen by round trip, median](images/net-comparison/latency_p50_by_rtt.svg)

![Order to screen by round trip, 99th percentile](images/net-comparison/latency_p99_by_rtt.svg)

![Order to screen by loss on every home connection, 99th percentile](images/net-comparison/latency_p99_by_loss.svg)

![Time the picture stood still, by condition](images/net-comparison/stall_test_a.svg)

| Condition | Design | Order to screen, median / 90 % / 99 % / worst (ms) | Server: view arrived, median / 99 % (ms) | Stood still (ms a minute) | Pauses per 10 min | Beats a second |
|---|---|---|---|---|---|---|
| RTT 0, clean | Server | 164 / 210 / 229 / 300 | 63 / 158 | 187 | 0.0 | 9.97 |
| RTT 0, clean | Lockstep, game channel | 543 / 585 / 596 / 601 | - | 0 | 0.0 | 9.99 |
| RTT 0, clean | Lockstep, shipped transport | 543 / 589 / 596 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 50, jitter | Server | 225 / 271 / 290 / 369 | 126 / 201 | 67 | 0.0 | 9.99 |
| RTT 50, jitter | Lockstep, game channel | 548 / 589 / 598 / 604 | - | 0 | 0.0 | 9.99 |
| RTT 50, jitter | Lockstep, shipped transport | 543 / 585 / 595 / 598 | - | 0 | 0.0 | 9.99 |
| RTT 100, jitter | Server | 266 / 310 / 328 / 421 | 167 / 231 | 97 | 0.0 | 9.98 |
| RTT 100, jitter | Lockstep, game channel | 544 / 585 / 596 / 600 | - | 0 | 0.0 | 9.99 |
| RTT 100, jitter | Lockstep, shipped transport | 548 / 585 / 598 / 612 | - | 3 | 0.0 | 9.99 |
| RTT 150, jitter | Server | 323 / 368 / 407 / 568 | 224 / 311 | 333 | 10.6 | 9.95 |
| RTT 150, jitter | Lockstep, game channel | 544 / 585 / 595 / 602 | - | 0 | 0.0 | 10.00 |
| RTT 150, jitter | Lockstep, shipped transport | 544 / 584 / 595 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 100, 1 % loss | Server | 283 / 387 / 431 / 472 | 174 / 315 | 1,233 | 6.0 | 9.80 |
| RTT 100, 1 % loss | Lockstep, game channel | 548 / 590 / 595 / 600 | - | 0 | 0.0 | 10.00 |
| RTT 100, 1 % loss | Lockstep, shipped transport | 548 / 590 / 708 / 1,235 | - | 616 | 7.9 | 9.89 |
| RTT 100, 3 % loss | Server | 362 / 422 / 534 / 700 | 177 / 399 | 834 | 5.4 | 9.87 |
| RTT 100, 3 % loss | Lockstep, game channel | 549 / 589 / 595 / 601 | - | 0 | 0.0 | 10.00 |
| RTT 100, 3 % loss | Lockstep, shipped transport | 584 / 789 / 1,321 / 2,387 | - | 5,011 | 98.9 | 9.14 |
| RTT 100, 5 % loss | Server | 392 / 495 / 600 / 909 | 187 / 455 | 500 | 2.9 | 9.92 |
| RTT 100, 5 % loss | Lockstep, game channel | 545 / 585 / 595 / 601 | - | 0 | 0.0 | 9.99 |
| RTT 100, 5 % loss | Lockstep, shipped transport | 785 / 1,396 / 2,256 / 3,463 | - | 13,060 | 247.4 | 7.80 |

- **The server shows an order sooner in every row**: 164 ms at the median with no delay, rising with the round trip to 323 ms at RTT 150, against lockstep's 543-549 ms. Lockstep's figure doesn't move with the round trip: an order goes into the beat `net_Lag` (500 ms) ahead of the one on screen, plus up to one beat's wait, and 500 ms covers every round trip measured here.
- **The server's view buffer adds about 100 ms.** The view holding an order arrived 63-224 ms after it was given (median, RTT 0 to 150); the median order reached the screen 99-101 ms after the median view arrived (164 against 63 ms at RTT 0, 323 against 224 at RTT 150). That is the price of a smooth picture from views that arrive unevenly.
- **Lockstep on the game channel never stood still**, at any round trip or at up to 5 % loss on every home connection, and kept real time (9.99-10.00 beats a second). Its 500 ms absorbs what the network does: the game channel repeats each datagram in the next ones, so a lost one costs no resend wait.
- **Lockstep on the shipped transport** (what a game through FAF's Java ICE adapter carries) matches the game channel up to RTT 150 with jitter, then breaks down under loss: at 1 % its slowest orders took 1.2 s and the picture stood still 616 ms a minute; at 3 % 5.0 s a minute and the game ran at 9.14 beats a second; at 5 % 13.1 s a minute (22 % of play), 247 pauses in 10 minutes and 7.80 beats a second. A lost datagram there waits at least 100 ms for its resend, and every player waits for the slowest link.
- **The server's picture stands still a little at every condition, and the buffer trades that for latency.** With jitter it stood still 67-333 ms a minute; at RTT 150 10.6 times in 10 minutes for 150 ms or more. Under loss the buffer grows: 1,233 ms a minute at 1 %, 834 at 3 %, 500 at 5 %, while the median order took 283, 362 and 392 ms. In the server design a player's stalls should come from that player's own path only; Test B checks it with one bad connection.

Order counts: about 1,970-1,990 measured orders a run (4 players). Lockstep on the shipped transport at 5 % loss gave 2,256: the schedule runs on the clock, and that game took longer to play its 6,000 beats. Every order given in the measured window reached the screen in every run. No lockstep player reported a desync (all 56 player logs of Test A: `desync-reports=0`).

The RTT 0 server run overlapped another job on the same processors for its first two minutes; it is repeated at the end of the queue, and this table takes the repeat once it is in.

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

| Profile | Server: order to screen, median / 99 % (ms) | Server: stood still (ms a minute) | Lockstep, game channel: median / 99 % | stood still | Lockstep, shipped transport: median / 99 % | stood still | beats a second |
|---|---|---|---|---|---|---|---|
| lan | 166 / 224 | 11 | 539 / 595 | 0 | 554 / 595 | 0 | 10.00 |
| good | 176 / 239 | 29 | 555 / 599 | 0 | 553 / 600 | 0 | 9.99 |
| typical | 202 / 272 | 40 | 548 / 599 | 0 | 544 / 595 | 0 | 9.99 |
| wifi | 202 / 334 | 683 | 549 / 595 | 0 | 544 / 646 | 467 | 9.92 |
| bad | 350 / 544 | 466 | 549 / 595 | 0 | 711 / 2,118 | 10,670 | 8.19 |
| worst | 534 / 962 | 518 | 574 / 715 | 1,817 | 1,734 / 4,791 | 27,673 | 5.37 |

The last column is the shipped transport's rate; the server kept 9.90-10.00 beats a second and the game channel 9.66-10.00.

- **The server still shows orders sooner**, up to `worst`, where its median (534 ms) meets lockstep's (574 ms) and its 99th percentile (962 ms) passes it (715 ms).
- **Lockstep on the game channel stood still only at `worst`**: 1,817 ms a minute and 9.66 beats a second. There a player-to-player path has a 300 ms round trip, 50 ms of jitter on each of its two connections and about 10 % loss each way, and some beats come after the 500 ms lead is spent. Every link stayed up (no ICE restart in the run).
- **The server's picture stood still 466-683 ms a minute from `wifi` on**, a little under 1 % of play, with 6.5-12.9 pauses of 150 ms or more in 10 minutes.
- **The shipped transport breaks down from `bad` on**: 10.7 s a minute at `bad` and 27.7 s a minute (46 % of play) at `worst`, where the game ran at 5.37 beats a second, about half speed.

### One home connection: that player, and the others

![Time the picture stood still for the player on the bad connection](images/net-comparison/stall_one_bad.svg)

![Time the picture stood still for the other players](images/net-comparison/stall_one_others.svg)

| Profile on player 1 | Server: player 1, median order (ms) / stood still | Server: the others, median / stood still | Lockstep, game channel: player 1 / the others stood still | Shipped transport: player 1 / the others stood still |
|---|---|---|---|---|
| wifi | 220 / 724 | 173 / 0 | 0 / 0 | 0 / 0 |
| bad | 375 / 309 | 173 / 24 | 0 / 0 | 142 / 156 |
| worst | 512 / 588 | 175 / 0 | 0 / 0 | 5,061 / 5,022 |

`lan`, `good` and `typical` on one connection gave no stall over 5 ms a minute in any design.

- **On the server only the player on the bad connection pays**: their orders take longer and their picture stands still, while the other three see 173-175 ms and nothing standing still.
- **In lockstep everyone pays alike, because every player waits for the slowest link.** On the game channel there was nothing to pay up to `worst` on one connection. On the shipped transport one `worst` connection made all four players stand still 5 s a minute.

### Where each design starts to stall

Jitter or loss on every home connection, round trip 100 ms (25 ms each way on every connection), 3 minutes a run. Lockstep on the shipped transport was left out of the sweeps: Test A and the tables above already show where it gives way.

![Time the picture stood still as jitter grows](images/net-comparison/sweep_j_stall.svg)

![Order to screen, 99th percentile, as jitter grows](images/net-comparison/sweep_j_p99.svg)

![Time the picture stood still as loss grows](images/net-comparison/sweep_l_stall.svg)

![Order to screen, 99th percentile, as loss grows](images/net-comparison/sweep_l_p99.svg)

- **Jitter never stalled lockstep** up to 120 ms on every connection (0 ms a minute, 99th percentile 595-596 ms). The server's buffer gives way gradually: 28 ms a minute at 20 ms jitter, about 100 at 40-60, 213 at 80 and 406 at 120, with its 99th percentile rising from 318 to 610 ms.
- **Loss stalls lockstep from 8 % on.** Up to 5 % each way on every connection (about 10 % on a player-to-player path) it stood still 0 ms a minute. At 8 %, 4.7 s a minute and the slowest orders 12.9 s. The game channel still carried the beats: **the ICE links dropped.** libjuice declared a working direct link lost ("Lost connectivity"), and the link spent 5-12 s reconnecting while every player waited (12 losses at 12 %).
- **The server held up under loss** with 476-1,443 ms a minute from 2 to 16 %. Its buffer grows with loss, so the picture stands still less at 5 % than at 2 % while orders take longer (median 288 ms at 2 %, 531 ms at 16 %).

### Slow and busy lines

On player 1's connection only. `dsl`: 6 Mbit/s down, 768 kbit/s up, 300-400 ms of router buffer. `slow2m`: 2 Mbit/s down, 512 kbit/s up. `mobile`: 8 / 2 Mbit/s, 35 ms each way, 15 ms jitter, 0.5 % loss, 500 ms of buffer. `busyline`: 20 / 2 Mbit/s with 300 ms of buffer, and another device in the same home downloading and uploading as fast as the line allows.

| Line | Server: player 1, median / 99 % (ms), stood still | Lockstep, game channel: player 1, median / 99 %, stood still |
|---|---|---|
| dsl | 188 / 247, 0 | 545 / 595, 0 |
| slow2m | 186 / 436, 0 | 534 / 595, 0 |
| mobile | 271 / 390, 527 | 549 / 596, 0 |
| busyline | 689 / 856, 151 | 554 / 595, 19 |

- **Neither design needs much line.** A 512 kbit/s upload carried both (the bandwidth chart below shows what each sends).
- **A busy line hurts the server player more.** The other device fills the router's buffer, and the views wait in it: the server player's median order took 689 ms, against 166 ms for the other players. Lockstep's 500 ms lead absorbed the same queue (554 ms, standing still 19 ms a minute).

### Events on one connection

Player 1's connection, typical otherwise.

| Event | Server: player 1 | Server: the others | Lockstep, game channel (everyone) | Shipped transport (everyone) |
|---|---|---|---|---|
| 3 minutes of 100 ms more delay and 40 ms jitter | median 523 ms, stood still 638 ms a minute | 164 ms, 0 | 534-540 ms, 0 | 543-560 ms, 936-956 ms a minute |
| The home's public address changes (router restart, mobile handover) | **lost for good**: the game client has no reconnect | 176 ms, 14 ms a minute | ICE reconnected; everyone stood still about 11 s | the same, about 11 s |

- **An RTT episode stays with its player on the server** (523 ms median for that player for the 3 minutes) and **disappears into lockstep's lead** on the game channel.
- **A changed address ends a server player's game.** The game client connects to the server once and has no way back in (`ServerConnect`). The lockstep links noticed the silence, ran ICE again and came back on the new address, at the cost of an 11 s freeze for all four players. The server design needs a reconnect in the client before it can match that.

## Problems found

1. **A changed address ends a server player's game.** When a player's home gets a new public address mid-game (a router restart, a mobile handover), the server player is out for the rest of the game: the game client connects to the server once (`ServerConnect`). The client's link can start over (`CClientLink::Reconnect`), but only the test player calls it. Lockstep links ran ICE again and came back on the new address, with an 11 s freeze for every player. The server design needs the client to reconnect on its own before it holds up as well here.
2. **Native ICE links drop under heavy loss.** libjuice keeps a link only while the other side answers its consent checks (RFC 7675: one check every 4-6 s; the link is given up after 30 s without an answer). A check and its answer cross four lossy home connections, so at 8 % loss each way on every connection about 28 % of checks go unanswered (1 - 0.92⁴), and five or six in a row happened 0-3 times in each 3-minute 4-player game (three games at 8 %). The link then runs ICE again, which took 5-12 s, and every player waits for it. In a run of the same condition with libjuice's debug log, the longest wait between answers was 15-21 s on each link. Ways out: retransmit a consent check that got no answer, as libjuice already does for connectivity checks; or keep the game on the old path while a new ICE attempt runs. Below 8 % no link dropped in any run.
3. **The shipped transport gives way to loss.** Lockstep with the shipped packets and send values, what a game through FAF's Java ICE adapter carries, stood still 5.0 s a minute at 3 % loss and 13.1 s at 5 % on every connection (Test A), 10.7 s at `bad` and 27.7 s at `worst` (Test B). One `worst` connection made all four players stand still 5 s a minute. The game channel stood still 0 ms a minute in all of these.
4. **A busy line hurts a server player.** With another device filling the router's buffer, the server player's median order took 689 ms (the others 166 ms): the views wait in the router's queue. Lockstep's lead absorbed the same queue.
5. **The view buffer stands still a little everywhere.** The server's picture stood still 11-187 ms a minute on clean or near-clean connections and up to 1.4 s a minute at 1-2 % loss; its longest single stall in any run was 0.53 s. The buffer grows under loss, which trades standing still for latency (more loss, fewer stalls, slower orders).

## Not done

- **The Java ICE adapter's own process.** Its transport ran (the shipped packets and values over the native links); its NAT handling, its relay choice and its process between the game and the network did not. The comparison's lockstep is the native mode (`/nativenet`).
- **The real internet.** Every figure here is from the lab. [SERVER_NETWORK_MEASUREMENTS.md](SERVER_NETWORK_MEASUREMENTS.md) has server games over one real internet path; lockstep games over the real internet were not measured the same way.
- **Real game clients.** Neither the test player nor the lockstep player draws; a Windows client's frame time comes on top of both designs' figures alike.
- **Repeats of each run.** Each condition was played once (seed 1). One condition ran twice by design, 5 % loss with RTT 100 in Test A (10 minutes) and in the loss sweep (3 minutes): the server's median order 392 and 377 ms and its picture standing still 500 and 476 ms a minute, lockstep's median 545 and 549 ms and 0 both times. Run-to-run spread beyond that was not measured.
- **Rejoining.** Lockstep's rejoin (`net_RejoinAccept`) is off by default and was off here; the server design's player has no reconnect (problem 1).

## Method

Both designs ran in the same lab, one game at a time, with the same match, the same orders and the same networks, and each was measured at the same two points: when a player gave an order, and when the beat holding it reached that player's screen.

### The network

The lab is a small simulated internet on one server (`tools/netcompare/lab.py`). Every box below is a Linux network namespace, not a real machine: each player's game sits in a simulated home behind a simulated home router, and the server and a STUN/TURN relay sit on the simulated internet.

![The lab's simulated network, and how each design connects its players](images/net-comparison/lab_network.svg)

- **Every simulated home has its own router** that translates addresses (NAT) and drops unasked-for traffic, as a real home router does, so lockstep's links have to cross NAT as players' links do. Lockstep players find each other through ICE (libjuice, the native links), with a STUN and TURN server on the internet side; a link that can't go direct goes through the relay. With `--nat symmetric` every router gives each destination its own port, as mobile and carrier-grade NAT do, so direct links fail. Server players connect out to the server's address.
- **Distances.** A layout gives each place a one-way delay to the internet's core. In the `equal` layouts every place, the server included, is the same distance away, so both designs see the same round trip: two players are as far apart as a player and the server. `nearfar` puts the players 40 ms apart and 120 ms from the server; `spread` puts them 40 to 180 ms apart and the server in the middle.
- **Conditions are set on the home connection**, both ways: delay, jitter (netem's paretonormal: mostly small, now and then large), loss (independent, or in runs: a Gilbert-Elliott model), a bandwidth with the router's buffer (tbf), and on one line another device downloading and uploading as fast as it can (iperf3). The server's data-centre link has only its delay. So a lockstep link crosses two home connections, the server path one: that is where the two designs differ in reality too.
- **Timed events** on one player's connection: outages of 3 and 10 s, a 3-minute stretch of 100 ms more delay with 40 ms jitter (an RTT episode, as one flow had in the internet runs of [SERVER_NETWORK_MEASUREMENTS.md](SERVER_NETWORK_MEASUREMENTS.md)), and a change of the home's public address.

### The game and the players

The match files (`tools/netcompare/matches.py`) are Seton's Clutch with 2, 4 or 8 measured players and AIs in the other spots, seed 5151, sandbox victory so the game runs its whole length; the 4-player one is the 4v4 of the server's earlier runs. Each measured player is:

- **Server:** `server --match` on the server's address and one test player (`faf_server_probe`) per seat in that player's home. The test player decodes every view as a client does and checks it against the server's checksums.
- **Lockstep:** one `headless --live-match` per seat in that player's home. It builds the launch from the same match file as every player of a lobby does (`BuildLaunchInfo`), links every other player over the native links, and plays from beat 1 at the game's own pace (`--pace 100`, one beat per 100 ms as a live session takes them). The links carry the **game channel**, as native mode does by default; **lockstep on the shipped transport** runs the same links with the shipped packets and send values (`net_GameChannel=0`, `net_NativeNetRedundancy=0`, `net_FlushBeats=0`, `net_FastRetransmit=0`, `net_MaxSendRate=2048`, `net_MaxBacklog=2048`). That is what a game through FAF's Java ICE adapter carries today: the adapter forwards the game's datagrams unchanged, so the transport inside is the part that decides how the game holds up; the adapter's own process and its NAT handling were not run.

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

| | Lockstep | Server |
|---|---|---|
| An order is given | the player's process issues it at its scheduled time (`ISTIDriver::IssueCommand`), any time within a beat | the test player sends it at its scheduled time |
| It runs in beat B | the beat it was put in (the open beat, `net_Lag` ahead of the one on screen) | the beat the server's answer names |
| It is on screen | beat B is handed to the session (the sync after the sim ran it) | the game client's display starts showing beat B: the arrivals measured, played through the client's own view buffer at its defaults (`remote/client/DisplayModel`) |
| The picture stands still | a beat comes more than 125 ms after the one before it | the display model has a beat more than 125 ms after the one before it |

The test player and the lockstep player both draw nothing, so neither figure includes a frame's drawing time, which both designs pay alike. The server's figure includes the view buffer, which only the server design has. The `arrived` figure, when the first view holding the order came, is the server's figure without the buffer.

Figures leave out the first 20 s of play (loading, the first whole view of the map, the buffer's start) and the last 10 s. **Stall** is the time past 100 ms between beats shown, counting only gaps of more than 125 ms (a frame and a half at 60 fps: the display takes beats on frames, so 117 ms is rounding), per minute of play; 60 ms a minute is 0.1 % of play, the threshold [NETWORK_MEASUREMENTS.md](NETWORK_MEASUREMENTS.md) uses. A **pause** is one stall of 150 ms or more. **Beats a second** is beats shown over the time they took: 10 is real time.

### The machine

Everything ran on one home high-performance server: two Intel Xeon Gold 6144 (8 cores each at 3.5 GHz, 32 logical processors in all), 46 GB of memory, Debian 12 with Linux 6.1. Two runs went at a time, each in its own container pinned to its own 12 processors and limited to 20 GB of memory, every process inside pinned to its own (a lockstep player two in the 4-player game, five in the 2-player and one in the 8-player; the server two; two test players share one). The round trip 0 runs, with no delay, jitter or loss anywhere, show what the machine itself adds.
