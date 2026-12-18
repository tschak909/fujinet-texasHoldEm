# Texas Hold'em on the ZX Spectrum

`src/zxspectrum` is the client for a ZX Spectrum (48K or more: 48K, 128K, +2, +2A, +3) with
the FujiNet card. It is fujinet-5cardstud's ZX Spectrum client with the Hold'em table. It
draws on the Spectrum's own bitmap and attributes: green felt, a black status panel, and
cards drawn as cards, 16x24 pixels, the red suits red and the black black, the court cards
with little figures. Two hole cards a seat, the board of five in the middle with the street
above it and the pot below. Dealt cards fly from the pot. Sound is the beeper.

    make FUJINET_LIB=<fujinet-lib with the zxspectrum target> PLATFORMS=zxspectrum zxspectrum
                            r2r/zxspectrum/texas.tap: put it in slot 1 and boot it from CONFIG
    make FUJINET_LIB=... zxspectrum-rig      build/zxspectrum/texas-rig.tap, for the private server below

fujinet-lib has the zxspectrum target on main from 9da0f05, in no release yet: point
`FUJINET_LIB` at a checkout of it built with `make zxspectrum/r2r`. The tape is a BASIC
loader and the program at 32768 (code to about E7C7h, variables to about F04Bh, the stack
from FF58h down). The FujiNet Go Spectrum desktop boots it from CONFIG's slot 1; the card's
own firmware boots 16K cartridges only until it learns tapes.

Keys: CAPS SHIFT 5-8 (or 5-8 alone) for the arrows, ENTER or SPACE to choose, BREAK
(or EDIT) for the menu, DELETE in the name. A Kempston joystick works too. The menu's C
turns the felt blue and back; the choice is saved with the other settings. Q in the table
list boots the game lobby (`/zx-spectrum/lobby.rom` from the host slot that has
apps.irata.online, as CONFIG's L does); with no such slot, or no answer, the card resets
into CONFIG.

## The pictures

`mkart.py` draws them from text: the ranks, suits, figures, backs, caps, chip and frames,
written to `src/zxspectrum/art.c` and `art.h`, and `font.bin`. The font is the Namco
arcade font of the Adam, MSX and ColecoVision clients, with lower case drawn for it.

    support/zxspectrum/mkart.py [--preview build/zxspectrum/preview.png]

## The rig

The rig runs the tape on the FujiNet Go Spectrum desktop's core (FUSE, the card's own
firmware and the in-process FujiNet, in real time), never against the live server: a
private Texas Hold'em server runs in a network namespace with the probe.

    (cd ~/Workspace/fujinet-go-spectrum-desktop && cmake --build build-tests --target zx_headless)
    support/zxspectrum/build.sh                     build/zxspectrum/zxprobe
    make FUJINET_LIB=... zxspectrum-rig
    support/zxspectrum/zxprobe.sh OUT support/zxspectrum/steps/SCENARIO.steps

`zxprobe.sh` builds the server (`SERVER`, default
`~/Workspace/servers/fujinet-game-system/texasholdem/server`), runs it on port 8099 in
`unshare -rn`, and refuses a tape that isn't built for `http://127.0.0.1:8099/`. `OUT` gets
`probe.txt` (the log, PASS or FAIL last), `server.log` and the pictures as PNG. Env:
`MODEL` (48k 128k plus2 plus2a plus3), `NAME` (`-` for none), `TMO`, `NETNS=0` (no
namespace and no server: the quit scenario).

    steps/tables       CONFIG boots the tape: the welcome and the table list
    steps/name         NAME=-: typing, DELETE; Q back to CONFIG (no lobby host reachable)
    steps/joystick     the Kempston: down the list, fire to join
    steps/leave        the menu's Q: leave the table
    steps/play         dev7 (8 seats): fold our first hand, then two more
    steps/checkpoint   pictures of every street, the menu, the help, the blue felt;
                       the cursor's answer to a key (KEYTIME), a redraw's length (SETTLE)
    steps/model        MODEL=...: a hand on that model
    steps/quit         NETNS=0: Q in the table list boots the lobby from irata

The server's dev tables (dev1-dev7, 1-7 bots) are not in the list: the steps point
`serverEndpoint` at `tables?dev=1` for one refresh (`poke`), then back, and join dev7, the
first one. The steps' verbs are listed at the top of `zxprobe.c`.

## Playing it

In the FujiNet Go Spectrum desktop, put `r2r/zxspectrum/texas.tap` on its SD, mount it in
CONFIG's slot 1 and boot it (BREAK). It plays on the production server.
