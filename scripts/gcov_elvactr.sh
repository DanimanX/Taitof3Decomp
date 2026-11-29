#!/usr/bin/env bash
# gcov credit for elvactr: build test_elvactr instrumented (same sources and
# defines as the Makefile target), run it (must PASS) and write
# elvactr/work/gcov_exec.tsv: routines whose C ran inside the passing suite,
# static helpers included (scripts/gcov_exec.py reads the ROM 0x... comments).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
B=build/gcov_ea; rm -rf $B; mkdir -p $B/j
gcc -std=c11 -O1 --coverage -w -iquote src/auto \
  -DGAME_INC='"../elvactr/tests/fn_auto.inc"' -DGAME_HDR='"../elvactr/src/ea_auto.h"' \
  -DGAME_ROM='"elvactr/work/maincpu.bin"' -o $B/test_elvactr.cov \
  tests/test_fn.c elvactr/src/ea_*.c build/libf3.a
timeout 3600 ./$B/test_elvactr.cov 2>&1 | grep -v '^f3mem' | tail -1 | grep -q PASS || { echo "test_elvactr.cov failed"; exit 1; }
(cd $B/j && ls ../*.gcda | xargs -P "$(nproc)" -n 40 gcov --json-format -o .. >/dev/null 2>&1)
python3 scripts/gcov_exec.py $B/j elvactr/work/gcov_exec.tsv
