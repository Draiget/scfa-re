# Lobby connection test

Open **Classic view** in the multiplayer lobby and select **Lag Test**.
The host presses **Lag Test** in the results panel to start. Each row shows
a player's lowest score and the peer on that connection.

```text
Alice: 90.0% -> Carol
Bob: 100.0% -> Alice
Carol: 100.0% -> Alice
```

The score is the percentage of 240 round-trip probe replies received within
500 ms, over about one minute. Probes use the actual reliable lobby peer
connections, including their routing and retransmissions. A missing or late
reply counts against the sending player's score. Duplicate replies do not
increase it. Equal scores choose the peer name alphabetically.

Probe times include both network directions and application scheduling.
They cannot identify which peer or ISP caused a delay, measure raw packet
loss or predict simulation performance. CPU scores remain unchanged.

All participants, including observers, must run a build with this feature.
The host can start once every peer advertises support. Players report their
own outgoing results. A detected scheduling pause longer than 200 ms makes
the run inconclusive. Shorter pauses can still affect the score.

Joining or leaving invalidates the results. Missing reports remain unknown and
are labelled after a five-second grace period. The host can start a fresh run 65 seconds
after the previous one started.

## Tests

Install the Python `lupa` package, then run the tests from the repository root.

```powershell
python tests/lobby/test_connection_score.py
```

The tests use Lua 5.1 and a simulated three-peer transport to check deadlines,
loss, duplicate replies, shared worst-peer results, unsupported clients,
membership changes, scheduling pauses, and malformed reports. These tests do
not replace a live multi-PC lobby test.
