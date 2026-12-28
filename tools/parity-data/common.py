"""What corpus.py takes: the sets that every corpus holds, the columns of its file, and who asks FAF."""

# Cloudflare in front of FAF refuses Python's default user agent (error 1010).
USER_AGENT = "scfa-re-parity-data/1.0 (+https://github.com/Draiget/scfa-re)"

# docs/development/PR_REPLAY_CHECK.md. tools/replays/Corpus.cpp and tools/replay-parity/parity.py have them too.
# One list for every game version: a run keeps the ids its version's corpus holds. Game version 3835's first
# (docs/development/PR_REPLAY_CHECK.md), then 3840's, picked from replay parity run 42771586614, then 3841's, from run
# 50271385194 (all pass, played to game over).
CORE_SET = [26902315, 26930624, 26943656, 26883423, 26881085, 26928211, 26989770, 26897073,
            28016454, 28063699, 28059028, 28070914, 28058778, 28038031, 28013263, 28041625,
            28143496, 28134984, 28172409, 28226258, 28223242, 28234073, 28221755, 28257003]  # fmt: skip
EXTENDED_SET = [26975290, 26953273, 27034831, 26917867, 26876279, 26935800, 26898759,
                27004084, 26915859, 26905122,
                28035761, 28004977, 28012666, 28094872, 28011154, 28052742, 28072694, 28005584, 28072023,
                28010105,
                28196140, 28155401, 28197354, 28273167, 28271807, 28166635, 28160911, 28215552, 28248707,
                28161683]  # fmt: skip

# Corpus columns (corpus/<version>.tsv.gz, one replay per line, made by corpus.py build).
# map_kind: retail (a map the game ships) or cached (a top vault map), both in the maps cache,
# or download (fetched by the job that plays the replay).
CORPUS_COLUMNS = ("id", "ticks", "players", "map", "map_kind")
