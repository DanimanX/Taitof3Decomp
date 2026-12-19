#!/usr/bin/env bash
# deep.sh: later save states (other seeds, longer play), hit-survey the
# untranslated functions no survey saw yet (6000 frames), capall the hits,
# then inj_batch the untranslated ones that still lack a strong capture.
cd "$(dirname "$0")/../../.."; W=kaiserkn/work
mk() { F3_GAME=kaiserkn F3_SEED=$1 F3_2P=$2 F3_SAVEAT="$3" timeout 7200 scripts/mame_run.sh scripts/lua/play_states_kk.lua > /dev/null 2>&1; }
mk 11 0 "10000:P_s11_10000,16000:P_s11_16000,22000:P_s11_22000" &
mk 12 0 "12000:P_s12_12000,20000:P_s12_20000,28000:P_s12_28000" &
mk 13 1 "9000:V_s13_9000,15000:V_s13_15000" &
mk 14 0 "4500:P_s14_4500,8000:P_s14_8000" &
wait
echo "$(date +%H:%M) states: $(ls states/kaiserkn | wc -l)"
python3 - <<'PY'
import sys, glob; sys.argv=['x']; sys.path.insert(0,'scripts')
import strata_game as sg
G=sg.Game('kaiserkn'); seen=set()
for p in glob.glob('kaiserkn/work/survey/hit_*.tsv'):
    seen |= {l.split('\t')[0] for l in open(p)}
L=['%06X'%a for a in sorted(G.funcs) if not G.done(a) and '%06X'%a not in seen]
open('kaiserkn/work/survey/unhit.txt','w').write('\n'.join(L)+'\n'); print(len(L),'unhit untranslated')
PY
run() { F3_GAME=kaiserkn F3_LIST=kaiserkn/work/survey/unhit.txt F3_OUT=kaiserkn/work/survey/hit_$1.tsv F3_FRAMES=6000 F3_INPUT=fire \
        timeout 3600 scripts/mame_run.sh scripts/lua/hit_survey.lua -state $1 -debug -debugger none > /dev/null 2>&1; }
export -f run
ls states/kaiserkn | sed 's/\.sta$//' | grep '_s1[1-4]_' | xargs -P 4 -I{} bash -c 'run {}'
echo "$(date +%H:%M) new hits: $(cat $W/survey/hit_*_s1[1-4]_*.tsv | cut -f1 | sort -u | wc -l)"
python3 $W/tools/capall.py 4 | tail -1
python3 - <<'PY'
import sys; sys.argv=['x']; sys.path.insert(0,'scripts')
import strata_game as sg
G=sg.Game('kaiserkn')
L=sorted((G.funcs[a],a) for a in G.funcs if not G.done(a) and 16<=G.funcs[a]<=3000 and (G.npairs(a)<3 or sg.null_passes(G,a)))
open('kaiserkn/work/inj_todo2.txt','w').write(''.join('%06X\n'%a for _,a in L)); print(len(L),'to inject')
PY
python3 $W/tools/inj_batch.py $W/inj_todo2.txt 4 > $W/inj_batch2.out 2>&1
echo "$(date +%H:%M) inj2: $(grep -c strong $W/inj_batch2.out) strong"
