# What made the game slow

What was wrong before each speed-up that the project has, so that new code avoids it and the checks look for the right thing.

## 26 December 2026: all 427 speed-ups of `master`

| | |
|---|---|
| Question | which mistakes cost this game its time, and which are rare? |
| Read | the messages of the 427 commits that `git log --grep='^perf'` finds at [`968452f185`](https://github.com/Draiget/scfa-re/commit/968452f185) — a line beginning `perf` in the message; 410 of them begin the subject with it |
| Way | one main bucket for each, sorted by an AI model from the message alone: the buckets below classify messages, not proven causes. A program found each of its 287 quotes of a measured gain in the commit. The other 140 name no number |

| What was wrong | Speed-ups |
|---|---|
| Work for what did not change, or does nothing | 111 |
| Memory that is scattered, or records too large | 62 |
| The same work done again | 47 |
| Work of the graphics card itself | 35 |
| One thread did what several can | 34 |
| A search where an index would do | 21 |
| Waiting: a lock, another thread, the graphics card | 18 |
| Large things copied | 14 |
| Order of frames and queues | 14 |
| A call chosen at run time for each thing | 13 |
| Options of compiler, linker and profile | 10 |
| Files, network or system calls where somebody waits | 9 |
| Memory asked for in a repeated path | 7 |
| Arithmetic one by one | 5 |
| Texts and names | 1 |
| Something else | 26 |

**Conclusion, by message:** 179 of the 427 messages say work was not needed — nothing had changed, it had been done already, or an index would have answered. The layout of the data is next by message count (62). Calls chosen at run time and memory asked for in a loop are rare in these messages (13 and 7). What a message says was wrong is not by itself a measured cause.

## What such a change gave in the game

The numbers of the commits, each read there. Each is of the whole simulation or of a beat, but for the
collector, whose gain is that of one collection.

| | Commit | What changed | Measured in | Gain |
|---|---|---|---|---|
| layout | [`aa9e610824`](https://github.com/Draiget/scfa-re/commit/aa9e610824) | what each tick reads of a unit lies on few cache lines | two whole recorded games | cycles -2.7 % with 12 players, -1.0 % with AI |
| layout | [`9e045f2f2a`](https://github.com/Draiget/scfa-re/commit/9e045f2f2a) | units of one size lie together | four games on four cores | cycles -2.4 % (0.3 to 4.4), about 0.5 % for one game alone |
| layout | [`cea0f302cf`](https://github.com/Draiget/scfa-re/commit/cea0f302cf) | the walk over the tasks asks for the next units early | a large battle, 4 workers | beat -2.9 %, processor time -0.3 to -0.6 % |
| layout | [`b829ff3077`](https://github.com/Draiget/scfa-re/commit/b829ff3077) | the script collector keeps its state in registers | recorded games, one thread | collections -4.6 and -6.8 % with 12 players |
| left out | [`05a63a6d0b`](https://github.com/Draiget/scfa-re/commit/05a63a6d0b) | units that stand still sleep | 8,000 units, one thread | time -2.85 and -2.70 % in a fight, -1.38 and -1.26 % in another battle |
| left out | [`e129e91552`](https://github.com/Draiget/scfa-re/commit/e129e91552) | a view looks only at what changed | a recorded game with 12 players | instructions -22.7 %, cycles -4.1 %, time -3.0 % |
| left out | [`7bbc876777`](https://github.com/Draiget/scfa-re/commit/7bbc876777) | what did not change keeps its last answer | the same game | instructions -2.3 %, time -2.6 % |
| left out | [`3a369aa5a7`](https://github.com/Draiget/scfa-re/commit/3a369aa5a7) | the index of a view follows the changes | a recorded game with 16 players | instructions -0.6 %, time -2.0 % |
| left out | [`e07e993114`](https://github.com/Draiget/scfa-re/commit/e07e993114) | only the touched cells are read | 16 players, 3 workers | time for the views 10.2 to 8.0 ms in a beat |

**Conclusion, row by row:** each row above is its own metric on its own workload — cycles, beat time, collection time, view time, elapsed time — and the rows do not add up to a whole-game gain. One row shows instructions and time parting: [`e129e91552`](https://github.com/Draiget/scfa-re/commit/e129e91552) counted 22.7 % fewer instructions and 3.0 % less time; its commit says the parts were not measured apart, so the row credits neither change alone, and no cause for the gap is shown there.

**What it does not show:** what the original classes would gain if they were laid out anew as a whole. Nobody has tried that; a
trial in recorded games has to come before any promise. The causes were sorted by the message and not by the code.
