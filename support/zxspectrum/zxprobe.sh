#!/usr/bin/env bash
# zxprobe.sh OUTDIR STEPS -- support/zxspectrum/zxprobe (the FujiNet Go
# Spectrum desktop's core and its in-process FujiNet) against a private Texas
# Hold'em server in a network namespace: never the production server, which
# isn't even reachable from it.
# Env:
#   TAP     the tape (default build/zxspectrum/texas-rig.tap: make zxspectrum-rig),
#           its .map beside it; it has to be built for http://127.0.0.1:8099/
#   NAME    the player's name (default Zed; "-": none, so the game asks)
#   NETNS   0: no namespace and no server (the quit scenario: Q in an empty
#           table list reads the lobby from irata)
#   TMO     seconds before the probe is stopped (default 900)
#   SERVER  the server's source (default ~/Workspace/servers/fujinet-game-system/
#           texasholdem/server)
#   MODEL   the machine (48k 128k plus2 plus2a plus3; default the session's, 48k)
#   FNLIB   libfujinet (default the desktop's tools/fujinet/work/out/libfujinet.so)
# Pictures are written as NAME.png.
set -euo pipefail
HERE=$(cd "$(dirname "$0")/../.." && pwd)
OUT=$(realpath -m "$1")
STEPS=$(realpath -m "$2")
TAP=$(realpath -m "${TAP:-$HERE/build/zxspectrum/texas-rig.tap}")
MAP=${TAP%.tap}.map
FNLIB=$(realpath -m "${FNLIB:-$HOME/Workspace/fujinet-go-spectrum-desktop/tools/fujinet/work/out/libfujinet.so}")
SERVER=${SERVER:-$HOME/Workspace/servers/fujinet-game-system/texasholdem/server}
[ -f "$TAP" ] && [ -f "$MAP" ] && [ -f "$STEPS" ] && [ -f "$FNLIB" ] || {
    echo "zxprobe.sh: need $TAP, $MAP, $STEPS, $FNLIB" >&2; exit 2; }
# The tape has to talk to this rig's server, never the live one
grep -aq "http://127.0.0.1:8099/" "$TAP" || {
    echo "zxprobe.sh: $TAP is not built for http://127.0.0.1:8099/ (make zxspectrum-rig)" >&2; exit 2; }
[ -x "$HERE/build/zxspectrum/zxprobe" ] || "$HERE/support/zxspectrum/build.sh"
rm -rf "$OUT"; mkdir -p "$OUT"
cp "$TAP" "$OUT/texas.tap"
cp "$MAP" "$OUT/texas.map"
TAP=$OUT/texas.tap MAP=$OUT/texas.map
( cd "$SERVER" && go build -o "$OUT/thserver" . )
export MODEL="${MODEL:-}" OUT TAP MAP STEPS FNLIB HERE TMO="${TMO:-900}" NAME="${NAME:-Zed}"
export FONT="$HERE/support/zxspectrum/font.bin"
inner='
    [ "${NETNS:-1}" = 0 ] || ip link set lo up
    if [ "${NETNS:-1}" != 0 ]; then
        ( cd "$OUT" && PORT=8099 exec ./thserver -disable-lobby ) > "$OUT/server.log" 2>&1 &
        trap "kill -9 \$(jobs -p) 2>/dev/null; true" EXIT
        for i in $(seq 80); do ss -ltn | grep -q ":8099 " && break; sleep 0.25; done
    fi
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout -s KILL "$TMO" \
        "$HERE/build/zxspectrum/zxprobe" "$OUT" "$MAP" "$TAP" "$FNLIB" "$STEPS" \
        > "$OUT/stdout.txt" 2>&1 || true
'
if [ "${NETNS:-1}" = 0 ]; then
    NETNS=0 bash -c "$inner"
else
    unshare -rn bash -c "$inner"
fi
for f in "$OUT"/*.ppm; do
    [ -e "$f" ] || continue
    magick "$f" "${f%.ppm}.png" && rm -f "$f"
done
tail -n 3 "$OUT/probe.txt"
