#!/usr/bin/env python3
"""Download the MSVC 14.38 compiler from Microsoft into .local/msvc (no admin needed).

Every file is checked against the SHA-256 in Microsoft's own manifest.
Using it means you accept the Visual Studio Build Tools licence:
https://visualstudio.microsoft.com/license-terms/vs2022-ga-diagnosticbuildtools/
"""
import hashlib
import io
import json
import shutil
import sys
import urllib.request
import zipfile
from pathlib import Path

CHANNEL = "https://aka.ms/vs/17/release/channel"
PREFIX = "microsoft.vc.14.38.17.8."
WANTED = {
    PREFIX + "tools.hostx64.targetx64.base",
    PREFIX + "tools.hostx64.targetx64.res.base",
    PREFIX + "crt.headers.base",
}
DEST = Path(__file__).resolve().parent.parent / ".local" / "msvc"


def fetch(url):
    if not url.startswith("https://"):
        raise SystemExit(f"refusing non-https download: {url}")
    with urllib.request.urlopen(url, timeout=120) as r:
        return r.read()


def find_cl(dest=DEST):
    return next(iter(sorted(dest.glob("VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"))), None)


def install(dest=DEST):
    if find_cl(dest):
        return find_cl(dest)
    channel = json.loads(fetch(CHANNEL))
    item = next(i for i in channel["channelItems"]
                if i["id"] == "Microsoft.VisualStudio.Manifests.VisualStudio")
    manifest = json.loads(fetch(item["payloads"][0]["url"]))
    todo = {}
    for p in manifest["packages"]:
        pid = p["id"].lower()
        if pid in WANTED and p.get("language", "en-US") in ("en-US", "neutral"):
            todo[pid] = p
    missing = WANTED - set(todo)
    if missing:
        raise SystemExit(f"Microsoft's manifest no longer lists: {sorted(missing)}")
    tmp = dest.with_name(dest.name + ".partial")
    shutil.rmtree(tmp, ignore_errors=True)
    tmp.mkdir(parents=True)
    root = tmp.resolve()
    for pid, p in sorted(todo.items()):
        for pay in p["payloads"]:
            print(f"downloading {pid} ({pay['size'] // 1048576} MB)", flush=True)
            blob = fetch(pay["url"])
            if hashlib.sha256(blob).hexdigest() != pay["sha256"].lower():
                raise SystemExit(f"checksum mismatch: {pid}")
            with zipfile.ZipFile(io.BytesIO(blob)) as z:
                for info in z.infolist():
                    if not info.filename.startswith("Contents/") or info.is_dir():
                        continue
                    name = urllib.request.unquote(info.filename[len("Contents/"):])
                    out = (root / name).resolve()
                    if root not in out.parents:
                        raise SystemExit(f"unsafe path in package: {name}")
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_bytes(z.read(info))
    shutil.rmtree(dest, ignore_errors=True)
    tmp.rename(dest)
    cl = find_cl(dest)
    if not cl:
        raise SystemExit("compiler was unpacked but cl.exe is missing")
    return cl


if __name__ == "__main__":
    print(install())
    sys.exit(0)