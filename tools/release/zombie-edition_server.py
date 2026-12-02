#!/usr/bin/env python3
"""zombie-edition_server.py VERSION PROJECT.dsp OUTDIR ROOT: build Zombie
Edition's server (hl.dll) as the retail file's build was made, for
zombie-edition.sh.

VERSION is beta (the open beta), 1.0 or 1.01. PROJECT.dsp is dlls\\hl.dsp in the
source tree that zombie-edition.sh lays out at retail's PDB path,
E:\\SIERRA\\SDKNew; ROOT is the folder mapped to drive E: in the Wine prefix
copy (VC_WINEPREFIX); OUTDIR is dlls\\Profilehl, deleted first. The steps:

- a full build of hl.dsp's Profile configuration (retail's CodeView record
  names E:\\SIERRA\\SDKNew\\dlls\\Profilehl\\hl.pdb), linked with the clock
  frozen at 2008-03-29 12:09:03 UTC: that link creates hl.pdb, and its time
  is the PDB's signature in retail's record (0x47ee315f; all three releases
  have the same PDB);
- the PDB's history. The open beta's record has age 1038 (0x40e), 1.0's age
  1127 (0x467), 1.01's age 1159 (0x487): hl.pdb was written by that many
  links. LINK 6.00 with /incremental:no creates a PDB at age 1 and adds 1 per
  link into it, so the full build's link is followed by 1037, 1126 or 1158
  relinks of the same objects with the clock frozen at the release's link
  time, 2008-10-31 16:50:22 UTC, 2008-11-21 17:01:44 UTC or 2008-11-22
  14:59:50 UTC (libfaketime), which also sets the COFF, export and debug
  directory time stamps (all equal in retail). Only the two times and the
  count are known; the relinks stand in for the PDB's unknown history.

Uses build_dsp.py (from the folder above this one); VC_TOOLCHAINS,
VC_WINEPREFIX and VC6_CRT come from the environment. HLZE_PDB_LINKS overrides
the number of links (for a quick check of the steps; the image then has
another age).
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

TOOLS = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.dont_write_bytecode = True  # no __pycache__ in the checkout
sys.path.insert(0, TOOLS)
import build_dsp  # noqa: E402

VERSIONS = {  # VERSION: retail's link time (UTC), the PDB's age
    "beta": ("2008-10-31 16:50:22", 1038),
    "1.0": ("2008-11-21 17:01:44", 1127),
    "1.01": ("2008-11-22 14:59:50", 1159),
}
PDB_CREATED = "2008-03-29 12:09:03"
CONFIG = "hl - Win32 Profile"


def main():
    if len(sys.argv) != 5 or sys.argv[1] not in VERSIONS:
        sys.exit(__doc__.split("\n\n")[0])
    LINK_TIME, PDB_LINKS = VERSIONS[sys.argv[1]]
    PDB_LINKS = int(os.environ.get("HLZE_PDB_LINKS") or PDB_LINKS)
    dsp, out, root = (os.path.abspath(p) for p in sys.argv[2:])
    if not os.environ.get("VC_WINEPREFIX"):
        sys.exit("zombie-edition_server.py: set VC_WINEPREFIX to the prefix copy that maps E: to ROOT")
    shutil.rmtree(out, ignore_errors=True)
    print(f"server: full build, link 1 of {PDB_LINKS} at {PDB_CREATED} UTC (creates hl.pdb)", flush=True)
    # output through a file, not a pipe (Wine's background services could keep a pipe open)
    with tempfile.TemporaryFile() as tmp:
        r = subprocess.run([sys.executable, os.path.join(TOOLS, "build_dsp.py"), dsp, CONFIG, out, "--name", "hl",
                            "--drive", f"E:={root}", "--link-time", PDB_CREATED, "--full"],
                           stdin=subprocess.DEVNULL, stdout=tmp, stderr=subprocess.STDOUT)
        tmp.seek(0)
        text = tmp.read().decode("latin-1")
    if r.returncode:
        sys.exit(f"full build failed ({r.returncode}):\n{text}")
    print("".join("  " + line + "\n" for line in text.splitlines() if line.startswith("compiled ")), end="", flush=True)

    # relink exactly as build_dsp.py did, into the same hl.pdb
    build_dsp.DRIVES.append((root, "E:"))
    _, link, sources = build_dsp.parse_dsp(dsp, CONFIG)
    dspdir = os.path.dirname(dsp)
    w = build_dsp.winpath
    objs = [os.path.join(out, os.path.splitext(os.path.basename(s["path"].replace("\\", "/")))[0] + ".obj")
            for s in sources if not s["exclude"]]
    link = [f for f in link if not re.match(r"^/(out|map|pdb|implib):", f, re.I) and f.lower() != "/map"]
    link += [f"/out:{w(os.path.join(out, 'hl.dll'))}", f"/map:{w(os.path.join(out, 'hl.map'))}",
             f"/pdb:{w(os.path.join(out, 'hl.pdb'))}", f"/implib:{w(os.path.join(out, 'hl.lib'))}"]
    if PDB_LINKS > 1:
        print(f"server: links 2 to {PDB_LINKS} at {LINK_TIME} UTC", flush=True)
    build_dsp.LINK_TIME = LINK_TIME
    with open(os.path.join(out, "relink.log"), "w") as log:
        for k in range(2, PDB_LINKS + 1):
            rc, text = build_dsp.run(["LINK"] + link + [w(o) for o in objs], dspdir, log)
            if rc:
                sys.exit(f"link {k} failed:\n{text}")
            if k % 100 == 0:
                print(f"  link {k} of {PDB_LINKS}", flush=True)


if __name__ == "__main__":
    main()
