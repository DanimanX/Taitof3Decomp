#!/usr/bin/env python3
"""cap.py ADDR [N=30] [MAXF=1500] [STATES="P_play2500 ..."] [F3_POKE32=..]
Normal (gameplay) capture of ADDR, trying the save states in order until one
gives pairs. States: P_play2500 P_play3500 P_play5000 P_play7000 A_attract1000
A_attract2400 A_attract4000 P_select V_vs3000 V_vs6000. Replaces kaiserkn/work/ram/fn_ADDR_*."""
import os, sys, subprocess
if len(sys.argv) < 2: sys.exit(__doc__)
env = dict(os.environ, CAP_FRAMEVAR='40810E')
for kv in sys.argv[2:]:
    k, v = kv.split('=', 1)
    if k in ('N', 'MAXF', 'STATES'): env['CAP_' + k] = v
    elif k.startswith('F3_'): env[k] = v
    else: sys.exit('bad arg ' + kv)
r = subprocess.run(['scripts/capture_game.sh', 'kaiserkn', sys.argv[1].upper()], env=env, capture_output=True, text=True).stdout.strip()
print(r)
