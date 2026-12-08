#!/bin/bash
# Colab lane: drafts gunlock routines with the vLLM model behind scripts/colab_vllm.sh
# (tunnel on 127.0.0.1:$PORT). Bit-exact drafts go to the S1 draft dir, where
# night.sh's Strata lane verifies, runs the full test and commits them.
# Usage: setsid nohup gunlock/work/night/colab_lane.sh [workers] &   (stop: touch colab_STOP)
cd "$(dirname "$0")/../../.." || exit 1
N=gunlock/work/night; W=${1:-6}; PORT=${COLAB_PORT:-8081}; OUT=gunlock/work/drafts/night/S1
say() { echo "$(date '+%m-%d %H:%M') $*" >> $N/colab.log; }
annotated() { cat gunlock/src/*.c 2>/dev/null | grep -o 'ROM 0x[0-9A-F]\{6\}' | cut -c7- | sort -u; }
take() { # n addresses: Strata's failures first, then the queue head; never one Colab already failed
  ( flock 9
    annotated > $N/.annK
    { grep -xFf $N/strata_left.txt $N/queue.txt 2>/dev/null; cat $N/queue.txt; } | awk '!s[$0]++' \
      | grep -vxFf $N/.annK | grep -vxFf <(cat $N/colab_left.txt 2>/dev/null; echo none) | head -n "$1" > $N/.pickK
    cat $N/.pickK; grep -vxFf <(cat $N/.pickK; echo none) $N/queue.txt > $N/.q5; mv $N/.q5 $N/queue.txt
  ) 9>$N/.qlock
}
up() { curl -s -m 20 http://127.0.0.1:$PORT/v1/models | grep -q '"id"'; }
worker() {
  local d=gunlock/work/drafts/night/K$1 chunk a; mkdir -p $d
  while [ ! -f $N/colab_STOP ]; do
    up || { sleep 60; up || { say "K$1: server down, leaving"; return; }; }
    chunk=$(take 3 | tr '\n' ' ')
    [ -z "${chunk// }" ] && { sleep 300; continue; }
    say "K$1: $chunk"
    DRAFT_DIR=$d STRATA_URL=http://127.0.0.1:$PORT STRATA_ALIAS=${COLAB_ALIAS:-qwen3.6-27b} STRATA_MAXTOK=0 STRATA_NOEFFORT=1 \
      timeout 10800 python3 scripts/strata_game.py --game gunlock --max-size 2500 --min-pairs 3 $chunk >> $N/logs/K$1.log 2>&1
    for a in $chunk; do
      if [ -f $d/gl_$a.c ]; then mv $d/gl_$a.c $OUT/; say "K$1: drafted $a"
      elif up; then echo $a >> $N/colab_left.txt; ( flock 9; echo $a >> $N/queue.txt ) 9>$N/.qlock   # a real failure
      else ( flock 9; { echo $a; cat $N/queue.txt; } > $N/.q6; mv $N/.q6 $N/queue.txt ) 9>$N/.qlock   # server died: give it back
      fi
    done
  done
}
mkdir -p $N/logs $OUT; say "start: $W workers"
for i in $(seq $W); do worker $i & sleep 5; done
wait; say "end"
