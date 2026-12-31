# How often the game throws

How many C++ exceptions a game throws. The reason to ask: thrown and caught, one costs more than returning a value, so even a rare throw in normal work is asked about. No price of one throw is measured on this page.

## 26 December 2026: recorded games on `headless`

| | |
|---|---|
| Question | is an exception a rare failure here, or a way of normal behaviour? |
| Way | a library in front of the C++ library counts each throw by the function that throws. It counted 500 of 500 planted ones |
| Built | `headless` of `macos-arm64-dev`; the commit it was built from was not recorded here |
| Machine | Mac with Apple M4 |

| Recorded game | Length | Thrown | By |
|---|---|---|---|
| 28259860, 4 armies | 16 minutes, 9,514 beats | 1 | a script error |
| [28041625](https://replay.faforever.com/28041625) | 35 minutes, 21,010 beats | 342 | 335 script errors; 7 from a trace that was left in, [#1261](https://github.com/Draiget/scfa-re/issues/1261) |
| three with 12 players each: [28058778](https://replay.faforever.com/28058778), [28094872](https://replay.faforever.com/28094872), [28011154](https://replay.faforever.com/28011154) | 25, 35 and 35 minutes | 46, 165 and 326; which is whose was not kept | 39, 158 and 319 script errors; 7 from the same trace in each |

All five ran to their end without a difference in their checksums.

The most, 342 in one game of 35 minutes, is the count this page shows; what they cost together is not shown here, because no price of one throw was measured here. That game took `headless` 612 seconds to play.

**Conclusion:** exceptions are rare failures in the simulation, most of them errors of a script. Frequency alone does not settle their price.

**What it does not show:** the lobby, the interface and loading in the client, which `headless` does not have. Whether many
come in one beat. A price measured on a small program can be another one in the depth of the engine's calls.
