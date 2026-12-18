#!/usr/bin/env python3
"""recheck.py ADDR... : check the existing translation kaiserkn/src/kk_ADDR.c
against the current capture kaiserkn/work/ram/fn_ADDR_*; prints per address
"RECHECK ADDR OK" (bit-exact, strong), "WEAK" (bit-exact but an empty function
also passes), "MISMATCH (n, n, n)" or "NOCAPTURE"."""
import os, sys, glob
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg
G = sg.Game("kaiserkn")
for A in (x.upper() for x in sys.argv[1:]):
    a = int(A, 16)
    if not glob.glob(f"kaiserkn/work/ram/fn_{A}_pairs.bin"):
        print(f"RECHECK {A} NOCAPTURE"); continue
    src = f"kaiserkn/src/kk_{A}.c"
    if not os.path.exists(src):  # sub-routine living in another file: use make test-kaiserkn
        print(f"RECHECK {A} NOFILE (check with make test-kaiserkn)"); continue
    res, _ = sg.build_run(G, a, src)
    if not (res and res[1] > 0 and res[0] == res[1]):
        print(f"RECHECK {A} MISMATCH {res}"); continue
    print(f"RECHECK {A} {'WEAK' if sg.null_passes(G, a) else 'OK'}")
