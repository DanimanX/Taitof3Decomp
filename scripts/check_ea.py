#!/usr/bin/env python3
"""Check (and optionally accept) a hand/agent draft of one routine of a second game
(GAME=elvactr default, or GAME=bublbob2: prefix bb_/Bb_, GAME=gunlock: gl_/Gl_, GAME=kaiserkn: kk_/Kk_, GAME=pbobble3: pb_/Pb_).

  scripts/check_ea.py listing <ADDR>          print the disassembly + callee listings + Darius relative
  scripts/check_ea.py check <ADDR> <draft.c>  build against the capture, report bit-exact calls
  scripts/check_ea.py accept <ADDR> <draft.c> check, refuse if not 100% or if an empty function passes,
  scripts/check_ea.py accept-reviewed <ADDR> <draft.c>  same, for a weak capture whose C Claude checked by hand vs the ROM bytes,
                                              then install as <game>/src/ea_<ADDR>.c
The draft defines int Ea_<ADDR>(const f3mem_t *m, f3regs_t *r) and includes "ea_auto.h".
Same rules as scripts/strata_game.py (which this reuses).
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import strata_game as sg

cmd, a = sys.argv[1], int(sys.argv[2], 16)
G = sg.Game(os.environ.get("GAME", "elvactr"))
if cmd == "listing":
    print(sg.prompt(G, a))
    sys.exit(0)
src = sys.argv[3]
res, out = sg.build_run(G, a, src)
print(out[-int(os.environ.get("CHECK_TAIL", "700")):])
ok = bool(res and res[1] > 0 and res[0] == res[1])
print(f"RESULT {a:06X}: {res} {'BIT-EXACT' if ok else 'MISMATCH'}")
if cmd in ("accept", "accept-reviewed"):
    if not ok:
        sys.exit(1)
    if cmd == "accept-reviewed":
        # weak capture, but the translation was checked by hand against the ROM
        # bytes (rts / rte / bra-to-rts / constant loads): note it in the header
        txt = open(src).read()
        if "checked by hand against the ROM bytes" not in txt:
            open(src, "w").write(f"/* ROM 0x{a:06X}: weak capture (an empty function also passes); checked by hand against the ROM bytes. */\n" + txt)
    elif sg.null_passes(G, a):
        print("REFUSED: an empty function also passes this capture (weak capture)")
        sys.exit(2)
    sg.accept(G, a, src)
    print(f"ACCEPTED {G.g}/src/{G.p}_{a:06X}.c")
sys.exit(0 if ok else 1)
