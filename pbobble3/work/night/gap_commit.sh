#!/bin/bash
# gap_commit.sh [once]: every 20 min full test + validated coverage (exec_cov.py); PASS -> commit + push, FAIL -> print the failures and exit 1.
# Stop: touch pbobble3/work/night/GAP_STOP
cd "$(dirname "$0")/../../.." || exit 1
N=pbobble3/work/night
one() {
  git status --short pbobble3/src | grep -q . || { echo "$(date +%H:%M) nothing new"; return 0; }
  python3 pbobble3/work/tools/exec_cov.py > $N/.gaptest 2>&1 || { echo "$(date +%H:%M) FULL TEST FAILS, not committed:"; tail -15 $N/.gaptest; return 1; }
  python3 pbobble3/work/tools/real_cov.py > /dev/null
  make -s coverage-pbobble3 2>&1 | grep -q 'decompiled 100.0%' || { echo "$(date +%H:%M) README below 100%: a 'ROM 0x' label was lost, not committed"; return 1; }
  local p; p=$(grep '^validated' $N/.gaptest | grep -o '= [0-9.]*%' | tr -d '= ')
  git add README.md pbobble3/docs pbobble3/src pbobble3/tests; for x in gap_map.tsv gap_recipes.tsv real_gaps.tsv exec_gaps.tsv gcov_exec.tsv seg_map.tsv not_code.tsv functions.tsv extra_code.tsv agy_settings.json GAP_BRIEF.md tools/gap.py tools/exec_cov.py tools/outside.py tools/wide.py night/gapnight.sh night/pick.py night/gap_commit.sh; do [ -f pbobble3/work/$x ] && git add -f pbobble3/work/$x; done
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch commit -qm "pbobble3: validated instructions $p (run by a passing bit-exact capture)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" || return 1
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch pull -q --rebase --autostash 2>/dev/null
   local ap; ap=$(mktemp); printf '#!/bin/sh\ncase "$1" in *Username*) echo DanimanX;; *) cat ~/.token;; esac\n' > $ap; chmod +x $ap; GIT_ASKPASS=$ap git push -q origin main 2>&1; rm -f $ap
  echo "$(date +%H:%M) committed $p"
}
while [ ! -f $N/GAP_STOP ]; do
  ( flock 8; one ) 8>$N/.vlock || exit 1
  [ "$1" = once ] && exit 0
  sleep ${GAP_SLEEP:-2400}
done
