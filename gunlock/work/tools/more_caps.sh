#!/usr/bin/env bash
# more_caps.sh UNHIT_LIST STATE...: wait for the states, survey the functions
# no hit survey saw yet in each (4 at a time), then capall.py the new hits.
cd "$(dirname "$0")/../../.."; L=$1; shift
for st in "$@"; do until [ -s states/gunlock/$st.sta ]; do sleep 30; done; done
sleep 60   # last save fully written
run() { F3_GAME=gunlock F3_LIST=$L F3_OUT=gunlock/work/survey/hit_$1.tsv F3_FRAMES=2000 F3_INPUT=fire \
        timeout 2400 scripts/mame_run.sh scripts/lua/hit_survey.lua -state $1 -debug -debugger none > /dev/null 2>&1; }
export -f run; export L
printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'run {}'
echo "surveys done: $(cat $(printf 'gunlock/work/survey/hit_%s.tsv ' "$@") 2>/dev/null | cut -f1 | sort -u | wc -l) new functions hit"
python3 gunlock/work/tools/capall.py 5
