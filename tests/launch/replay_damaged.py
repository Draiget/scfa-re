"""What the replay check makes of recordings that are damaged, cut off on their way or of another mod.

Runs the real prewarm.py, plan.py, shard.py, report.py and sets_stage.py one after another on six made-up recordings,
which a server on this computer hands out in FAF's place. No game is played: a recording that is ready passes. The same
on every system. Writes into the folder for temporary files. Run by tests/launch/ProgramTests.cpp.
"""

from __future__ import annotations

import base64
import contextlib
import gzip
import http.server
import io
import json
import sys
import tempfile
import threading
import zipfile
import zlib
from pathlib import Path
from types import ModuleType, SimpleNamespace

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path[:0] = [str(TOOLS / "parity-data"), str(TOOLS / "replay-parity")]

import common  # noqa: E402 - its folder is known only now
import plan  # noqa: E402
import prewarm  # noqa: E402
import report  # noqa: E402
import sets_stage  # noqa: E402
import shard  # noqa: E402

VERSION = 3841
PREFERENCES = "SHGetFolderPath('LOCAL_APPDATA') .. 'Gas Powered Games/Supreme Commander Forged Alliance'"
INIT = f"custom_vault_path = ''\nMountDirectory({PREFERENCES}, '/preferences')\n"


def recording(mod: str = "faf", sim_mods: list | None = None) -> bytes:
    """A recording as FAF hands it out. What the engine would read of it is JSON here."""
    body = {
        "map": "a_map",
        "scmap": "",
        "matchmaker": False,
        "version": f"Supreme Commander v1.50.{VERSION}",
        "mods": sim_mods or [],
    }
    data = json.dumps(body).encode()
    packed = base64.b64encode(len(data).to_bytes(4, "big") + zlib.compress(data))
    return json.dumps({"featured_mod": mod, "num_players": 2}).encode() + b"\n" + packed


def zip_without_a_mod() -> bytes:
    file = io.BytesIO()
    with zipfile.ZipFile(file, "w") as archive:
        archive.writestr("readme.txt", "no mod_info.lua")
    return file.getvalue()


WHOLE = recording()
CUT = WHOLE[:-20]
# What the server sends for each path, the last one again and again. None ends the connection halfway.
ANSWERS = {
    "/1": [WHOLE],
    "/2": [WHOLE],
    "/3": [CUT],
    "/4": [recording("coop")],
    "/5": [None, WHOLE],
    "/6": [recording(sim_mods=[{"name": "M28AI", "version": 99.0}])],
    "/m28ai.v0099": [zip_without_a_mod()],
}


class Server(http.server.BaseHTTPRequestHandler):
    def do_GET(self) -> None:
        answers = ANSWERS[self.path]
        answer = answers.pop(0) if len(answers) > 1 else answers[0]
        self.send_response(200)
        self.send_header("Content-Length", str(len(answer or WHOLE)))
        self.end_headers()
        self.wfile.write(CUT if answer is None else answer)

    def log_message(self, *_: object) -> None:
        pass


def run(tool: ModuleType, *arguments: object) -> int:
    """The tool's answer to this command line. What it prints is not shown."""
    sys.argv = [tool.__name__, *map(str, arguments)]
    with contextlib.redirect_stdout(io.StringIO()):
        return tool.main()


class ShardWithoutGames(shard.Shard):
    def map_folder(self, _: str) -> None:
        return None

    def launch(self, prepared: dict) -> None:
        self.record({"id": prepared["item"]["id"], "verdict": "pass"})


def check(folder: Path) -> None:
    corpus, cache, out = folder / "corpus.tsv.gz", folder / "cache", folder / "results"
    with gzip.open(corpus, "wt", encoding="utf-8") as file:
        file.writelines(f"{number}\t1000\t2\ta_map\tcached\n" for number in range(1, 7))
    cache.mkdir()
    # An earlier run left recording 2 damaged, and called it unsupported.
    (cache / "2.fafreplay").write_bytes(CUT)
    old = {"id": 2, "state": "unsupported", "reason": "unreadable: cut"}
    (cache / "index.jsonl").write_text(json.dumps(old) + "\n", encoding="utf-8")

    fetch = ("--bucket", 0, "--cache", cache, "--game-version", VERSION, "--delay", 0)
    run(prewarm, "replays", "--corpus", corpus, *fetch)
    for number, entry in sorted(prewarm.read_index(str(cache / "index.jsonl")).items()):
        print(f"index: {number} {entry['state']} {entry['reason']}")

    planned = folder / "plan.json"
    run(plan, "--corpus", corpus, "--index", cache, "--set", "all", "--jobs", 1, "--out", planned)
    made = json.loads(planned.read_text(encoding="utf-8"))
    items = [item for one in made["shards"] for item in one["replays"]]
    print("plan:", *sorted(item["id"] for item in items), "without", *(one["id"] for one in made["unsupported"]))

    (cache / "1.fafreplay").write_bytes(CUT)  # damaged on its way into this job
    (folder / "pack" / "bin").mkdir(parents=True)
    (folder / "pack" / "bin" / "init_ci.lua").write_text(INIT, encoding="utf-8")
    paths = {name: str(folder / name) for name in ("pack", "maps", "m28", "work")}
    choices = {"stretch": None, "perf": False, "load_trace": False, "slots": 1, "minutes": 60, "delay": 0}
    args = SimpleNamespace(replays=str(cache), out=str(out), game_version=VERSION, **paths, **choices)
    with contextlib.redirect_stdout(io.StringIO()):
        ShardWithoutGames(args, items).run()

    failed = run(report, "--plan", planned, "--results", out, "--out", folder / "report")
    told = json.loads((folder / "report" / "report.json").read_text(encoding="utf-8"))
    for one in told["replays"]:
        print(f"report: {one['id']} {one['verdict']}")
    print("the check fails:", bool(failed), *told["regressions"])

    # The one that is damaged comes first: the others are made ready all the same.
    (folder / "sets").mkdir()
    (folder / "sets" / "replays.tsv").write_text("replay\n3\n6\n1\n", encoding="utf-8")
    names = ("sets", "pack", "maps", "m28", "work", "pool")
    folders = [word for name in names for word in (f"--{name}", folder / name)]
    failed = run(sets_stage, *folders, "--replays", cache, "--game-version", VERSION, "--delay", 0)
    print("the sets fail:", bool(failed), "ready", *sorted(file.stem for file in (folder / "pool").iterdir()))


server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Server)
threading.Thread(target=server.serve_forever, daemon=True).start()
common.REPLAY_URL = f"http://127.0.0.1:{server.server_port}/%d"
shard.MOD_URL = f"http://127.0.0.1:{server.server_port}/%s"
common.replay_body_info = json.loads
common.replay_beats = lambda _: 1000
sets_stage.Shard = ShardWithoutGames
with tempfile.TemporaryDirectory() as temporary:
    check(Path(temporary))
server.shutdown()
