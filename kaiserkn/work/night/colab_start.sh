#!/bin/bash
# retry Colab GPU allocation until it works (max 4 h), then vLLM up, tunnel, keepalive and colab_lane.sh
cd "$(dirname "$0")/../../.."; N=kaiserkn/work/night; L=$N/colab_up.log
end=$(( $(date +%s) + 14400 ))
until scripts/colab_vllm.sh new >> $L 2>&1; do
  [ $(date +%s) -gt $end ] && { echo "$(date '+%m-%d %H:%M') colab: no GPU in 4 h, giving up" >> $N/night.log; exit 1; }
  sleep 180
done
echo "$(date '+%m-%d %H:%M') colab: session created" >> $N/night.log
scripts/colab_vllm.sh up >> $L 2>&1
setsid nohup scripts/colab_vllm.sh tunnel-loop >> $L 2>&1 < /dev/null &
setsid nohup scripts/colab_vllm.sh keepalive >> $L 2>&1 < /dev/null &
for i in $(seq 120); do curl -s -m 10 http://127.0.0.1:8081/v1/models | grep -q '"id"' && break; sleep 30; done
rm -f $N/colab_STOP
echo "$(date '+%m-%d %H:%M') colab: vLLM up, starting ${COLAB_LANE:-colab_lane.sh 6}" >> $N/night.log
setsid nohup ${COLAB_LANE:-$N/colab_lane.sh 6} >/dev/null 2>&1 < /dev/null &
