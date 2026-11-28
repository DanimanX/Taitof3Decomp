# usage: scripts/ea_lanes.sh <first-lane-number> <file with addrs>  (10 per lane)
cd /PROCESOS/Taitof3Decomp; L=($(cat $2)); n=$1; i=0
while [ $((i*10)) -lt ${#L[@]} ]; do grp="${L[@]:$((i*10)):10}"
for a in $grp; do python3 scripts/check_ea.py listing $a > elvactr/work/drafts/$a.prompt.md; done
P="You translate Taito F3 68020 routines of Elevator Action Returns to register-faithful C. Work in /PROCESOS/Taitof3Decomp (elvactr/work/ram is a symlink; do not touch it, do not commit, do not edit anything outside elvactr/work/drafts/).
Routines, one at a time: $grp
For each ADDR: read elvactr/work/drafts/ADDR.prompt.md (full instructions, disassembly, callees, captured registers, conventions). Write the C to elvactr/work/drafts/ea_ADDR.c, then run:
  python3 scripts/check_ea.py check ADDR elvactr/work/drafts/ea_ADDR.c
It builds the draft against MAME captures and prints 'RESULT ADDR: (ok, total, undecompiled) BIT-EXACT|MISMATCH' plus the mismatch dump. Iterate until BIT-EXACT, max ~8 attempts per routine, then move on. Callees not yet translated must be static helpers inside your file (static names only, never a non-static Ea_ symbol other than Ea_ADDR). Reference conventions: src/auto/fn_call_frames.h, elvactr/src/ea_*.c (verified examples). Do not read capture files to hardcode outputs. At the end print one line per routine: ADDR BIT-EXACT|MISMATCH (ok/total)."
if [ "${LANE:-codewhale}" = codex ]; then nohup codex exec -s workspace-write -m "${CODEX_MODEL:-gpt-6.2-sol}" -c model_reasoning_effort="${CODEX_EFFORT:-medium}" -C /PROCESOS/Taitof3Decomp "$P" </dev/null > elvactr/work/drafts/cw$n.log 2>&1 &
else nohup codewhale exec --auto --sandbox workspace-write "$P" </dev/null > elvactr/work/drafts/cw$n.log 2>&1 &
fi
echo -n "cw$n $! "; n=$((n+1)); i=$((i+1)); done; echo
