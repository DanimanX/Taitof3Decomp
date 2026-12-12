#!/bin/bash
# colab_autostop.sh <game> ["<Title>"]: stop the Colab GPU session (and the colab lane)
# as soon as the port is finished: <game>/work/night/STOP exists (night.sh writes it at
# GOAL) or `make coverage-<game>` reports 100.0% decompiled. Checks every 5 min.
# User rule (2026-12-12): when a port is finished, shut Colab down so it stops spending CU.
cd "$(dirname "$0")/.." || exit 1
G=${1:?game}; N=$G/work/night
while sleep 300; do
  pct=$(make -s coverage-$G 2>/dev/null | grep -o 'decompiled [0-9.]*%' | grep -o '[0-9.]*' | head -1)
  if [ -f $N/STOP ] || [ "$pct" = "100.0" ]; then
    touch $N/colab_STOP
    scripts/colab_vllm.sh down >> $N/colab_up.log 2>&1 < /dev/null
    echo "$(date '+%m-%d %H:%M') colab_autostop: port $G finished (${pct:-STOP}%), Colab session stopped" >> $N/night.log
    exit 0
  fi
done
