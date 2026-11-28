#!/usr/bin/env bash
# Injected capture of one routine of a second game that gameplay never reached:
# <game> <addr>. At each hook PC in INJ_HOOKS (routines called once per frame,
# each on a different task stack) the routine is called with the registers the
# game has there (capture_fn.lua F3_INJECT). First hook that gives pairs wins.
# Prints "<addr> <hook> pairs=N" or "<addr> - pairs=0".
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
G=$1 A=$2
for h in ${INJ_HOOKS:-0105B8 0C00A2 0A485C 13807A 15655C 0B943C}; do
  rm -f $G/work/ram/fn_${A}_*
  r=$(F3_GAME=$G F3_FRAMEVAR=${CAP_FRAMEVAR:-400142} F3_GFX=1 F3_SPR=1 F3_DPRAM=1 F3_MAXFRAMES=${CAP_MAXF:-120} \
      F3_INJECT=$A F3_INJECT_AT=$h \
      timeout -s KILL 300 scripts/capture_fn.sh $A ret ${CAP_N:-20} $G/work/ram/fn_$A ${INJ_STATE:-P_play3500} 2>&1 | grep -oE "pairs=[0-9]+")
  n=${r#pairs=}
  if [ "${n:-0}" -gt 0 ]; then echo "$A inj:$h pairs=$n"; exit 0; fi
done
rm -f $G/work/ram/fn_${A}_*
echo "$A - pairs=0"
