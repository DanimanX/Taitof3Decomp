#!/usr/bin/env bash
# codewhale lanes that write injection recipes for elvactr routines no gameplay
# state or plain injection could capture (or whose capture was weak).
# Usage: scripts/ea_recipe_lanes.sh <first-lane-number> <file with addrs> [per-lane]
# Output: elvactr/work/recipes/<ADDR>.env (env assignments for scripts/inject_game.sh)
# and a strong capture in elvactr/work/ram/fn_<ADDR>_*.
cd "$(dirname "$0")/.."
mkdir -p elvactr/work/recipes
L=($(cat "$2")); n=$1; k=${3:-8}; i=0
while [ $((i*k)) -lt ${#L[@]} ]; do grp="${L[@]:$((i*k)):$k}"
for a in $grp; do python3 scripts/check_ea.py listing $a > elvactr/work/drafts/$a.prompt.md; done
P="Goal: get a STRONG MAME capture for Elevator Action Returns routines that gameplay never reaches with useful inputs. Work in /PROCESOS/Taitof3Decomp (elvactr/work/ram is a symlink; do not commit; write only elvactr/work/recipes/ and elvactr/work/drafts/).
Routines: $grp
Tools:
- elvactr/work/drafts/ADDR.prompt.md: disassembly of ADDR and its callees.
- Callers: python3 -c \"import capstone\" is available; disassemble the ROM elvactr/work/maincpu.bin (68020 big-endian) to find jsr/bsr to ADDR and see how callers set registers / memory before the call.
- Injection: scripts/inject_game.sh elvactr ADDR calls ADDR once per frame from hook PCs (INJ_HOOKS, default 0105B8 0C00A2 0A485C 13807A 15655C 0B943C) in savestate INJ_STATE (P_play3500, A_attract1000, A_attract2400, A_attract4000, P_select, P_play2500/5000/7000/9000). Extra env read by scripts/lua/capture_fn.lua (read its header comments): F3_INJECT_REGS=\"D0=3,A0=41B000\" (hex) sets registers on each injected call; F3_INJECT_STACK=\"v1,v2\" pushes longs; F3_INJECT_A0=1 uses live object slots; F3_POKE32=addr=val,... pokes RAM; F3_INJECT_EXC=1 F3_INJECT_VEC=xx for exception handlers; F3_INJECT_ABORT=1 with F3_EXIT for code that never returns. Run e.g.  env INJ_STATE=P_play5000 F3_INJECT_REGS=D0=2,A0=41A000 CAP_MAXF=60 scripts/inject_game.sh elvactr ADDR
- Strength check: write a draft elvactr/work/drafts/ea_ADDR.c (translate the routine; conventions in the prompt file) and run python3 scripts/check_ea.py check ADDR elvactr/work/drafts/ea_ADDR.c. A capture is strong when a correct translation is BIT-EXACT and an empty function would not be (the inputs must make the routine actually do its work: take its branches, write memory).
For each routine: pick inputs that drive the routine down its real paths (from the callers), capture, translate, iterate (max ~8 captures per routine). When done write elvactr/work/recipes/ADDR.env with the exact env assignments (one line, e.g. INJ_STATE=P_play5000 INJ_HOOKS=0105B8 F3_INJECT_REGS=...). At the end print one line per routine: ADDR RECIPE|NONE pairs=N BIT-EXACT|MISMATCH."
nohup codewhale exec --auto --sandbox workspace-write "$P" </dev/null > elvactr/work/drafts/rc$n.log 2>&1 &
echo -n "rc$n $! "; n=$((n+1)); i=$((i+1)); done; echo
