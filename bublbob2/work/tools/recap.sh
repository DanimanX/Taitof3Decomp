#!/usr/bin/env bash
# Recapture one lost bublbob2 capture (bublbob2/work/ram/fn_ADDR_*) from its
# recorded recipe: last inj: line in capture_recipes.tsv, else the last state
# with pairs>0 in capture_log*.tsv, else cap.py defaults. Prints "ADDR how result".
#   bublbob2/work/tools/recap.sh ADDR
set -uo pipefail
cd "$(dirname "$0")/../../.."
A=$1; W=bublbob2/work
[[ $A =~ ^[0-9A-F]{6}$ ]] || { echo "$A bad-addr"; exit 1; }
rec=$(awk -F'\t' -v a=$A '$1""==a""' $W/capture_recipes.tsv | tail -1)
if [[ $(cut -f3 <<<"$rec") == inj:* ]]; then
  st=$(cut -f2 <<<"$rec"); hook=$(cut -f3 <<<"$rec" | cut -d: -f2 | cut -d' ' -f1)
  args=$(cut -f3- <<<"$rec" | tr '\t' ' ' | cut -d' ' -f2-)
  # shellcheck disable=SC2086
  out=$(python3 $W/tools/inj.py $A "$st" $hook $args 2>&1 | tail -1); how="inj $st $hook"
else
  st=$(cat $W/capture_log*.tsv | awk -v a=$A '$1""==a"" && $3!="pairs=0" {s=$2} END{print s}')
  if [ -n "$st" ]; then out=$(python3 $W/tools/cap.py $A STATES="$st" 2>&1 | tail -1); how="cap $st"
  else out=$(python3 $W/tools/cap.py $A 2>&1 | tail -1); how="cap default"; fi
fi
echo "$A | $how | $out"
