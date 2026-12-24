#!/bin/bash
# gap_commit.sh [once]: every 20 min full test + validated coverage (exec_cov.py); PASS -> commit + push, FAIL -> print the failures and exit 1.
# Stop: touch kaiserkn/work/night/GAP_STOP
cd "$(dirname "$0")/../../.." || exit 1
N=kaiserkn/work/night
one() {
  git status --short kaiserkn/src | grep -q . || { echo "$(date +%H:%M) nothing new"; return 0; }
  python3 kaiserkn/work/tools/exec_cov.py > $N/.gaptest 2>&1 || { echo "$(date +%H:%M) FULL TEST FAILS, not committed:"; tail -15 $N/.gaptest; return 1; }
  python3 kaiserkn/work/tools/real_cov.py > /dev/null
  make -s coverage-kaiserkn 2>&1 | grep -q 'decompiled 100.0%.*verified 100.0%' || { echo "$(date +%H:%M) README below 100%: a 'ROM 0x' label was lost, not committed"; return 1; }
  local p; p=$(grep '^validated' $N/.gaptest | grep -o '= [0-9.]*%' | tr -d '= ')
  git add README.md kaiserkn/docs kaiserkn/src kaiserkn/tests kaiserkn/work/{gap_map,gap_recipes,real_gaps,exec_gaps,gcov_exec,seg_map,not_code,functions,extra_code,holes_data,false_decode}.tsv kaiserkn/work/tools/{gap,exec_cov,real_cov,outside,left,magic,islands,overlap,holes,rom_cov}.py kaiserkn/work/GAP_BRIEF.md kaiserkn/work/tools/rom_run.c kaiserkn/work/tools/ydet $N/gap_commit.sh
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch commit -qm "kaiserkn: validated instructions $p of all known code (run by a passing bit-exact capture)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" || return 1
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch pull -q --rebase --autostash 2>/dev/null
  git push -q "https://$(cat ~/.token)@github.com/DanimanX/Taitof3Decomp.git" HEAD:main 2>&1 | sed 's#https://[^@]*@#https://#g'
  echo "$(date +%H:%M) committed $p"
}
while [ ! -f $N/GAP_STOP ]; do
  ( flock 8; one ) 8>$N/.vlock || exit 1
  [ "$1" = once ] && exit 0
  sleep ${GAP_SLEEP:-1200}
done
