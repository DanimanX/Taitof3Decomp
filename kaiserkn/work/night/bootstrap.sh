#!/usr/bin/env bash
# bootstrap.sh: after the four traces, run Ghidra (seeded) -> functions.tsv,
# hit-survey every save state (4 at a time), then capall.py.
cd "$(dirname "$0")/../../.."; W=kaiserkn/work
for r in r1 r2 r3 r4; do until [ -s $W/trace_$r.pcs ]; do sleep 60; done; done
echo "$(date +%H:%M) traces done"
JAVA_HOME=~/opt/jdk-21 PYGHIDRA_PY=~/.config/ghidra/ghidra_12.1.4_PUBLIC/venv/bin/python \
  SEED="$W/trace_r1 $W/trace_r2 $W/trace_r3 $W/trace_r4" scripts/ghidra/bootstrap_game.sh kaiserkn > $W/ghidra_bootstrap.log 2>&1
echo "$(date +%H:%M) ghidra rc=$? functions=$(wc -l < $W/functions.tsv)"
cut -f1 $W/functions.tsv | grep -E '^[0-9A-F]{6}$' > $W/survey/all.txt
run() { F3_GAME=kaiserkn F3_LIST=kaiserkn/work/survey/all.txt F3_OUT=kaiserkn/work/survey/hit_$1.tsv F3_FRAMES=2000 F3_INPUT=fire \
        timeout 2400 scripts/mame_run.sh scripts/lua/hit_survey.lua -state $1 -debug -debugger none > /dev/null 2>&1; }
export -f run
ls states/kaiserkn | sed 's/\.sta$//' | xargs -P 4 -I{} bash -c 'run {}'
echo "$(date +%H:%M) surveys: $(cat $W/survey/hit_*.tsv | cut -f1 | sort -u | wc -l) functions hit"
python3 $W/tools/capall.py 5 | tail -2
echo "$(date +%H:%M) capall: $(grep -c 'pairs=[1-9]' $W/capture_log.tsv) captured"
