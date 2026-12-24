"""Stage the Android OpenJDK runtime for Neroxis. Called by android/app/build.gradle.kts."""

import hashlib
import re
import shutil
import sys
import tarfile
import urllib.request
from pathlib import Path


def source(name):
    """The address without https:// and the digest of an archive: LIBRARY map-java in cmake/settings/tools.cmake."""
    text = (Path(__file__).resolve().parents[1] / "cmake/settings/tools.cmake").read_text(encoding="utf-8")
    row = re.search(r"^scfa_library\(map-java RELEASE (\S+)\n(?:  .*\n)+", text, re.MULTILINE)
    url = re.search(rf"^  URL {name} https://([^\s)]+)", row[0], re.MULTILINE)[1]
    return url.replace("<release>", row[1]), re.search(rf"^  SHA256 {name} ([0-9a-f]{{64}})", row[0], re.MULTILINE)[1]


def archive(name, cache):
    file = cache / (name + ".tar.xz")
    url, sha256 = source(name)
    if not file.exists() or hashlib.sha256(file.read_bytes()).hexdigest() != sha256:
        with urllib.request.urlopen(f"https://{url}", timeout=90) as response:
            data = response.read()
        if hashlib.sha256(data).hexdigest() != sha256:
            raise ValueError(f"Android OpenJDK SHA-256 mismatch for {file.name}")
        file.write_bytes(data)
    return file


def stage(abi, out):
    binaries = {"arm64-v8a": "bin-arm64", "x86_64": "bin-x86_64"}[abi]
    out.mkdir(parents=True, exist_ok=True)
    for name in ("universal", binaries):
        with tarfile.open(archive(name, out.parent), "r|xz") as package:
            for entry in package:
                # The legal/ links repeat java.base's license. Keep the actual notices, skip links,
                # developer tools, desktop fonts and the compiler's symbol table.
                path = Path(entry.name)
                if not entry.isfile() or path.is_absolute() or ".." in path.parts:
                    continue
                if path == Path("bin/java"):
                    target = out / "libscfa_java.so"
                elif path.parts[0] in ("lib", "legal", "conf", "release") and not (
                    path.parts[:2] == ("lib", "fonts") or path.name in ("ct.sym", "jexec", "jspawnhelper")
                ):
                    target = out / "runtime" / path
                else:
                    continue
                target.parent.mkdir(parents=True, exist_ok=True)
                with package.extractfile(entry) as source, target.open("wb") as dest:
                    shutil.copyfileobj(source, dest)
    for required in ("libscfa_java.so", "runtime/lib/modules", "runtime/lib/server/libjvm.so", "runtime/lib/libjli.so"):
        if not (out / required).is_file():
            raise ValueError(f"Android OpenJDK is missing {required}")


if __name__ == "__main__":
    stage(sys.argv[1], Path(sys.argv[2]))
