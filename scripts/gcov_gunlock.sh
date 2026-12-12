#!/usr/bin/env bash
# gcov credit for gunlock: build test_gunlock instrumented (same sources and
# defines as the Makefile target), run it (must PASS) and write
# gunlock/work/gcov_exec.tsv: routines whose C ran inside the passing suite,
# static helpers included (scripts/gcov_exec.py reads the ROM 0x... comments).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
B=build/gcov_gl; rm -rf $B; mkdir -p $B/j
# Strict credit: leave out test entries with "undecompiled" pairs (the C
# returned -1, so that call was never compared); helpers that ran only there
# would otherwise be credited. Those entries keep their own fn_auto.inc credit.
make -s build/test_gunlock
timeout 3600 ./build/test_gunlock 2>&1 | grep -v '^f3mem' > $B/plain.log
grep -q 'fn: PASS' $B/plain.log || { echo "test_gunlock failed"; exit 1; }
grep -E '\([1-9][0-9]* undecompiled' $B/plain.log | sed -E 's/^fn: (.*[^ ]) +[0-9]+\/ *[0-9]+ calls.*/"\1"/' > $B/skip.txt
grep -vFf $B/skip.txt gunlock/tests/fn_auto.inc > $B/fn_auto.inc || true
echo "gcov: $(wc -l < $B/skip.txt) entries with undecompiled pairs left out"
gcc -std=c11 -O1 --coverage -w -Wno-type-limits -Wno-unused-function -iquote src/auto \
  -DCMP_STACK -DGAME_INC="\"$ROOT/$B/fn_auto.inc\"" -DGAME_HDR='"../gunlock/src/gl_auto.h"' \
  -DGAME_ROM='"gunlock/work/maincpu.bin"' -o $B/test_gunlock.cov \
  tests/test_fn.c gunlock/src/*.c build/libf3.a
timeout 3600 ./$B/test_gunlock.cov 2>&1 | grep -v '^f3mem' | tail -1 | grep -q PASS || { echo "test_gunlock.cov failed"; exit 1; }
(cd $B/j && ls ../*.gcda | xargs -P "$(nproc)" -n 40 gcov --json-format -o .. >/dev/null 2>&1)
python3 scripts/gcov_exec.py $B/j gunlock/work/gcov_exec.tsv
