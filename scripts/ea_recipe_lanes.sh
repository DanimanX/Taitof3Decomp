#!/usr/bin/env bash
# codewhale lanes that write injection recipes for elvactr routines no gameplay
# state or plain injection could capture (or whose capture was weak).
# One fresh codewhale session per routine (input tokens dominate the cost).
# Usage: scripts/ea_recipe_lanes.sh <first-lane-number> <file with addrs> [per-lane]
# Output: elvactr/work/recipes/<ADDR>.env (env assignments for scripts/inject_game.sh)
# and a strong capture in elvactr/work/ram/fn_<ADDR>_*.
cd "$(dirname "$0")/.."
mkdir -p elvactr/work/recipes build
L=($(cat "$2")); n=$1; k=${3:-8}; i=0
while [ $((i*k)) -lt ${#L[@]} ]; do grp="${L[@]:$((i*k)):$k}"
cat > build/lane_rc$n.sh <<EOF
cd /PROCESOS/Taitof3Decomp
for a in $grp; do
  [ -e elvactr/src/ea_\$a.c ] && continue
  scripts/deepseek_offpeak_wait.sh
  python3 scripts/check_ea.py listing \$a > elvactr/work/drafts/\$a.prompt.md
  P="Goal: get a STRONG MAME capture for Elevator Action Returns routine \$a, which gameplay never reaches with useful inputs. Work in /PROCESOS/Taitof3Decomp (elvactr/work/ram is a symlink; do not commit; write only elvactr/work/recipes/ and elvactr/work/drafts/).
Tools:
- elvactr/work/drafts/\$a.prompt.md: disassembly of \$a and its callees.
- Callers: python3 -c 'import capstone' is available; disassemble the ROM elvactr/work/maincpu.bin (68020 big-endian) to find jsr/bsr to \$a and see how callers set registers / memory before the call.
- Injection: scripts/inject_game.sh elvactr \$a calls \$a once per frame from hook PCs (INJ_HOOKS, default 0105B8 0C00A2 0A485C 13807A 15655C 0B943C) in savestate INJ_STATE (P_play3500, A_attract1000, A_attract2400, A_attract4000, P_select, P_play2500/5000/7000/9000). Extra env read by scripts/lua/capture_fn.lua (read its header comments): F3_INJECT_REGS='D0=3,A0=41B000' (hex) sets registers on each injected call; F3_INJECT_STACK='v1,v2' pushes longs; F3_INJECT_A0=1 uses live object slots; F3_POKE32=addr=val,... pokes RAM; F3_INJECT_EXC=1 F3_INJECT_VEC=xx for exception handlers; F3_INJECT_ABORT=1 with F3_EXIT for code that never returns. Run e.g.  env INJ_STATE=P_play5000 F3_INJECT_REGS=D0=2,A0=41A000 CAP_MAXF=60 scripts/inject_game.sh elvactr \$a
- Strength check: write a draft elvactr/work/drafts/ea_\$a.c (translate the routine; conventions in the prompt file) and run python3 scripts/check_ea.py check \$a elvactr/work/drafts/ea_\$a.c. A capture is strong when a correct translation is BIT-EXACT and an empty function would not be (the inputs must make the routine actually do its work: take its branches, write memory).
Pick inputs that drive the routine down its real paths (from the callers), capture, translate, iterate (max ~6 captures). When done write elvactr/work/recipes/\$a.env with the exact env assignments (one line, e.g. INJ_STATE=P_play5000 INJ_HOOKS=0105B8 F3_INJECT_REGS=...). Last line: \$a RECIPE|NONE pairs=N BIT-EXACT|MISMATCH."
  echo "=== \$a \$(date +%T)"
  codewhale ${CW_PROFILE:+--profile $CW_PROFILE} exec --auto --sandbox workspace-write "\$P" </dev/null
done
EOF
nohup bash build/lane_rc$n.sh > elvactr/work/drafts/rc$n.log 2>&1 &
echo -n "rc$n $! "; n=$((n+1)); i=$((i+1)); done; echo
