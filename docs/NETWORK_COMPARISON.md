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
