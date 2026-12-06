#!/bin/sh
# Build a Half-Life: Zombie Edition release's DLLs (the open beta, October
# 2008, 1.0, November 2008, or the 1.01 hotfix, November 2008, whose DLLs 1.1
# ships unchanged) the way the retail files were built.
#
#   VC_TOOLCHAINS=/path/to/toolchains tools/release/zombie-edition.sh VERSION SRC OUT [server|client|both]
#
# VERSION: beta, 1.0 or 1.01. SRC: a checkout of the version's branch,
# hlze_beta, hlze_1.0.0 or hlze_1.0.1. OUT: a build folder.
# Compiler: Visual C++ 6.0 Professional as on the CD (tree vc6). The open
# beta's and 1.01's client LINK runs on the CD's MSVCRT.DLL (vc6.sh's
# default), and so does the open beta's server. 1.0's server and client and
# 1.01's server run on Wine's builtin msvcrt (VC6_CRT=wine): LINK orders the
# KERNEL32 import thunks with qsort, and only that runtime's order is retail
# 1.0's (on the CD's runtime CreateDirectoryA and TlsGetValue trade places);
# it also picks which copy of identical functions LINK keeps, and 1.0's
# client stand-ins were fitted under Wine's sort. Which runtime the retail
# linker ran on is not known; Wine's builtin is a stand-in, as for Survive
# in Catacombs 2.
#
# Server (hl.dll): identical to retail for 1.0 and 1.01, not yet for the open
# beta (docs/zombie-edition.md, docs/zombie-edition-1.0.md,
# docs/zombie-edition-1.01.md). Client (client.dll): identical for 1.0, not
# yet for the open beta and 1.01. The build environment is reproduced:
#  - the source tree at retail's PDB path, E:\SIERRA\SDKNew (the CodeView
#    record names ...\dlls\Profilehl\hl.pdb, the Profile configuration): a
#    symlink tree in OUT/root, which is drive E: of a copy of the Wine prefix
#    in OUT/wineprefix;
#  - a full build into dlls\Profilehl, deleted first, whose link creates the
#    PDB at 2008-03-29 12:09:03 UTC (its signature), then relinks at the
#    release's link time for the PDB's age: 1037 for the open beta (age 1038,
#    2008-10-31 16:50:22 UTC), 1126 for 1.0 (age 1127, 2008-11-21 17:01:44
#    UTC), 1158 for 1.01 (age 1159, 2008-11-22 14:59:50 UTC);
#    zombie-edition_server.py has the details. The relinks take a while.
# Client (client.dll): no debug directory, so only the link time matters (the open beta 2008-10-30 11:06:39
# UTC, 1.0 2008-11-20 14:53:07 UTC, 1.01 2008-11-22 11:43:50 UTC). A full
# build of the Release configuration into OUT/client in the toolchain's own
# Wine prefix.
set -eu
TOOLS=$(cd "$(dirname "$0")/.." && pwd)
. "$TOOLS/release/common.sh"

release_usage() {
	echo "usage: VC_TOOLCHAINS=/path/to/toolchains $0 VERSION SRC OUT [server|client|both]" >&2
	echo "  VERSION beta (branch hlze_beta), 1.0 (branch hlze_1.0.0) or 1.01 (branch hlze_1.0.1)" >&2
	echo "  SRC     a checkout of that version's branch" >&2
	echo "  OUT     a build folder, created if missing" >&2
	echo "  RETAIL  (optional) the release's zombie folder: also cmp with RETAIL/dlls/hl.dll and RETAIL/cl_dlls/client.dll" >&2
	exit 2
}

[ $# -ge 3 ] && [ $# -le 4 ] || release_usage
VERSION=$1
shift
# VERSION: the server's runtime, the client's runtime (empty: vc6.sh's default, the CD's), the
# client's link time, retail hl.dll's and client.dll's SHA-256
CCRT=
case "$VERSION" in
beta) CRT=native CTIME='2008-10-30 11:06:39'
	SH=cc5392d7f5b575965e1e53b69545d60361078a677bc634ec577eca5b9aab9011
	CH=03f074b91af4bcb7b03f446949eeac801b0580622df2eb4501a546916971d4cc ;;
1.0) CRT=wine CCRT=wine CTIME='2008-11-20 14:53:07'
	SH=5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1
	CH=31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7 ;;
1.01) CRT=wine CTIME='2008-11-22 11:43:50'
	SH=0b1cbc9788f513626b3e45c5e9ca1d1bf5148f77d90665b85b868919deb506d7
	CH=3eac040e7096ce7b1a51fc76c4b44e1fcbb36b38135e37fea8de4d547a1e6925 ;;
*) release_usage ;;
esac
release_init "$@"
release_need vc6

if [ "$WHAT" != client ]; then
	release_prefix
	mkdir -p "$OUT/root"
	ln -sfn "$OUT/root" "$OUT/wineprefix/dosdevices/e:"
	T=$OUT/root/SIERRA/SDKNew
	release_tree "$T"
	if ! env VC_WINEPREFIX="$OUT/wineprefix" VC6_CRT="$CRT" \
		python3 "$TOOLS/release/zombie-edition_server.py" "$VERSION" "$T/dlls/hl.dsp" "$T/dlls/Profilehl" "$OUT/root"; then
		echo "$0: server build failed; the logs are in $T/dlls/Profilehl" >&2
		exit 1
	fi
	release_report server "$T/dlls/Profilehl/hl.dll" "$SH" dlls/hl.dll
fi

if [ "$WHAT" != server ]; then
	O=$OUT/client
	rm -rf "$O"
	mkdir -p "$O"
	: > "$OUT/client.log"
	echo "client: full build, LINK at $CTIME UTC${CCRT:+ on Wine's builtin msvcrt}"
	release_run "$OUT/client.log" env ${CCRT:+VC6_CRT=$CCRT} \
		python3 "$TOOLS/build_dsp.py" "$SRC/cl_dll/cl_dll.dsp" "cl_dll - Win32 Release" "$O" \
		--name client --link-time "$CTIME" --full
	release_summary "$OUT/client.log"
	release_report client "$O/client.dll" "$CH" cl_dlls/client.dll
fi
exit $RC
