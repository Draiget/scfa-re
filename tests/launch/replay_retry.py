"""What the runner that plays recorded games at home does with a download that was cut off.

Runs `fetch` and `retry` of the real tools/replay-parity/parity.py with a database of their own and a server on this
computer in FAF's place: the connection breaks for the first recording, and the archive of a mod is left over damaged
from an earlier run. No game is played. Writes into the folder for temporary files. On Windows alone, as parity.py is.
Run by tests/launch/ProgramTests.cpp.
"""

from __future__ import annotations

import base64
import contextlib
import http.server
import io
import json
import os
import sys
import tempfile
import threading
import zipfile
import zlib
from pathlib import Path

VERSION = 3835
MOD = "m28ai.v0099"


def recording(mods: list) -> bytes:
    """A recording as FAF hands it out. What the engine would read of it is JSON here."""
    body = {"map": "a_map", "scmap": "", "version": f"Supreme Commander v1.50.{VERSION}", "mods": mods}
    data = json.dumps(body).encode()
    packed = base64.b64encode(len(data).to_bytes(4, "big") + zlib.compress(data))
    return json.dumps(HEADER).encode() + b"\n" + packed


def archive_of_the_mod() -> bytes:
    file = io.BytesIO()
    with zipfile.ZipFile(file, "w") as archive:
        archive.writestr(f"{MOD}/mod_info.lua", "name = 'M28AI'")
    return file.getvalue()


HEADER = {"featured_mod": "faf", "num_players": 2, "featured_mod_versions": {"1": VERSION}}
WHOLE = recording([])
# What the server sends for each path, and how many bytes it announces.
ANSWERS = {
    "/1": [(WHOLE[:-20], len(WHOLE)), (WHOLE, len(WHOLE))],
    f"/mods/{MOD}.zip": [(archive_of_the_mod(), len(archive_of_the_mod()))],
}


class Server(http.server.BaseHTTPRequestHandler):
    def do_GET(self) -> None:
        answer, length = ANSWERS[self.path].pop(0)
        self.send_response(200)
        self.send_header("Content-Length", str(length))
        self.end_headers()
        self.wfile.write(answer)

    def log_message(self, *_: object) -> None:
        pass


def tell(when: str) -> None:
    rows = parity.db().execute("SELECT id, state, reason FROM replays ORDER BY id").fetchall()
    shown = [" ".join([str(number), state, *(why or "").split()[:1]]).rstrip(":") for number, state, why in rows]
    print(f"{when}:", ", ".join(shown))


with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as temporary:
    folder = Path(temporary)
    os.environ["SCFA_PARITY_DATA"] = temporary
    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "replay-parity"))
    import parity

    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Server)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    here = f"http://127.0.0.1:{server.server_port}"
    download = parity.download
    parity.download = lambda url, *rest: download(here + url.split("faforever.com")[1], *rest)
    parity.vault_header = lambda _: HEADER
    parity.replay_body_info = json.loads
    parity.replay_beats = lambda _: 1000
    settings = {"game_version": VERSION, "scan_range": [1, 1], "min_minutes": 0, "min_players": 0, "request_delay": 0}

    with contextlib.redirect_stdout(io.StringIO()):
        parity.cmd_init(None)
        parity.write_json(parity.CONFIG_PATH, parity.DEFAULT_CONFIG | settings)
        (folder / "vault" / "maps" / "a_map").mkdir()
        (folder / "vault" / "maps" / "a_map" / "a_map_scenario.lua").touch()
        (folder / "cache" / f"{MOD}.zip").write_bytes(b"PK, and the rest never came")
        (folder / "pool" / "2.fafreplay").write_bytes(recording([{"name": "M28AI", "version": 99.0}]))
        config = parity.load_config()
        parity.fetch_new(parity.db(), config, 1)
        parity.prepare(parity.db(), 2, config, parity.known_maps(config))
    tell("after the fetch")
    with contextlib.redirect_stdout(io.StringIO()):
        parity.cmd_retry(None)
    tell("after a retry")
    server.shutdown()
