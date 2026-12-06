#!/usr/bin/env python3
"""chk.py check|listing ADDR [draft.c]: GAME=bublbob2 scripts/check_ea.py, never accept.
chk.py weak ADDR: prints WEAK if a do-nothing function also passes the current
capture bublbob2/work/ram/fn_ADDR_* (then the capture needs better inputs), else STRONG."""
import os, sys, subprocess
if len(sys.argv) < 3 or sys.argv[1] not in ('check', 'listing', 'weak'):
    sys.exit('usage: chk.py check|listing|weak ADDR [draft.c]')
if sys.argv[1] == 'weak':
    os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
    sys.path.insert(0, "scripts")
    import strata_game as sg
    print(f"{sys.argv[2].upper()} {'WEAK' if sg.null_passes(sg.Game('bublbob2'), int(sys.argv[2], 16)) else 'STRONG'}")
    sys.exit(0)
env = dict(os.environ, GAME='bublbob2')
sys.exit(subprocess.call([sys.executable, 'scripts/check_ea.py'] + sys.argv[1:], env=env))
