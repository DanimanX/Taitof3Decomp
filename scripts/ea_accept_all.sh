#!/usr/bin/env bash
# Check every agent draft (elvactr/work/drafts/ea_*.c) that changed since its last check,
# install the bit-exact + strong ones, then run the suite and the coverage counter.
cd "$(dirname "$0")/.."
D=elvactr/work/drafts
for f in $D/ea_*.c; do a=$(basename $f .c); a=${a#ea_}
  [ -e elvactr/src/ea_$a.c ] && continue
  [ $f -nt $D/.checked_$a ] || continue
  SEG=0; grep -qx "$a" elvactr/work/seg_routines.txt 2>/dev/null && SEG=1
  SEG=$SEG python3 scripts/check_ea.py accept $a $f 2>&1 | grep -E "ACCEPTED|REFUSED" | sed "s/^/$a /"
  touch $D/.checked_$a
done | tee $D/accept_last.log | awk '{print $2}' | sort | uniq -c
make -s test-elvactr 2>&1 | tail -1
make -s coverage-elvactr | tail -1
