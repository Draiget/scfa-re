# Network: four ways to connect, a model of each, and bench measurements

This document compares the four ways a game can connect its players, on simulated networks where every figure can be repeated, and with a mathematical model that predicts each figure from the network's numbers and the setup's settings. [NETWORK_COMPARISON.md](NETWORK_COMPARISON.md) plays whole 4-player games of each setup on a lab network, FAF's real ICE adapter included, and checks the same model against them; [SERVER_NETWORK_MEASUREMENTS.md](SERVER_NETWORK_MEASUREMENTS.md) covers the dedicated server's side. Every number here comes from a run whose command is under [Repeating the runs](#repeating-the-runs).

## The four setups

| Setup | Who plays this way | How a game travels |
|---|---|---|
| **FAF retail** | FAF players today: the shipped game, through FAF's ICE adapter | lockstep over the shipped connection (`CNetUDPConnector`) with its shipped settings: a beat waits 25 ms before it leaves (`net_SendDelay`), a lost packet is resent after at least 100 ms, at most 2,048 bytes a second per player (`net_MaxSendRate`) |
| **Our engine + FAF's ICE adapter** | our engine in a FAF game, with players on any build | the same connection and packets, with our engine's send settings: a beat leaves as soon as it is written (`net_FlushBeats`), a lost packet is resent after about a round trip (`net_FastRetransmit`), 65,536 bytes a second |
| **Native ICE** | games where every player runs our engine (`/nativenet`) | lockstep over native ICE links (libjuice) carrying the game on our own network code (`NetChannel`): each beat is repeated while unacknowledged, and losses are found from the acknowledgements |
| **Client-server** | games on the dedicated server | the server runs the game and sends each player a view 10 times a second; the player's client shows the views through a small buffer, and sends its orders to the server |

FAF's ICE adapter forwards each datagram as it is, so on the bench a game through it is the shipped connection with the setup's settings; the lab games in [NETWORK_COMPARISON.md](NETWORK_COMPARISON.md) run the adapter itself.

## Summary

This document is the **bench**: one program that runs each setup's real network code between simulated players over simulated links, with no game around it, so every figure can be repeated exactly. Whole 4-player games of each setup are in [NETWORK_COMPARISON.md](NETWORK_COMPARISON.md); where the two disagree, the games are closer to what players get.

- **How long after a click an order runs.** In the three lockstep setups (every player runs the whole game) each player's orders are sent a fixed time ahead, the *order delay*, so all players can run the same step together; the shipped game uses 500 ms on every connection. On a typical home connection (40 ms each way, give or take 10 ms, 0.5 % of packets lost) the bench stays smooth with 200 ms for FAF retail, 125 ms for our engine + FAF's ICE adapter and 75 ms for native ICE; an order then runs that long after the click, plus 50 ms on average. In client-server the order reached the screen 234 ms after the click (median).
- **The bench understates lockstep freezes in whole games.** The bench sends each step's orders and nothing else. In a real game every step also waits until each player has confirmed it has everyone's orders, a second trip across the network; with it, whole games of FAF retail at 1 % loss froze 394 to 648 ms a minute, 4 to 7 times what the model gave for the same network without that trip (95) ([NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#the-model-against-the-lab)). Read the lockstep figures below as the best case.
- **Freezes on a bad connection** (80 ms each way, give or take 30 ms, 3 % of packets lost, usually two in a row), with the shipped 500 ms order delay: FAF retail froze 1,047 ms a minute, our engine + FAF's ICE adapter 325 ms, native ICE none; client-server 167 ms a minute, with orders on screen 389 ms after the click.
- **The model** (a program that predicts lag and freezes from a network's numbers; formulas in [The model](#the-model)) agrees with the bench: in 89 % of 375 test cases its typical delay is within 25 ms or 10 % of the bench's, and its freezes are between half and double the bench's in 84 % of the FAF retail cases, 85 % for our engine + FAF's ICE adapter, 73 % for native ICE and 49 % for client-server (counting cases where either side froze 30 ms a minute or more). Against whole lab games it does well for the two setups through FAF's ICE adapter, and its frozen time comes within 2 times in 10 of 14 native ICE games and 6 of 7 client-server games of the latest lab run (8 of 13 of the older client-server games); [NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#the-model-against-the-lab) has the detail.
- **Problems found:** a client-server player with a slow upload who sends one large order resends it 3 to 13 times over, and the server's updates to that player stall for seconds; a limit on unconfirmed data on the player's side removed it in every test run ([problem 1](#problems-found)). When packets are lost several in a row, client-server's wait before resending doubles each time and stretches the recovery ([problem 2](#problems-found)). After a connection cut, client-server catches up by running the picture up to 15 % fast for about 25 s ([problem 3](#problems-found)).
- **Settings worth changing:** native ICE resending every 10 to 20 ms instead of every 30 lowers the order delay the bad connection needs from 350 to 250-275 ms, for more bytes sent ([Console variable sweeps](#console-variable-sweeps)); a client-server player on a lossy connection freezes less when the client may guess up to 4 steps ahead instead of 2 (`net_ClientExtrapolateBeats=4`: 17 against 167 ms a minute on the bad connection), with no extra delay.
- **The bench's network names are not the lab's.** Here `bad` (or `typical`, `wifi`, `worst`) describes the whole path between two players. In NETWORK_COMPARISON.md the same name describes each player's home connection, and a path between players crosses two of them, so it loses about twice as many packets: the two documents' figures under one name are not the same network.

## Terms

| Term | Meaning here |
|---|---|
| Beat | One simulation step: 10 a second. In lockstep each player sends one per beat to every other player: its orders for that beat, a checksum and the beat's end. |
| Order delay (`net_Lag`) | How long before its turn a beat is sent. An order given now runs this much later, plus half a beat on average. 500 ms in the shipped game. |
| Order delay needed | The shortest order delay, in steps of 25 ms, at which the game is frozen less than 60 ms a minute (0.1 % of play) with at most one pause in 10 minutes. |
| Delay after a click | Lockstep: the order delay needed plus 50 ms. Client-server: from the click to the order's result on screen, measured. |
| Delivery | From a beat leaving one player to the other having all of it. |
| Frozen | Time the picture stood still: lockstep, because some player's beat hadn't arrived by its turn; client-server, because the next view hadn't arrived when the display needed it. Counted in ms per minute of play. |
| Pause | One freeze of 150 ms or more: the stutter a player notices. |
| View | What the server sends a player each beat: what changed in the game that player can see. 1,000 bytes on average early in a game, 10,000 late in a large one. |
| Display buffer | How many beats the client shows behind the newest view (`net_ClientInterpTicks`, adaptive by default), so a late view needn't freeze the picture. |
| Made-up beats | Up to 2 beats the client shows ahead from the last view when the next is late (`net_ClientExtrapolateBeats`). |
| Acknowledgement (ack) | A short message saying which datagrams arrived. A sender resends what isn't acknowledged in time. |
| Resend timeout (RTO) | How long a sender waits for an acknowledgement before it counts a datagram lost: the round trip plus a margin. |
| Loss in runs of b | Losses come in runs of b datagrams on average (a Gilbert-Elliott chain, as home connections and Wi-Fi lose them). |

## Bench results

Every cell is 3 seeds of 60 s of play. Each lockstep figure is "model / bench": the model's prediction from the network's numbers, then the bench's measurement. The networks are listed under [Method](#method).

| Network | Setup | Delivery median, model / bench (ms) | 99 % | Order delay needed | Frozen at 500 ms (ms a minute) | Datagrams a second per link |
|---|---|---|---|---|---|---|
| lan | FAF retail | 27 / 26 | 28 / 28 | 50 / 50 | 0.0 / 0.0 | 20.0 / 20.1 |
| lan | Our engine + FAF's ICE adapter | 2 / 2 | 3 / 4 | 50 / 50 | 0.0 / 0.0 | 20.0 / 20.3 |
| lan | Native ICE | 2 / 2 | 3 / 3 | 50 / 50 | 0.0 / 0.0 | 20.0 / 20.2 |
| good | FAF retail | 47 / 45 | 49 / 52 | 125 / 100 | 0.0 / 0.0 | 20.0 / 20.1 |
| good | Our engine + FAF's ICE adapter | 22 / 21 | 24 / 25 | 50 / 75 | 0.0 / 0.0 | 20.0 / 20.3 |
| good | Native ICE | 22 / 21 | 24 / 24 | 50 / 50 | 0.0 / 0.0 | 30.0 / 24.8 |
| typical | FAF retail | 67 / 65 | 87 / 96 | 200 / 200 | 0.0 / 0.0 | 20.1 / 20.2 |
| typical | Our engine + FAF's ICE adapter | 42 / 41 | 51 / 54 | 150 / 125 | 0.0 / 0.0 | 20.1 / 21.4 |
| typical | Native ICE | 42 / 41 | 51 / 51 | 75 / 75 | 0.0 / 0.0 | 40.1 / 40.8 |
| wifi | FAF retail | 57 / 54 | 303 / 174 | 675 / 400 | 96.6 / 0.0 | 20.5 / 21.3 |
| wifi | Our engine + FAF's ICE adapter | 32 / 32 | 209 / 181 | 325 / 325 | 0.9 / 0.0 | 20.5 / 25.9 |
| wifi | Native ICE | 32 / 34 | 107 / 103 | 250 / 200 | 0.0 / 0.0 | 30.3 / 34.6 |
| bad | FAF retail | 107 / 106 | 336 / 432 | 750 / 1,375 | 543.7 / 1,047.1 | 10.6 / 16.5 |
| bad | Our engine + FAF's ICE adapter | 82 / 87 | 292 / 301 | 575 / 650 | 199.9 / 324.7 | 20.6 / 22.3 |
| bad | Native ICE | 82 / 91 | 135 / 200 | 300 / 300 | 0.0 / 0.0 | 50.1 / 44.3 |
| worst | FAF retail | 179 / 186 | 928 / 580 | - / 1,200 | 4,814.2 / 3,011.3 | 21.1 / 20.3 |
| worst | Our engine + FAF's ICE adapter | 154 / 165 | 549 / 563 | 1,025 / 925 | 1,732.8 / 1,971.9 | 21.1 / 22.4 |
| worst | Native ICE | 153 / 172 | 215 / 218 | 250 / 250 | 0.0 / 0.0 | 70.0 / 52.9 |

"-": no order delay up to 1,500 ms is enough in the model.

| Network | Setup | Delay after a click, median, model / bench (ms) | 99 % | Display buffer (beats) | Frozen, with made-up beats (ms a minute) | Received (KB/s) |
|---|---|---|---|---|---|---|
| lan | Client-server | 162 / 152 | 214 / 201 | 1.0 / 1.0 | 0.0 / 0.0 | 10.8 / 11.1 |
| lan | Client-server, late game | 162 / 152 | 214 / 202 | 1.0 / 1.0 | 0.0 / 0.0 | 105.4 / 104.2 |
| good | Client-server | 200 / 190 | 254 / 240 | 1.0 / 1.0 | 0.0 / 0.0 | 10.8 / 11.1 |
| good | Client-server, late game | 202 / 195 | 256 / 244 | 1.0 / 1.0 | 0.0 / 0.0 | 105.5 / 104.3 |
| typical | Client-server | 241 / 235 | 302 / 336 | 1.0 / 1.1 | 0.3 / 0.0 | 10.8 / 11.2 |
| typical | Client-server, late game | 291 / 284 | 402 / 390 | 1.4 / 1.6 | 0.7 / 0.0 | 106.0 / 104.8 |
| wifi | Client-server | 232 / 232 | 492 / 371 | 1.5 / 1.5 | 105.9 / 8.4 | 11.0 / 11.5 |
| wifi | Client-server, late game | 299 / 250 | 545 / 389 | 1.8 / 1.3 | 6.4 / 0.0 | 107.5 / 107.1 |
| bad | Client-server | 491 / 388 | 803 / 609 | 2.6 / 2.0 | 170.2 / 192.4 | 11.1 / 11.6 |
| bad | Client-server, late game | 573 / 575 | 880 / 1,020 | 3.0 / 3.1 | 16.3 / 75.0 | 108.6 / 109.5 |
| worst | Client-server | 862 / 846 | 1,294 / 1,354 | 4.0 / 4.2 | 181.5 / 0.0 | 11.3 / 11.7 |
| worst | Client-server, late game | 905 / 893 | 1,352 / 1,296 | 3.1 / 3.1 | 580.8 / 870.2 | 110.7 / 109.7 |

"Late game" sends views of 10,000 bytes instead of 1,000. Its views span more datagrams, so their arrival is steadier and the display buffer settles deeper; that is why it froze less than the early game on the wifi and bad links.

![Delay after a click each network needs](images/net-measurements/needed_delay.svg)

Each lockstep bar is the order delay needed plus 50 ms; the client-server bar is the measured median delay from a click to its result on screen.

![Delay after a click against time frozen, bad network](images/net-measurements/click_vs_frozen_bad.svg)

![Delay after a click against time frozen, worst network](images/net-measurements/click_vs_frozen_worst.svg)

![Delay after a click against time frozen, wifi](images/net-measurements/click_vs_frozen_wifi.svg)

![Delay after a click against time frozen, typical network](images/net-measurements/click_vs_frozen_typical.svg)

Each lockstep line runs over the order delay: the longer the delay, the later every order, and the less the game freezes. Client-server has no such knob for the player; its point is where its display buffer settles.

![Beats still on the way, bad network](images/net-measurements/delivery_bad.svg)

![Beats still on the way, worst network](images/net-measurements/delivery_worst.svg)

![Beats still on the way, typical network](images/net-measurements/delivery_typical.svg)

![What one player sends and receives](images/net-measurements/bytes.svg)

A lockstep player sends each beat to the other three players: 1,228 bytes a second per link for FAF retail on the typical network, 1,306 for our engine + FAF's ICE adapter and 3,429 for native ICE, whose repeats send most beats more than once (1,636 bytes a second on the LAN, where the acknowledgement beats the first repeat). A client-server player receives 11 KB/s early in a game and about 105 KB/s late in a large one, and sends 1.0 to 1.9 KB/s.

### Every game: how our engine sends through FAF's ICE adapter

Our engine + FAF's ICE adapter is FAF retail with three send settings changed. One at a time and together:

| Network | FAF retail | Beat flush | Fast resend | Rate 65,536 | All three |
|---|---|---|---|---|---|
| Median delivery, lan | 26.4 ms | 2.2 ms | 26.4 ms | 26.4 ms | 2.2 ms |
| Median delivery, typical | 65.0 ms | 40.6 ms | 65.4 ms | 64.8 ms | 41.2 ms |
| Order delay needed, bad | 1,375 ms | 700 ms | 650 ms | 725 ms | 650 ms |
| Frozen at 500 ms, worst | 3,011 ms/min | 4,488 ms/min | 2,877 ms/min | 3,577 ms/min | 1,972 ms/min |
| A 44,891-byte order (order-burst) | 20,901 ms/min | 20,926 ms/min | 20,906 ms/min | 0 | 0 |
| The same order on a 256 kbit/s uplink | 20,922 ms/min | 20,957 ms/min | 20,923 ms/min | 3,053 ms/min | 3,095 ms/min |
| 3 s with no connection (outage) | 3,476 ms/min | 3,458 ms/min | 2,680 ms/min | 3,478 ms/min | 2,664 ms/min |
| Bytes a second per link, typical | 1,228 | 1,231 | 1,293 | 1,228 | 1,306 |

- **Beat flush** (`net_FlushBeats`): the shipped connection holds what it is given for 25 ms so more can join it, and in a running game nothing flushes it early. Our engine flushes right after a beat is written: the 24 ms of waiting go, at the same bytes.
- **Fast resend** (`net_FastRetransmit`): a lost packet's first resend follows the round trip instead of waiting at least 100 ms.
- **Rate** (`net_MaxSendRate`, `net_MaxBacklog`): 2,048 bytes a second per player hold a large order for 21 s, and every later beat waits behind it. 65,536 sends it in under a second.

The worst network's frozen time (3,011 against 4,488 for beat flush alone) comes from 3 one-minute seeds; the model puts beat flush at 3,947 and FAF retail at 4,814. The order delay needed on the bad network is decided by one pause in 3 minutes: the model gives 750 ms for FAF retail and 575 to 750 ms for the others.

![A 44,891-byte order at 20 s](images/net-measurements/timeline_order-burst.svg)

![The same order on a 256 kbit/s uplink](images/net-measurements/timeline_slow-uplink.svg)

![3 s with no connection at 30 s](images/net-measurements/timeline_outage.svg)

## Console variable sweeps

Each setting below was moved alone from the setup's default, 3 seeds of 60 s on each network. Lockstep cells give the delay after a click needed (the order delay needed plus 50 ms); client-server cells give the median delay after a click and the time frozen. Every cell is "bench / model". A "-" means no order delay up to 1,500 ms was enough.

**FAF retail, `net_SendDelay`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 25 (default) | 250 / 250 | 450 / 725 | 1,425 / 800 | 1,250 / - |
| 0 | 225 / 225 | 400 / 725 | 775 / 775 | - / - |
| 5 | 225 / 225 | 400 / 725 | 1,450 / 775 | - / - |
| 10 | 225 / 225 | 425 / 725 | 775 / 775 | 1,275 / - |
| 50 | 250 / 275 | 425 / 775 | 1,525 / 825 | - / - |

**FAF retail, `net_MinResendDelay`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 100 (default) | 250 / 250 | 450 / 725 | 1,425 / 800 | 1,250 / - |
| 50 | 250 / 250 | 450 / 725 | - / 800 | 1,225 / - |
| 200 | 325 / 325 | 500 / 825 | 775 / 800 | 1,300 / - |

**FAF retail, `net_ResendDelayBias`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 25 (default) | 250 / 250 | 450 / 725 | 1,425 / 800 | 1,250 / - |
| 0 | 225 / 225 | 375 / 650 | 1,300 / 750 | 1,225 / - |
| 50 | 275 / 275 | 500 / 925 | 850 / 925 | 1,325 / - |

**FAF retail, `net_AckDelay`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 25 (default) | 250 / 250 | 450 / 725 | 1,425 / 800 | 1,250 / - |
| 5 | 225 / 225 | 375 / 675 | 700 / 825 | 1,250 / - |
| 50 | 250 / 275 | 500 / 925 | 1,550 / 800 | 1,325 / - |

**Our engine + FAF's ICE adapter, `net_FastResendPings`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 1.15 (default) | 175 / 200 | 375 / 375 | 700 / 625 | 975 / 1,075 |
| 1 | 175 / 175 | 450 / 400 | 700 / 625 | 875 / 850 |
| 1.5 | 225 / 225 | 350 / 400 | 700 / 600 | 1,050 / 1,175 |
| 2 | 275 / 275 | 350 / 400 | 725 / 625 | 1,425 / 1,300 |

**Our engine + FAF's ICE adapter, `net_FastAckDelay`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 5 (default) | 175 / 200 | 375 / 375 | 700 / 625 | 975 / 1,075 |
| 1 | 200 / 200 | 350 / 400 | 675 / 625 | 925 / 1,050 |
| 15 | 200 / 200 | 625 / 400 | 700 / 625 | 925 / 1,075 |

**Our engine + FAF's ICE adapter, `net_MinResendDelay`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 100 (default) | 175 / 200 | 375 / 375 | 700 / 625 | 975 / 1,075 |
| 50 | 200 / 200 | 350 / 375 | 700 / 625 | 975 / 1,075 |
| 200 | 200 / 200 | 425 / 400 | 725 / 625 | 925 / 1,075 |

**Native ICE, `net_GameChannelRepeats`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 5 (default) | 125 / 125 | 250 / 325 | 350 / 350 | 300 / 300 |
| 0 | 225 / 225 | 350 / 500 | 775 / 675 | 1,200 / 1,350 |
| 1 | 125 / 125 | 325 / 450 | 475 / 525 | 625 / 625 |
| 2 | 125 / 125 | 300 / 350 | 400 / 425 | 450 / 500 |
| 3 | 125 / 125 | 275 / 325 | 350 / 350 | 300 / 300 |
| 8 | 125 / 125 | 300 / 325 | 350 / 350 | 350 / 300 |

**Native ICE, `net_GameChannelRepeatMs`** (delay after a click needed, ms)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 30 (default) | 125 / 125 | 250 / 325 | 350 / 350 | 300 / 300 |
| 10 | 125 / 125 | 225 / 250 | 275 / 275 | 275 / 275 |
| 20 | 125 / 125 | 250 / 300 | 250 / 300 | 275 / 275 |
| 60 | 150 / 150 | 275 / 375 | 350 / 400 | 375 / 400 |
| 100 | 200 / 200 | 300 / 375 | 450 / 400 | 525 / 525 |

**Client-server, `net_ClientInterpTicks`** (delay after a click, median ms; frozen ms a minute)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 1 (default, adaptive) | 235 / 241; 0 / 0 | 232 / 232; 8 / 106 | 388 / 491; 192 / 170 | 846 / 862; 0 / 182 |
| 2 | 334 / 342; 0 / 0 | 317 / 326; 0 / 34 | 442 / 493; 100 / 108 | 833 / 862; 42 / 182 |
| 3 | 432 / 442; 0 / 0 | 423 / 426; 0 / 11 | 530 / 537; 33 / 24 | 822 / 862; 0 / 182 |
| 5 | 633 / 642; 0 / 0 | 618 / 626; 0 / 2 | 727 / 736; 0 / 1 | 912 / 922; 17 / 104 |

**Client-server, `net_ClientInterpAdaptive`** (delay after a click, median ms; frozen ms a minute)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 1 (default) | 235 / 241; 0 / 0 | 232 / 232; 8 / 106 | 388 / 491; 192 / 170 | 846 / 862; 0 / 182 |
| 0 | 233 / 241; 0 / 0 | 219 / 227; 0 / 112 | 324 / 339; 595 / 745 | 552 / 571; 1,569 / 2,307 |

**Client-server, `net_ClientExtrapolateBeats`** (delay after a click, median ms; frozen ms a minute)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 2 (default) | 235 / 241; 0 / 0 | 232 / 232; 8 / 106 | 388 / 491; 192 / 170 | 846 / 862; 0 / 182 |
| 0 | 237 / 247; 42 / 131 | 245 / 246; 352 / 440 | 430 / 507; 744 / 508 | 814 / 873; 67 / 496 |
| 1 | 235 / 242; 8 / 15 | 229 / 234; 209 / 336 | 373 / 493; 751 / 408 | 824 / 867; 17 / 327 |
| 4 | 234 / 241; 0 / 0 | 242 / 231; 0 / 16 | 364 / 489; 17 / 22 | 800 / 857; 0 / 42 |

**Client-server, `net_ClientInterp`** (delay after a click, median ms; frozen ms a minute)

| Value | typical | wifi | bad | worst |
|---|---|---|---|---|
| 1 (default) | 235 / 241; 0 / 0 | 232 / 232; 8 / 106 | 388 / 491; 192 / 170 | 846 / 862; 0 / 182 |
| 0 | 151 / 166; 327 / 444 | 152 / 171; 687 / 959 | 337 / 358; 2,253 / 2,357 | 648 / 684; 4,414 / 4,857 |

**Client-server, the channels' settings** (`cc`: the server's congestion window, `--congestion-control`; `ackdelay`, `minrto`: both channels' acknowledgement delay and least resend timeout in ms; `view`: a view's bytes; `clientcc`: a congestion window on the player's own channel too, which the game client has on since 8 December, `net_ServerLinkCongestion`; `tcopy`: the server's timeout copies, `--timeout-copy-ms`, 20 ms by default, 0 off; delay after a click, median ms; frozen ms a minute)

| Setting | typical | wifi | bad | worst |
|---|---|---|---|---|
| defaults (cc 0, ackdelay 10, minrto 50, view 1,000, clientcc 0, tcopy 20) | 235 / 241; 0 / 0 | 232 / 232; 8 / 106 | 388 / 491; 192 / 170 | 846 / 862; 0 / 182 |
| cc 1 | 230 / 241; 0 / 0 | 243 / 232; 59 / 106 | 404 / 491; 326 / 170 | 817 / 862; 92 / 182 |
| ackdelay 2 | 233 / 241; 0 / 0 | 221 / 231; 0 / 111 | 398 / 486; 301 / 169 | 827 / 840; 25 / 193 |
| ackdelay 25 | 234 / 242; 0 / 0 | 234 / 232; 0 / 124 | 416 / 502; 192 / 162 | 816 / 903; 142 / 136 |
| minrto 20 | 232 / 241; 0 / 0 | 236 / 232; 17 / 106 | 375 / 491; 234 / 170 | 846 / 862; 192 / 182 |
| minrto 100 | 233 / 241; 0 / 0 | 233 / 232; 0 / 106 | 359 / 491; 368 / 170 | 832 / 862; 8 / 182 |
| view 300 | 234 / 240; 0 / 0 | 217 / 228; 100 / 132 | 348 / 468; 209 / 219 | 832 / 846; 134 / 182 |
| view 3,000 | 239 / 246; 0 / 1 | 229 / 247; 8 / 44 | 517 / 542; 67 / 37 | 962 / 912; 182 / 208 |
| view 30,000 | 351 / 356; 0 / 0 | 354 / 352; 0 / 1 | 617 / 594; 33 / 32 | 1,227 / 1,108; 207 / 212 |
| clientcc 1 | 236 / 241; 0 / 0 | 224 / 232; 17 / 106 | 366 / 491; 243 / 170 | 812 / 862; 17 / 182 |
| tcopy 0 | 232 / 242; 0 / 0 | 227 / 234; 126 / 154 | 370 / 489; 343 / 214 | 802 / 867; 83 / 224 |

What the sweeps show:

- **FAF retail's settings move little.** No single shipped setting brings the bad or worst network under the shipped 500 ms; sending at once (`net_SendDelay=0`) gains 25 ms on the typical network. The bad network's bench column jumps between 700 and 1,550 ms from one setting to the next, because one pause in 3 minutes decides it; the model, which plays 100 minutes, stays at 750 to 925 ms.
- **Native ICE's repeats are what make it fast.** Without them (`net_GameChannelRepeats=0`) the bad network needs 775 ms; with 3 or more, 350 ms. Repeating every 10 or 20 ms instead of 30 lowers that to 250-275 ms on the bad network and 275 ms on the worst; repeating every 60 or 100 ms raises it. Shorter gaps cost bytes: on the bad network 5,804 bytes a second per link at 10 ms and 4,953 at 20 ms, against 3,940 at 30 ms, since more repeats leave before the acknowledgement comes back.
- **Client-server's display buffer trades delay for freezes, and the adaptive buffer finds the trade on its own.** A fixed buffer of 3 beats freezes nothing on wifi but adds about 200 ms to every click there; switching the adaptive buffer off (`net_ClientInterpAdaptive=0`) freezes 595 ms a minute on the bad network; switching the buffer off entirely (`net_ClientInterp=0`) shows orders 51 to 198 ms sooner and freezes 0.3 to 4.4 s a minute. More made-up beats (`net_ClientExtrapolateBeats=4`) cut the freezes on the bad network (17 ms a minute against 192) at no cost in delay; on wifi and the worst network the default froze 8 and 0 there; fewer raise them on every network.
- **The server's own settings matter less than the client's.** Its congestion window, acknowledgement delay and least resend timeout move the bad network's frozen time between 192 and 368 ms a minute in 3-minute cells, where a few freezes decide the figure; turning the timeout copies off raises it on wifi, bad and the worst network (126, 343 and 83 against 8, 192 and 0), the player's own window lowers the worst network's delay after a click by 34 ms; only the view's size moves the delay, by the time a large view takes to arrive and the deeper buffer it settles on.

<details><summary>The sweeps as charts (bench solid, model dashed, one line per network)</summary>

![FAF retail: net_SendDelay](images/net-measurements/sweep_retail_net_SendDelay.svg)
![FAF retail: net_MinResendDelay](images/net-measurements/sweep_retail_net_MinResendDelay.svg)
![FAF retail: net_ResendDelayBias](images/net-measurements/sweep_retail_net_ResendDelayBias.svg)
![FAF retail: net_AckDelay](images/net-measurements/sweep_retail_net_AckDelay.svg)
![Our engine + FAF's ICE adapter: net_FastResendPings](images/net-measurements/sweep_tuned_net_FastResendPings.svg)
![Our engine + FAF's ICE adapter: net_FastAckDelay](images/net-measurements/sweep_tuned_net_FastAckDelay.svg)
![Our engine + FAF's ICE adapter: net_MinResendDelay](images/net-measurements/sweep_tuned_net_MinResendDelay.svg)
![Native ICE: net_GameChannelRepeats](images/net-measurements/sweep_channel_net_GameChannelRepeats.svg)
![Native ICE: net_GameChannelRepeatMs](images/net-measurements/sweep_channel_net_GameChannelRepeatMs.svg)
![Client-server: net_ClientInterpTicks](images/net-measurements/sweep_server_net_ClientInterpTicks.svg)
![Client-server: net_ClientInterpAdaptive](images/net-measurements/sweep_server_net_ClientInterpAdaptive.svg)
![Client-server: net_ClientExtrapolateBeats](images/net-measurements/sweep_server_net_ClientExtrapolateBeats.svg)
![Client-server: net_ClientInterp](images/net-measurements/sweep_server_net_ClientInterp.svg)
![Client-server: congestion window](images/net-measurements/sweep_server_cc.svg)
![Client-server: acknowledgement delay](images/net-measurements/sweep_server_ackdelay.svg)
![Client-server: least resend timeout](images/net-measurements/sweep_server_minrto.svg)
![Client-server: view size](images/net-measurements/sweep_server_view.svg)

</details>

## The model

The model predicts, from a network's numbers and a setup's settings, how long beats and views take, how long the game freezes, and what order delay each setup needs. It is the Rust program in `tools/netmodel`: `netmodel predict` for one case, `netmodel check` against bench runs, and `tools/netcompare/model_check.py` against the lab's games. Each rule below is the engine's own, read from its code; nothing is fitted to a result except the constants in [Constants measured once](#constants-measured-once).

### A link

A datagram from one player to another takes the network's one-way delay $\delta$ and is lost or not.

- **Delay.** On the bench, $\delta \sim U(L-J,\ L+J)$: latency $L$, jitter $\pm J$, in sending order. In the lab, each home connection a datagram crosses adds $\max(0,\ L_h + \sigma_h t)$ with $t$ drawn from the network emulator's own `paretonormal` table, and datagrams may pass each other.
- **Loss.** Losses come in runs (a Gilbert-Elliott chain, as both the bench and the lab draw them): $p$ is the share of datagrams lost, $b$ the mean length of a run of losses. With $a = 1/b$ and $c = \dfrac{p\,a}{1-p}$,

$$\lambda = 1 - a - c, \qquad \pi(n) = p + (1-p)\,\lambda^{\,n}$$

  where $\pi(n)$ is the chance that a datagram $n$ datagrams after a lost one is lost too ($\pi = p$ when losses are independent, $b = 1$).

### Copies of a message

Every setup sends a message once and again until it is acknowledged; only the timing differs. If copy $k$ leaves $t_k$ after the first ($t_0 = 0$), and copies $k-1$ and $k$ are $n_k$ datagrams apart on the same line, the message is in after

$$D = h + t_K + \delta, \qquad P(K = k) = p \prod_{i=1}^{k-1} \pi(n_i)\,\bigl(1 - \pi(n_k)\bigr), \quad P(K = 0) = 1 - p$$

where $h$ is how long it waits before it leaves. Messages are delivered in order, so one that has arrived waits for those before it, sent 100 ms apart:

$$F_A(x) = \prod_{j \ge 0} F_D(x + 100\,j)$$

**The copies each setup sends** (the names are the engine's console variables):

| Setup | Wait before leaving, $h$ | When the copies leave |
|---|---|---|
| FAF retail | `net_SendDelay` (25 ms) | resend $i$ after $R_i = \mathrm{clamp}\bigl(2^{\min(i,3)}(P + 25),\ 100,\ 1000\bigr)$ ms, $P$ the ping: the round trip plus the other side's wait before it acknowledges (`net_AckDelay`, 25 ms) |
| Our engine + FAF's ICE adapter | 0 (the beat leaves as soon as it is written) | the first resend after $\max(1.15\,P,\ 10)$ ms (`net_FastRetransmit`, `net_FastResendPings`), the rest as above; and once the other side reports 3 later packets in, again on the next acknowledgement a round trip or more after the last send: no later than $\max(t + \mathrm{RTT},\ 300 + \mathrm{RTT} + \alpha) + 25$ ms, $\alpha$ the acknowledgement delay |
| Native ICE | 0 | repeats after $g, 3g, 7g, 15g, 31g$ while unacknowledged ($g$ = `net_GameChannelRepeatMs`, 30 ms; `net_GameChannelRepeats`, 5); then the channel's loss rules below |
| Client-server | 0 | the channel's loss rules below |

**The channel's loss rules** (native ICE and client-server, `NetChannel`). A datagram counts as lost, and its data goes again at once, when one sent $k$ later is acknowledged ($k$ starts at 3), or when one after it is acknowledged and it is $e/8$ of a round trip old ($e$ starts at 9), or when it is older than the resend timeout $\mathrm{RTO} = \mathrm{SRTT} + \max(4\,\mathrm{RTTVAR},\ 1) + 25$ ms (at least 50 ms; SRTT and RTTVAR are the smoothed round trip and its spread). The timeout doubles each time it fires, up to 64 times, and starts over at the next acknowledgement of anything new; the round trip is measured from the newest datagram acknowledged (RFC 6298: the smoothed value moves an eighth of the way to each sample, its variation a quarter), which on a link that reorders is mostly a quick one; each datagram in flight is held against the timeout of the moment, so a resend sent while it was doubled counts as lost at the plain timeout once an acknowledgement has come back. A datagram counted lost whose acknowledgement comes after all (it was only late) raises $k$ to its distance + 1 (up to 64) or $e$ by one (up to 16); in builds from 7 December 2026, 16 losses in a row with none of them late put both back to 3 and 9 (`ChannelConfig::reorderPersist`), and before that neither came down. The bench's 10-minute runs end with $k = 3$, $e = 9$ on a link that keeps order and $k = 5$ to $7$, $e = 16$ on one that reorders, as these rules predict.

### Lockstep: FAF retail, our engine + FAF's ICE adapter, native ICE

Each beat runs once every player's beat for it is in. A beat leaves `net_Lag` $= \ell$ ms before its turn; when it arrives later, the game freezes for the difference, and the beats after it leave later by as much. Per beat $k$, with $D_k$ the slowest delivery of beat $k$ over the $n(n-1)$ links and $m = \lceil \ell / 100 \rceil$:

$$I_k = \minigl\{\,t :\ t \ge E_{j(t)} + 100\,(k - j(t)) - \ell,\ \ k - j(t) \le 20\,igr\}, \qquad A_k = \max(I_k + D_k,\ A_{k-1}), \qquad E_k = \max(E_{k-1} + 100,\ A_k)$$

$I_k$ is when the beat leaves, $A_k$ when it is in, $E_k$ when it runs, $j(t)$ the last beat run by time $t$; the game is frozen for $E_k - (E_{k-1} + 100)$. On time, beat $k$ leaves when beat $k - m$ runs, $I_k = E_{k-m} + 100\,m - \ell$. While a beat is late the game's issue thread (`CSimDriver::ThreadRun`) goes on issuing as the due times pass, up to two seconds' worth of beats (20) past the last one run. An order given at $t$ goes into the next beat to leave, the $k$ with $I_{k-1} < t \le I_k$, and is on screen when that beat runs, $E_k - t$: 500 to 600 ms on time at $\ell = 500$, and in a game that keeps freezing up to 20 beats out, each as long as the game's beats then are. When beats are independent this gives, to first order,

$$\text{frozen per minute} \approx 600\ \mathbb{E}\bigl[(D_{\max} - \ell)^+\bigr], \qquad \text{pauses per 10 minutes} \approx 6000\ P(D_{\max} > \ell + 150)$$

On a link whose losses come in runs they are not independent: one run delays two or three beats together, and the sum counts each as its own freeze (1.6 times too many beats 80 to 900 ms late at 3 % loss in runs of 3, against the bench). So the figures here come from the model played **beat by beat**: every link's datagrams (beats, their copies, acknowledgements) are drawn in time order through its loss chain, a player's links to all others through one chain (its home connection), each beat's arrival is the first copy to get through, held until the beats before it are in, and the recursion above runs over 100 minutes of such beats. Native ICE's datagrams are drawn through the channel's loss rules, the acknowledgements on the way back through the return link's own chain. In a whole game a native ICE link also carries the other players' acknowledgements of their beats (below), each a reliable message in the same ordered stream, sent when that player's beat reaches the sender (`CClientBase`, which sends one to every other client as each beat is queued): the model sends $n - 1$ of them a beat on each link, a one-way delay after the beat they acknowledge left, later by the channel's repeat schedule for each copy lost on the way. Written messages wait for others up to `net_SendDelay` (25 ms) from the first of them and then leave in one datagram, and a beat leaves at once (`net_FlushBeats`) with whatever waits; so acknowledgements written less than 25 ms before a beat go in the beat's own datagram, and the others leave together on the timer, ahead of the next beat. A beat is handed on only after every message sent before it, so a lost datagram of acknowledgements holds the beat behind it until a copy gets through.

**In a whole game, each beat also waits for the acknowledgements.** A player $C$ runs beat $k$ only when it has every other player's beat $k$ *and* has heard from each of them that they have all the others' (`CClientManagerImpl::EveryoneResponsiveSince`, `CClientBase::IsReadyForBeat`, which reads the acknowledgements $C$ itself received; the acknowledgement is a message of its own, sent when a beat arrives, in the same stream). With $w_{AB}(k)$ the delivery of $A$'s beat $k$ to $B$ and $\mathit{ack}_{BC}(k)$ the delivery of $B$'s acknowledgement of it to $C$:

$$D_k^{(C)} = \max\Bigl(\  \max_{A \ne C} w_{AC}(k),\  \  \max_{B \ne C} \bigl[\  \max_{A \ne B} w_{AB}(k) + \mathit{ack}_{BC}(k)\  \bigr]\Bigr)$$

Each player is paced on its own $D^{(C)}$ and the frozen time is the players' mean, as the lab counts it. Each leg has its own send delay and resends, so FAF retail's 25 ms wait and 100 ms least resend come twice. The bench exchanges beats without this round, as its own beat message has none; the lab's games have it, and the model applies it there ([NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#the-model-against-the-lab)).

**Native ICE links that libjuice ends.** libjuice asks the other end for consent every 4 to 6 s and ends the link after 30 s without an answer, so after 6 checks in a row fail; a check fails when the request or the answer is lost, $f = 1 - (1-p)^2$. A dropped link freezes everyone until it is back (5 to 12 s in the lab, 8.5 s on average):

$$\text{frozen per minute} = n(n-1)\cdot 12\,(1-f)\,f^6 \cdot 8{,}500 \text{ ms}$$

The bench's links have no consent checks; the lab's do, and there this term is too high under moderate loss and too low under heavy independent loss ([NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#the-model-against-the-lab)).

The **order delay needed** is the smallest $\ell$, in steps of 25 ms, that keeps the game frozen under 60 ms a minute with at most one pause in 10 minutes.

### Client-server

The server runs a tick every 100 ms and sends each player that tick's view; the client shows the views behind its display buffer and makes up to 2 beats when a view is late.

- **A view** of $n$ datagrams (its size over 1,168 bytes) gets through whole with probability $(1-p)(1-c)^{n-1}$. When one of its datagrams is lost, the loss run from it is $R$ datagrams long; the server learns of it when the first datagram after the run is acknowledged, $R\,g$ later ($g$ the gap between the server's datagrams to that player), and resends:

$$X_R = \max\bigl(\tfrac98\,\mathrm{RTT},\ R\,g + \mathrm{RTT} + \alpha\bigr), \qquad D_v = \varepsilon + \delta \ \text{ or } \ \varepsilon + X_R + \delta$$

- **The display buffer** follows the last 200 views: $d = \bigl\lceil (Q_{95} - Q_{50})/100 + 0.3 \bigr\rceil$ beats, from 1 to 10 (`net_ClientInterpTicks`, `net_ClientInterpMaxTicks`), $Q$ the views' lateness against the quickest one. It rises past $k - 1$ beats when 10 or more of the 200 views are later than $Q_{50} + 100\,(k - 1.3)$:

$$P(d \ge k) = P\Bigl(\mathrm{Bin}\bigl(200,\ P(A_v - q > Q_{50} + 100\,(k - 1.3))\bigr) \ge 10\Bigr)$$

- **An order on screen** after it was given:

$$O = D_{\text{up}} + W + T_s + q + Q_{50} + 100\,d + F$$

  $D_{\text{up}}$ the order's way to the server (sent at once, resent like a view's datagram), $W \sim U(0, 100)$ the wait for the next tick, $T_s$ the server's time from a tick to its view, $q$ the quickest view, $Q_{50} + 100\,d$ the display's distance behind the views, $F \sim U(0, 16.7)$ the frame.

  When the model plays its views through the client's display code (below), it takes $q + Q_{50} + 100\,d$ from there instead: each beat's delay from its server time to its first moment on screen, over the hour's beats. The formula for $d$ misjudges the buffer when losses come in runs (4.4 beats at 12 % loss in runs of 4, where the display code holds 3.3 and the lab 3.3) and at steady loss (2.1 at 12 %, the display code and the lab 2.5); with the display's own delays the order's median comes within 25 % of the lab in 58 of 59 client-server games, 55 with the formula.

- **Frozen.** The model draws the views beat by beat (every datagram down through the player's download loss chain, the client's acknowledgements up through the upload's, the channel's loss rules above, the timeout's doubling included) and plays them through the client's own display code (`scfa_netbench carrier=display`), so the buffer, the made-up beats and the clock's speed changes are the engine's, not a model of them. Frozen time is counted as the lab counts it: from the moments real beats were shown, after the first 20 s, less the made-up beats' cover (100 ms each).
- **Bytes.** Down: 10 views a second of $V$ bytes and $n$ datagrams of 60 bytes of headers each, $10\,(V + 60\,n)(1 + p)$; up: an acknowledgement per view and the orders.

### Events

- **A large order** of $B$ bytes on the shipped connection waits for the send rate: about $B / 2{,}048$ s at 2,048 bytes a second, during which every later beat waits behind it (20,486 ms predicted, 20,901 measured, for 44,891 bytes); with our engine's rate it leaves within a beat. On a slow uplink it takes at least $8B / \text{bandwidth}$.
- **An outage** of $T$ ms freezes lockstep for about $T$ plus the first resend after it; client-server freezes for the outage, then catches up.

| Event | Setup | Model | Bench |
|---|---|---|---|
| 44,891-byte order | FAF retail | 20,486 ms/min | 20,901 ms/min |
| 3 s outage | FAF retail | 3,476 ms/min | 3,476 ms/min |
| 3 s outage | Native ICE | 2,631 ms/min | 2,583 ms/min |
| 3 s outage | Client-server | 2,790 ms/min | 2,780 ms/min (as displayed) |
| order on a 256 kbit/s uplink | FAF retail | 20,486 ms/min | 20,922 ms/min |
| order on a 256 kbit/s uplink | Native ICE | 1,055 ms/min | 1,518 ms/min |
| order on a 256 kbit/s uplink | Our engine + FAF's ICE adapter | 1,066 ms/min | 3,095 ms/min |

### Constants measured once

| Constant | Value | Where it comes from |
|---|---|---|
| $\varepsilon$, every lockstep setup | 1.4 ms | the time a beat spends in the connection's threads, from the bench's `lan` network |
| $\varepsilon$, client-server | 1.0 ms | the same, the server's link |
| $T_s$, the server's tick to its view | 5.3 ms | the lab's clean 4-player game, the only lab figure the model takes |

### What the model leaves out

- **The player's resends of a large order on a slow uplink** ([problem 1](#problems-found)): the model counts the order's own wait, not the resends that follow it.
- **The simulation's own time**: a game whose simulation takes longer than a beat freezes whatever the network does.

## Model against the bench

The client-server cells here and in the tables above were measured with the server's timeout copies on, as the server now runs (problem 2 below). Their frozen time rests on few events: a one-minute run on the `bad`, `wifi` or `worst` network stalled 0 to 6 times, so a cell's figure moves with one stall more or less (`wifi` early in a game fell from 117 to 8 ms a minute between two sets of 3 runs, the model saying 106). The order on screen and its 99th percentile are the cells' firm figures; over the ten-minute runs (below) the model's frozen time comes within 2 times of the bench in all six client-server cells.

| Quantity | Cells | Median error (ms) | Median error (%) | Within 25 ms or 10 % |
|---|---|---|---|---|
| medians (beat delivery; an order to the screen for client-server) | 395 | 4.8 | 3.6 % | 94 % |
| 99th percentiles (the same) | 395 | 16.0 | 6.6 % | 68 % |
| order delay needed | 207 | 25.0 | 5.3 % | 64 % |
| traffic (datagrams a second per link; KB/s received for client-server) | 395 | 0.8 | 3.8 % | 100 % |

Time frozen, in the cells where either side froze 30 ms a minute or more (lockstep at order delays of 200 and 300 ms; one-off events left out):

| Setup | Cells | Median model / bench | Within 2 times |
|---|---|---|---|
| FAF retail | 116 | 1.16 | 97 (84 %) |
| Our engine + FAF's ICE adapter | 92 | 1.06 | 78 (85 %) |
| Native ICE | 74 | 1.21 | 54 (73 %) |
| Client-server | 68 | 1.28 | 40 (59 %) |
| Client-server, late game | 16 | 0.93 | 9 (56 %) |

![Model against bench: time frozen](images/net-measurements/model_frozen.svg)

![Model against bench: medians](images/net-measurements/model_p50.svg)

![Model against bench: 99th percentiles](images/net-measurements/model_p99.svg)

![Model against bench: order delay needed](images/net-measurements/model_lag_needed.svg)

![Model against bench: traffic](images/net-measurements/model_traffic.svg)

Where the model and the bench part, and why:

- **Order delay needed** (64 % within 25 ms or 10 %): the bench's figure allows one pause in 10 minutes but each cell plays 3 minutes, so a single pause moves it by hundreds of ms (FAF retail on the bad network: 1,375 ms against the model's 750). The ten-minute runs below are the closer check.
- **Client-server freezes** (median 1.28): most of the spread is from 3-minute cells with a few freezes each; over the ten-minute runs the model comes within 2 times in all six client-server cells (on the worst network 182 against 200 ms a minute, where the 3-minute cell says 0). A fixed display buffer of 2 to 5 beats (`net_ClientInterpTicks`) looked wrong the same way (on the worst network the model 104 to 182 ms a minute, the bench 0 to 42), but the setting is the least depth under the adaptive buffer (`InterpBuffer`'s `floorBeats`), and on the worst network the adaptive buffer already holds 4 beats: at 2 and 3 the model's display holds the same 4.0 beats as at the default and gives the same figures, and the bench's orders move by 13 to 24 ms. The bench's 0 to 42 there is the defaults' 3-minute shortfall again (0 in 3 minutes, 200 over 30, the model 182).
- **Client-server's delay after a click on the worst network** (862 against the bench's 846 ms; 919 against 798 before the server's timeout copies, in the bench and in the model, and before the model's client acknowledged at once as the channel does): the model now takes the display's delay from the client's display code over its own views (in [The model](#the-model)), which brought the wifi cell from 264 to 235 against 226 and, in the lab's three worst-network games, the order on screen to 537, 762 and 537 against 534, 755 and 541 ms (496, 667 and 491 before). On the bench's worst network it is now 2 % high (15 % before), where the formula was 2 % low.
- **FAF retail on wifi** (2 % loss in runs of 3): in 3-minute cells the model needs 675 ms and the bench 400; over 30 minutes the bench needs 775 (below), so the 3-minute figure was short of pauses. Its frozen time there is still 0.47 of the bench's.
- **A large order on a slow uplink**: the model is 1.4 to 2.9 times low for native ICE and our engine + FAF's ICE adapter, and has nothing for the client-server late game, which [problem 1](#problems-found) explains.

### Ten-minute runs

The 3-minute cells above can't tell one pause in 10 minutes from none, which is what the order delay needed allows. The `long` set plays 3 seeds of 10 minutes on the wifi, bad and worst networks, 30 minutes of play per cell (model / bench):

| Network | Setup | Order delay needed (ms) | Frozen at 500 ms (ms a minute) | Delivery or order on screen, 99 % (ms) |
|---|---|---|---|---|
| wifi | FAF retail | 675 / 775 | 96.6 / 203.4 | 303 / 238 |
| wifi | Our engine + FAF's ICE adapter | 325 / 400 | 0.9 / 9.3 | 209 / 196 |
| wifi | Native ICE | 250 / 250 | 0.0 / 0.0 | 107 / 117 |
| wifi | Client-server | | 106 / 140 (with made-up beats) | 492 / 471 |
| wifi | Client-server, late game | | 6.4 / 6.3 | 545 / 451 |
| bad | FAF retail | 750 / 950 | 543.7 / 724.6 | 336 / 388 |
| bad | Our engine + FAF's ICE adapter | 575 / 650 | 199.9 / 309.0 | 292 / 308 |
| bad | Native ICE | 300 / 300 | 0.0 / 1.4 | 135 / 182 |
| bad | Client-server | | 170 / 262 | 803 / 784 |
| bad | Client-server, late game | | 16.3 / 24.7 | 880 / 810 |
| worst | FAF retail | - / - | 4,814 / 4,657 | 928 / 938 |
| worst | Our engine + FAF's ICE adapter | 1,025 / 900 | 1,733 / 1,912 | 549 / 562 |
| worst | Native ICE | 250 / 250 | 0.0 / 0.0 | 215 / 218 |
| worst | Client-server | | 182 / 200 | 1,294 / 1,335 |
| worst | Client-server, late game | | 581 / 535 | 1,352 / 1,457 |

- **The order delay needed settles.** FAF retail on the bad network needed 1,375 ms in the 3-minute cells and 950 in 30 minutes, against the model's 750; on wifi 400 in 3 minutes and 775 in 30, against 675. Native ICE's cells match the model on all three networks. Every lockstep cell is within 200 ms of the model; where the two differ, the bench needs more in all but one (our engine + FAF's ICE adapter on the worst network, 900 against 1,025).
- **Freezes agree within 2 times in every cell but one** where either side passes 30 ms a minute, client-server included. The exception is FAF retail on wifi, where the model gives 0.47 of the bench (96.6 against 203.4 ms a minute); the model is also low, within 2 times, for the shipped resend timing on the bad network (0.75) and for client-server on the bad network (0.65).

## Problems found

1. **A large order on a slow uplink makes a client-server player's channel resend it many times over.** On a 256 kbit/s uplink (32 KB/s), a 44,891-byte order takes about 1.4 s to leave. The player's channel counts its datagrams lost when their acknowledgements don't come back within its resend timeout (about 130 ms), though they are only waiting in the uplink's queue, and sends them again, behind the rest. Each resend lengthens the queue, and the player's acknowledgements of the server's views wait behind all of it, so the server stops getting acknowledgements and its views stall. In a late game (views of 10,000 bytes), 7 of 8 one-minute bench runs went this way: the player counted 128 to 609 of its own datagrams lost on a link that lost 0.5 %, resent 131 to 574 KB (3 to 13 times the order), and views arrived up to 3.3 to 13.8 s late, with orders on screen up to 9.4 s after the click (median of the minute); with no loss at all, 3 of 4 runs. The one run in eight that stayed smooth resent nothing. The server's congestion window does not help (6 of 8 runs the same with `cc=1`), since the resends come from the player's side. A congestion window on the player's own channel (the bench's `clientcc=1`) removes it: in the same 8 runs no view came more than 1.4 s late, orders reached the screen after 260 to 344 ms (median of the minute), and the player resent at most 109 KB. The game client has it since 8 December (`net_ServerLinkCongestion`, on by default). Rerun with the window on and off (3 runs of the late game): frozen 290 against 6,297 ms a minute, the latest view 1.1 against 10.6 s late; early in a game one run in three still resent 334 KB and held orders up to 12 s while the views stayed smooth. At ordinary loss (3 % steady, `bad`, `wifi`, 11 runs each) the order's median moved by 5 to 11 ms either way. In the lab, on a 256 kbit/s uplink with heavy orders over 10 minutes (two games each), the window froze 15 and 17 ms a minute against 115 and 16 without, with orders' 99th percentile at 1,255 and 1,244 against 1,427 and 1,631 ms. The model has no term for it: it predicts the order's own 1.5 s wait and nothing after. The same resends are the likely reason the slow-uplink figures of native ICE and our engine + FAF's ICE adapter are 1.4 and 2.9 times the model's.
2. **Client-server's resend timeout doubles through a run of losses.** When a run of losses outlasts the resend timeout, the resend is lost in the same run, and each further timeout waits twice as long (up to 64 times) until an acknowledgement of something new comes back (`NetChannel.cpp`, the backoff). Recovery times on the bench cluster at 100, 165, 260, 365 and 465 ms. On 10 minutes of 10 % loss in runs of 3 this freezes the picture 356 ms a minute (bench; the model 252, the average of five simulated hours), on 6 % in runs of 3, 248 (172). Since 8 December the server copies each such resend once, 20 ms after it, unless it is acknowledged by then (`--timeout-copy-ms`, 20 by default; 0 turns it off), so a resend lost in the same run gets a second try a gap later instead of after the doubled timeout. The model predicted it first (25 to 30 % less frozen time on losses in runs, 81 % less on the worst network). In the lab's 5-minute games with copies against none the picture froze 381 against 540 ms a minute at 8 % loss in runs of 4, 411 against 544 at 12 %, 9 against 122 on the worst network and 103 against 117 on wifi; on the bench, 15 runs of 60 s on 8 networks early and late in a game, it was lower in 13 of the 14 cells that froze, 1,810 against 2,496 ms a minute summed. The copies cost datagrams only after a timeout, up to about a third of the resent bytes late in a game at 10 % loss, and the wifi late game's 99th percentile of orders rose from 433 to 473 ms.
3. **After an outage, client-server catches up by running fast.** After 3 s with no connection, the orders given during the outage reach the screen up to 5.5 s after the click (99th percentile of the minute), and the display then runs up to 15 % fast, gaining about 0.115 s a second, until it is back at its usual distance behind the server about 25 s later. Lockstep freezes for the outage and then goes on at its usual pace.

![Client-server after a 3 s outage](images/net-measurements/outage_catchup.svg)

## Why replays can't tell the difference

A lockstep game runs the whole simulation on every client, and only orders travel. A replay file holds the game's setup and that stream of orders, and playing it back reads the stream from the file (`CReplayClient`); no connection is opened. Everything here changes when and how the orders' bytes travel between players, never what a beat holds, so a replay recorded with any of these settings plays on any build. The order delay (`net_Lag`) decides how far ahead of its turn a beat is sent; the beat an order runs in is still recorded as it happened.

## Two-client games

Two of our x64 clients in native mode on one machine, both armies handed to M28AI at its hardest, 8 minutes of play on scfa_re_lockstep, the link shaped by mpemu (`shaping: links`) from the start of play. "Before" set the shipped values (`net_FlushBeats=0;net_LagAuto=0;net_GameChannel=0;net_MaxSendRate=2048;net_MaxBacklog=2048;net_FastRetransmit=0`, which is native ICE as it was before this work, carrying the shipped packets); "after" used the defaults. The clients logged every pause (`net_LogShownBeatMs=150`), every late beat (`net_LogBeatWaitMs=150`) and, every 100 beats, how long beats took from being sent to being on screen. Each game's recording was then played back in headless.

| Game (played 2026-11-17/18) | Link | Network code | Pauses (client 1 / 2) | Time paused | Beats that waited 150 ms or more for the other player | Beat sent to on screen, median |
|---|---|---|---|---|---|---|
| Before, 22:26 | typical | native ICE before this work | 37 / 24 | 6.4 / 4.4 s | 18 / 26 | 506 / 507 ms |
| After, 00:13 | typical | native ICE | 19 / 21 | 3.3 / 3.7 s | 28 / 27 | 504 / 504 ms |
| Before, 22:43 | bad | native ICE before this work | 18 / 20 | 3.0 / 3.7 s | 165 / 165 | 506 / 504 ms |
| After, 00:21 | bad | native ICE | 21 / 16 | 3.7 / 3.0 s | 86 / 128 | 505 / 506 ms |

Pauses and waits leave out the first 100 beats (loading and the first frames). Every game reached beat 4,500 to 4,630 without a desync, and every recording plays back in headless with every checksum matching to its last beat. Two clients and two AI armies on one machine make the simulation itself late now and then, and at the shipped 500 ms order delay both carriers cover these two links, so most of the pauses left are the machine's, not the network's; on the bad link, beats that waited on the other player fell from 165 to 86 and 128 a game.

Three more games checked other kinds of player:

- **Our released x86 build and this one** (2026.11.001-stable, through mpemu's relay on the typical link, M28AI, the shipped connection since neither end runs native links): no desync to beat 4,510.
- **A player on the retail exe and ours** (the shipped exe, x86, through mpemu's relay on the typical link): the link carried the game, with this side on the new send settings, until the two desynced at beat 1,400. The same game with every send change switched off on this side desynced as well, at beat 1,200, so the desync comes from that exe meeting FAF game version 3841's data, not from how the beats travelled. A third game sent the retail player a 44,891-byte test order at beat 300 at the new rate (`net_TestBurstBeat=300`, `net_TestBurstBytes=44891`): the beats after it arrived 194 to 205 ms after the ones before them, where the shipped rate held them for about 21 s.
- **An older build of ours and this one** (the playable exe from 2026-11-13, natively on the typical link): both fell back to native ICE as it was before this work, and play went on until a desync at beat 1,800 that the older exe's own log explains (it predates the simulation patches for FAF game version 3841).

## Not done, and why

- **Native ICE with players on another build or through FAF's ICE adapter.** Native ICE needs our engine at both ends of a link; with anyone else a link keeps the shipped packets with our engine's send settings. FAF's games still go through the adapter by default.
- **Less upload in large games.** Each lockstep player sends every beat to every other player, so upload grows with the player count (seven copies in a 4v4). Sending it once to a relay that copies it on needs a relay in every game, which peer-to-peer play doesn't have; the dedicated server already works that way.
- **Rejoining after a drop by default.** A player whose game crashed or lost its link can take the seat back (`net_RejoinAccept`), but it stays off by default: on FAF's current development data a rejoin was seen to desync.
- **Native ICE links that libjuice drops.** libjuice ends a working link when 30 s pass with no answer to its consent checks (one every 4 to 6 s, never resent); under heavy loss on every connection the lab saw this end links that then took 5 to 12 s to come back, and not under the same loss in runs ([NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#problems-found)).
- **The order delay set from the network by default.** The bench shows most networks need far less than 500 ms, but the two automatic versions tried pulled the two clients' delays apart (each client sees only how late the other's beats arrive, not its own), so `net_LagAuto` stays a switch for good links. Doing better needs each player to hear how late its beats arrive at the others, through the shared peer announcement (`net_PeerFeatures`), which is off by default.
- **Compressing the stream with zstd, parity datagrams instead of repeats, sending each datagram on two paths, priority marks (DSCP).** A beat is tens of bytes, so headers and repeats make up the bytes on the wire; each of these would save or gain little for its cost, and none was measured.
- **IPv6 between players.** Peer-to-peer links stay IPv4; the dedicated server takes IPv6.

## Method

### The bench: real connections, simulated network

`scfa_netbench` (`tests/net/NetBench.cpp`) runs the game's real network code in one process, joined by in-process links that add one-way latency, jitter (uniform, order kept), loss (independent, or in runs of `burst` datagrams on average), an uplink bandwidth and outages:

- **FAF retail and our engine + FAF's ICE adapter** (`carrier=plain`): two of the game's `CNetUDPConnector`s with the setup's settings. Each player sends a beat every 100 ms as the game's issue thread does: each order its own message (a Poisson count at 120 actions a minute, 1 to 12 unit ids and a target each), a 20-byte checksum, then the beat's end; the other player times each beat's end as its dispatch delivers it.
- **Native ICE** (`carrier=channel`): the same beats on two `NetChannel`s with native ICE's settings.
- **Client-server** (`carrier=server`): a server `NetChannel` sending views of log-normal size (1,000 or 10,000 bytes on average, as the server's compressed stream carries them) every 100 ms, and a player's `NetChannel` and display code: the client's own buffer, made-up beats and clock decide when each beat is shown. The player sends orders up at the same rate as above. The server's simulation time is left out.

Each run is 60 s of beats and every cell is 3 seeds, 6 runs at a time, on a home high-performance server (Linux, the Linux release build, in a container held to 8 cores). `tools/netbench/run.py` runs the sets: `base` (the networks below × the four setups and the three send settings), `grid` (the model's check grid: one-way 20, 60 or 120 ms, loss 0 to 10 %, alone or in runs of 3), `sweeps` (the tables above) and `long` (10-minute runs on wifi, bad and worst).

| Network | One way | Jitter | Loss | Other |
|---|---|---|---|---|
| lan | 1 ms | ±0.5 ms | 0 | |
| good | 20 ms | ±3 ms | 0.1 % | |
| typical | 40 ms | ±10 ms | 0.5 % | |
| wifi | 30 ms | ±25 ms | 2 %, in runs of 3 | |
| bad | 80 ms | ±30 ms | 3 %, in runs of 2 | |
| worst | 150 ms | ±50 ms | 5 % | |
| order-burst | 40 ms | ±10 ms | 0.5 % | one 44,891-byte order at 20 s (a large order from replay 27039808) |
| slow-uplink | 40 ms | ±10 ms | 0.5 % | the same order on a 256 kbit/s uplink |
| outage | 40 ms | ±10 ms | 0.5 % | 3 s with nothing getting through either way, at 30 s |

### From delivery times to freezes

The bench records when each beat (lockstep) or view (client-server) arrived. Lockstep freezes come from those arrival times through the game's pacing, the recursion in [The model](#lockstep-faf-retail-our-engine--fafs-ice-adapter-native-ice), so the bench and the model count them the same way: per minute of beats. Client-server freezes come from the moments the client's display showed a real beat, after the first 20 s, as the lab counts them.

## Repeating the runs

The bench ran on 2026-12-06/07 from branch `feat/netcompare-529`; the model was checked against it again on 2026-12-08 after the fixes to its channel rules (see [NETWORK_COMPARISON.md](NETWORK_COMPARISON.md#the-model-against-the-lab)).

```bash
# The bench (Linux; on Windows the target is the same).
cmake --build --preset linux-clang-x64-release --target scfa_netbench
B=build/linux-clang-x64-release/scfa_netbench
for S in base grid sweeps; do
  python3 tools/netbench/run.py --bench $B --out bench-$S.jsonl --set $S --seeds 3 --jobs 6
done
python3 tools/netbench/run.py --bench $B --out bench-long.jsonl --set long --seeds 3 --seconds 600 --jobs 6
# The model (Rust): its tests, then the prediction for every bench cell.
(cd tools/netmodel && cargo test --release && cargo build --release)
python3 -c 'import json,sys; sys.path.insert(0,"tools/netbench"); import run; json.dump(run.PROFILES, open("profiles.json","w"))'
for S in base grid sweeps; do
  # The stored bench predates the channel's reordering reset and the DATA copies' default (both 2026-12-07): give its
  # rows those builds' values. A bench made now needs neither option.
  tools/netmodel/target/release/netmodel check bench-$S.jsonl --profiles profiles.json --out model-$S.json --display $B       --reorder-persist 0 --convar net_DuplicateGapMs=0
done
# Tables and charts (the charts above are docs/images/net-measurements/).
python3 tools/netbench/fourway.py --model model-base.json model-grid.json model-sweeps.json \
    --runs bench-base.jsonl bench-grid.jsonl bench-sweeps.jsonl --images docs/images/net-measurements --tables tables.md
# One prediction by hand, e.g. native ICE on the bad network at the shipped order delay:
tools/netmodel/target/release/netmodel predict setup=channel latency=80 jitter=30 loss=0.03 burst=2 lag=500 --json
# One bench run by hand, e.g. the slow uplink in a client-server late game:
$B seconds=60 carrier=server view=10000 latency=40 jitter=10 loss=0.005 bandwidth=256 burstat=20 burstbytes=44891
```
