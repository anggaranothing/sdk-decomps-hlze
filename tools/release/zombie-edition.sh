#!/bin/sh
# Build Half-Life: Zombie Edition's DLLs (open beta, October 2008) the way the
# retail files were built.
#
#   VC_TOOLCHAINS=/path/to/toolchains tools/release/zombie-edition.sh SRC OUT [server|client|both]
#
# SRC: a checkout of branch hlze_beta. OUT: a build folder.
# Compiler: Visual C++ 6.0 Professional as on the CD (tree vc6), its LINK
# running on the CD's MSVCRT.DLL (vc6.sh's default).
#
# Server (hl.dll): not yet identical to retail (code layout and three
# functions; docs/zombie-edition.md). The build environment is reproduced:
#  - the source tree at retail's PDB path, E:\SIERRA\SDKNew (the CodeView
#    record names ...\dlls\Profilehl\hl.pdb, the Profile configuration): a
#    symlink tree in OUT/root, which is drive E: of a copy of the Wine prefix
#    in OUT/wineprefix;
#  - a full build into dlls\Profilehl, deleted first, whose link creates the
#    PDB at 2008-03-29 12:09:03 UTC (its signature), then 1037 relinks at
#    retail's link time, 2008-10-31 16:50:22 UTC, for the PDB's age 1038
#    (zombie-edition_server.py has the details). The relinks take a while.
# Client (client.dll): not yet identical to retail (code layout). No debug
# directory, so only the link time matters, 2008-10-30 11:06:39 UTC. A full
# build of the Release configuration into OUT/client in the toolchain's own
# Wine prefix.
set -eu
TOOLS=$(cd "$(dirname "$0")/.." && pwd)
. "$TOOLS/release/common.sh"
release_init "$@"
release_need vc6

if [ "$WHAT" != client ]; then
	release_prefix
	mkdir -p "$OUT/root"
	ln -sfn "$OUT/root" "$OUT/wineprefix/dosdevices/e:"
	T=$OUT/root/SIERRA/SDKNew
	release_tree "$T"
	if ! env VC_WINEPREFIX="$OUT/wineprefix" \
		python3 "$TOOLS/release/zombie-edition_server.py" "$T/dlls/hl.dsp" "$T/dlls/Profilehl" "$OUT/root"; then
		echo "$0: server build failed; the logs are in $T/dlls/Profilehl" >&2
		exit 1
	fi
	release_report server "$T/dlls/Profilehl/hl.dll" \
		cc5392d7f5b575965e1e53b69545d60361078a677bc634ec577eca5b9aab9011 dlls/hl.dll
fi

if [ "$WHAT" != server ]; then
	O=$OUT/client
	rm -rf "$O"
	mkdir -p "$O"
	: > "$OUT/client.log"
	echo "client: full build, LINK at 2008-10-30 11:06:39 UTC"
	release_run "$OUT/client.log" \
		python3 "$TOOLS/build_dsp.py" "$SRC/cl_dll/cl_dll.dsp" "cl_dll - Win32 Release" "$O" \
		--name client --link-time '2008-10-30 11:06:39' --full
	release_summary "$OUT/client.log"
	release_report client "$O/client.dll" \
		03f074b91af4bcb7b03f446949eeac801b0580622df2eb4501a546916971d4cc cl_dlls/client.dll
fi
exit $RC
