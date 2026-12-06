# netcompare: the server and lockstep in the same lab

The tools behind [docs/NETWORK_COMPARISON.md](../../docs/NETWORK_COMPARISON.md): one game played as a dedicated-server game and as a lockstep game over the native links, on the same simulated networks, with the same orders, measured the same way.

| File | What it does |
|---|---|
| `lab.py` | Builds the networks in Linux network namespaces, runs one design, collects the logs into a run folder. Runs as root in a container started with `--privileged`. |
| `profiles.py` | The layouts (how far each place is from the internet's core), the conditions of a home connection and the timed events. |
| `matches.py` | Writes the match files: Seton's Clutch with 2, 4 or 8 measured players, AIs in the other spots. |
| `schedule.py` | Writes a player's order schedule from the per-player figures of 270 FAF games. |
| `report.py` | One `summary.json` per run folder, with the same figures for both designs, and a Markdown table of them. |
| `charts.py` | The SVG charts of the comparison from summarized run folders. |
| `Dockerfile` | The lab's image: the Linux build image plus iproute2, iptables, conntrack, coturn and iperf3. |

## The network

```
player i:  nc-p<i> --LAN-- nc-r<i> (simulated home router: NAT, firewall) --home connection-- \
           nc-d<i> (another device on the same line) ---/                                       nc-core (the internet)
server:    nc-srv  --------------------------- data-centre link ------------------------------ /
STUN/TURN: nc-turn --------------------------------------------------------------------------- /
```

A condition (`profiles.py`) is set on the home connection, both ways (netem for delay, jitter and loss, tbf for a bandwidth and the router's buffer, fq_codel for a router that shares its queue fairly). A line with fq_codel gets one more namespace, `nc-m<i>`, a bridge standing for the modem: the router shapes its own line (tbf with fq_codel) and the line's delay, jitter and loss sit in the modem, because on Linux 6.1 fq_codel below netem stops the line once fq_codel drops a datagram (netem's backlog count wraps below zero). The server's link has only the layout's delay. Addresses are documentation addresses (198.51.100.0/24) standing in for public ones.

## The designs

- `server`: `server --match <file>` in `nc-srv`, and one `faf_server_probe --orders <schedule>` per measured player in its own home.
- `lockstep`: one `headless --live-match <file> --live-uid <id> --pace 100` per measured player. It builds the launch from the match file as every player of a lobby does, links every other player over the native links (libjuice ICE through the home routers, with STUN and TURN), and plays from beat 1 at the game's own pace. The links carry the game channel, as native mode does by default.
- `lockstep-shipped`: the same links carrying the shipped transport with the shipped send values (`net_GameChannel=0`, `net_NativeNetRedundancy=0`, `net_FlushBeats=0`, `net_FastRetransmit=0`, `net_MaxSendRate=2048`, `net_MaxBacklog=2048`): what FAF's Java ICE adapter carries today, as it forwards the game's datagrams unchanged.

## Building and running

```bash
# Linux build with the live lockstep player (headless links src/netlink only with this switch):
cmake --preset linux-clang-x64-release -DFAF_HEADLESS_LIVE=ON
cmake --build --preset linux-clang-x64-release --target server headless faf_server_probe
docker build -t faf-netlab:22.04 tools/netcompare          # FROM faf-linux:22.04 (tools/linux/Dockerfile)
python3 tools/netcompare/matches.py runs                    # runs/match-2p.lua, match-4p.lua, match-8p.lua

# One run: the 4v4, both designs' third, round trip 100 ms with jitter on every home connection.
docker run --rm --privileged --cpuset-cpus 8-19 -v "$PWD:/w" -w /w faf-netlab:22.04 \
  python3 tools/netcompare/lab.py --design lockstep --match runs/match-4p.lua --seconds 600 \
    --layout equal25 --profile jitter --scope all \
    --bin build/linux-clang-x64-release --data <FAF game data> --out runs/A-r100-ls --cpus 8-19

python3 tools/netcompare/report.py summarize runs/*/
python3 tools/netcompare/report.py table runs/A-*/
python3 tools/netcompare/charts.py runs docs/images/net-comparison
```

`--data` is a folder with FAF's game data and `faf/bin/init_replay.lua`, as headless and the server take it. `--juice-log info` (or `debug`) writes libjuice's own log into each lockstep player's output (`FAF_JUICE_LOG`), to see why ICE gave up on a link. Each process is pinned to its own CPUs inside `--cpus`; a lockstep player gets two, the server two, a test player one.

## What each run folder holds

| File | Written by | What |
|---|---|---|
| `run.json` | lab | every setting of the run, the exit codes |
| `orders-<uid>.txt` | lab (`schedule.py`) | the player's schedule; both designs get the same file for the same seed |
| `order-<uid>.csv` | both designs | per order: when it was given, the beat on screen then, the beat it ran in, when it was shown |
| `beat-<uid>.csv` | both designs | per beat: when it was shown (server: when its view arrived and when the client's display model showed it) |
| `link-<uid>.csv` | lockstep | each native link's state, path, RTT and counts, and the player's bytes sent, every second |
| `probe-<uid>.out`, `server.out` | server design | the test players' rate lines (bytes, RTT, loss) and the server's own log |
| `player-<uid>.out` | lockstep | how each link came up, the beats played, desync reports |
| `summary.json` | `report.py` | the figures |
