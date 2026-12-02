#!/usr/bin/env python3
"""inj.py ADDR STATE HOOK [N=20] [MAXF=200] [F3_xxx=val ...]
Injected capture for bublbob2: at hook PC HOOK (reached every frame, e.g.
01B6E0 enemy runner, 01BEAC enemy physics, 018D64 player control) call ADDR
with the game's registers, optionally overridden by F3_INJECT_REGS,
F3_INJECT_STACK (hex longs, "a|b" cycles per call), F3_INJECT_A0, F3_POKE32,
F3_POKE8, F3_POKEA0B/W, F3_NOIRQ ... (see scripts/lua/capture_fn.lua header).
Writes bublbob2/work/ram/fn_ADDR_* (replaces previous captures!) and appends
the recipe to bublbob2/work/inj_recipes.tsv when pairs>0."""
import os, sys, subprocess, re
if len(sys.argv) < 4: sys.exit(__doc__)
a, st, hook = sys.argv[1].upper(), sys.argv[2], sys.argv[3].upper()
env = dict(os.environ, CAP_FRAMEVAR='400130', INJ_STATE=st, INJ_HOOKS=hook, CAP_N='20', CAP_MAXF='200')
extra = []
for kv in sys.argv[4:]:
    k, v = kv.split('=', 1)
    if k in ('N', 'MAXF'): env['CAP_' + k] = v
    elif k.startswith('F3_') and k not in ('F3_GAME', 'F3_OUT'): env[k] = v; extra.append(kv)
    else: sys.exit('bad arg ' + kv)
out = subprocess.run(['scripts/inject_game.sh', 'bublbob2', a], env=env, capture_output=True, text=True).stdout.strip()
print(out)
m = re.search(r'pairs=(\d+)', out)
if m and int(m.group(1)) > 0:
    with open('bublbob2/work/inj_recipes.tsv', 'a') as f:
        f.write(f"{a}\t{st}\tinj:{hook}\tN={env['CAP_N']} MAXF={env['CAP_MAXF']} {' '.join(extra)}\n")
