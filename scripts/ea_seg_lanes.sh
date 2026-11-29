# Segment lanes (multi-frame routines, see elvactr/work/SEGMENT_HOWTO.md).
# usage: scripts/ea_seg_lanes.sh <first-lane-number> <file with addrs>  (PER=10 routines per lane)
# Each lane runs ONE fresh agent session per routine (sequentially), so the context
# of earlier routines is not re-sent on every turn (input tokens dominate the cost).
# LANE=codex for codex, LANE=agy for agy (AGY_MODEL, default Claude Sonnet 5.5 (Medium)) instead of codewhale; MAXTRY attempts per routine (default 5).
cd /PROCESOS/Taitof3Decomp; L=($(cat $2)); n=$1; i=0; PER=${PER:-10}
mkdir -p build
while [ $((i*PER)) -lt ${#L[@]} ]; do grp="${L[@]:$((i*PER)):$PER}"
cat > build/lane_sg$n.sh <<EOF
cd /PROCESOS/Taitof3Decomp
for a in $grp; do
  [ -e elvactr/src/ea_\$a.c ] && continue
  [ "${LANE:-codewhale}" != codewhale ] || scripts/deepseek_offpeak_wait.sh
  python3 scripts/check_ea.py listing \$a > elvactr/work/drafts/\$a.prompt.md
  P="Translate one Taito F3 68020 routine of Elevator Action Returns (ADDR \$a) to register-faithful C. Work in /PROCESOS/Taitof3Decomp; write only elvactr/work/drafts/ea_\$a.c (no commits; elvactr/work/ram is a symlink, do not touch it).
This routine spans several frames (it yields to the kernel), so it must be captured and tested SEGMENT BY SEGMENT. Follow elvactr/work/SEGMENT_HOWTO.md exactly. Read elvactr/work/drafts/\$a.prompt.md (rules, disassembly, callees). You may write elvactr/work/ram/fn_\$a_* captures. Write elvactr/work/drafts/ea_\$a.c, then run:
  SEG=1 python3 scripts/check_ea.py check \$a elvactr/work/drafts/ea_\$a.c
It prints the first mismatches and 'RESULT \$a: (ok, total, undecompiled) BIT-EXACT|MISMATCH'. Fix and re-run, at most ${MAXTRY:-6} checks and 4 captures, then stop. Untranslated callees are static helpers in your file (no other non-static Ea_ symbol). Never read capture files to hardcode outputs. Last line: \$a BIT-EXACT|MISMATCH (ok/total)."
  echo "=== \$a \$(date +%T)"
  if [ "${LANE:-codewhale}" = agy ]; then timeout 1800 agy --model "${AGY_MODEL:-Claude Sonnet 5.5 (Medium)}" --sandbox -p "\$P" </dev/null
  elif [ "${LANE:-codewhale}" = codex ]; then codex exec -s workspace-write -m "${CODEX_MODEL:-gpt-6.2-sol}" -c model_reasoning_effort="${CODEX_EFFORT:-medium}" -C /PROCESOS/Taitof3Decomp "\$P" </dev/null
  else codewhale --profile ${CW_PROFILE:-lowthink} exec --auto --sandbox workspace-write "\$P" </dev/null; fi
done
EOF
nohup bash build/lane_sg$n.sh > elvactr/work/drafts/sg$n.log 2>&1 &
echo -n "sg$n $! "; n=$((n+1)); i=$((i+1)); done; echo
