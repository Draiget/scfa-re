"""Launch the original FA on a replay (or /map skirmish), start the sampler, push sim speed up.

usage: run_game.py <outdir> <seconds> -- <game args...>
  e.g. run_game.py tmp/perf/rep 1500 -- /replay C:\path\game.scfareplay /replayid 123 /nomovie
The game runs in a user profile of its own below <outdir>, windowed (tools/cmd/isolated-run, built here with go).
From Git Bash, set MSYS_NO_PATHCONV=1 so /replay etc. are not rewritten into paths.
"""
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
outdir = os.path.abspath(sys.argv[1])
os.makedirs(outdir, exist_ok=True)
seconds = int(sys.argv[2])
game_args = sys.argv[sys.argv.index("--") + 1:]
exe = os.environ.get("FA_EXE", r"C:\ProgramData\FAForever\bin\ForgedAlliance.exe")
log = os.path.join(outdir, "game.log")
isolated = os.path.join(outdir, "isolated-run.exe")
subprocess.run(
    ["go", "build", "-o", isolated, "./cmd/isolated-run"], cwd=os.path.join(HERE, "..", "..", "tools"), check=True
)
game_args = ["/init", "init.lua", "/nobugreport", *game_args]
if "/windowed" not in [a.lower() for a in game_args]:
    game_args += ["/windowed", "1920", "1080"]
limit = "%ds" % (seconds + 10)
profile = os.path.join(outdir, time.strftime("user_%Y%m%d_%H%M%S"))  # each game has one of its own
# It ends the game after its time, and says at the end whether the player's own files changed.
game = subprocess.Popen(
    [isolated, "-root", profile, "-timeout", limit, "--", exe, *game_args, "/log", log],
    stdout=subprocess.PIPE,
    text=True,
)
pid = None
for line in game.stdout:
    print(line.rstrip(), flush=True)
    if line.startswith("pid "):
        pid = line.split()[1]
        break
if pid is None:
    sys.exit("no game was started")
with open(os.path.join(outdir, "sampler.out"), "w") as sampler_out:
    sampler = subprocess.Popen(
        [sys.executable, os.path.join(HERE, "sampler.py"), pid, outdir, str(seconds), "60"],
        stdout=sampler_out,
        stderr=subprocess.STDOUT,
    )
t0 = time.time()
sped = False
while game.poll() is None and time.time() - t0 < seconds:
    time.sleep(2)
    if not sped:
        try:
            text = open(log, encoding="latin1").read()
        except OSError:
            continue
        if "Game time: 00:00:" in text and "Session time" in text:
            time.sleep(3)
            keys = [sys.executable, os.path.join(HERE, "speedkeys.py"), pid, "12"]
            subprocess.run(keys, stdout=subprocess.DEVNULL, check=False)
            sped = True
            print("speed keys posted at %.0fs" % (time.time() - t0), flush=True)
print("game exit", game.poll(), "after %.0fs" % (time.time() - t0), flush=True)
print(game.stdout.read(), flush=True)  # until isolated-run has ended the game and compared the player's files
sampler.terminate()
