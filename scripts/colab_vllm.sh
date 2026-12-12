#!/bin/bash
# Serve an open model with vLLM on a Colab GPU session and forward it to this machine.
# Usage: scripts/colab_vllm.sh new|up|tunnel|tunnel-loop|keepalive|status|down
#   new     create the session on the first GPU with capacity (COLAB_GPUS, default "G4 A100")
#   up      install vLLM on the session and start the server (nohup, log /content/vllm.log)
#   tunnel  forward VM port 8000 to 127.0.0.1:$PORT through `colab ssh` (no public URL)
#   status  session, burn rate and server health
#   down    stop the session (stops spending compute units)
# Then: STRATA_URL=http://127.0.0.1:$PORT STRATA_ALIAS=$ALIAS python3 scripts/strata_game.py ...
S=${COLAB_SESSION:-decomp}
MODEL=${COLAB_MODEL:-Qwen/Qwen3.6-27B-FP8}
ALIAS=${COLAB_ALIAS:-qwen3.6-27b}
CTX=${COLAB_CTX:-32768}
PORT=${COLAB_PORT:-8081}
GPUS=${COLAB_GPUS:-G4 A100}
VLLM_ARGS=${COLAB_VLLM_ARGS---max-num-seqs 8 --attention-backend TRITON_ATTN} # A100 40 GB: 8 seqs max; TRITON_ATTN: the FA2 kernels of vLLM 0.35 fail on the G4 driver (CUDA 13.0, unsupported PTX)
case "$1" in
new)
  colab sessions 2>/dev/null < /dev/null | grep -q "\[$S\]" && { echo "session $S already exists"; exit 0; }
  for gpu in $GPUS; do
    echo "trying $gpu..."
    colab new -s "$S" --gpu "$gpu" < /dev/null && { echo "session $S ready on $gpu"; exit 0; }
  done
  echo "no session: every GPU failed ($GPUS)" >&2; exit 1 ;;
up)
  colab ssh -s "$S" -i ~/.ssh/colab_ed25519 -- bash -lc "
    command -v vllm >/dev/null || uv pip install --system -q vllm || pip install -q vllm
    kill -0 \$(cat /content/vllm.pid 2>/dev/null) 2>/dev/null && { echo already running; exit 0; }
    cd /content && HF_HUB_ENABLE_HF_TRANSFER=0 nohup vllm serve $MODEL --served-model-name $ALIAS \
      --host 127.0.0.1 --port 8000 --max-model-len $CTX --gpu-memory-utilization ${COLAB_GPU_UTIL:-0.96} \
      $VLLM_ARGS > /content/vllm.log 2>&1 < /dev/null &
    echo \$! > /content/vllm.pid; echo started" ;;
keepalive) # Colab frees a session whose kernel is idle: keep a cell running
  while colab sessions 2>/dev/null < /dev/null | grep -q "\[$S\]" || sleep 120 && colab sessions 2>/dev/null < /dev/null | grep -q "\[$S\]"; do
    echo 'import time; time.sleep(540); print("alive")' | timeout 900 colab exec -s "$S" > /dev/null 2>&1 || sleep 30
  done ;;
tunnel-loop) # reconnect while the session exists
  while colab sessions 2>/dev/null < /dev/null | grep -q "\[$S\]" || sleep 120 && colab sessions 2>/dev/null < /dev/null | grep -q "\[$S\]"; do "$0" tunnel-once; sleep 10; done ;;
tunnel|tunnel-once)
  ssh -N -o ProxyCommand="colab ssh --proxy-mode -s $S -i ~/.ssh/colab_ed25519" -i ~/.ssh/colab_ed25519 -o StrictHostKeyChecking=no \
    -o UserKnownHostsFile=/dev/null -o ServerAliveInterval=30 -o ExitOnForwardFailure=yes \
    -L 127.0.0.1:$PORT:127.0.0.1:8000 root@colab ;;
status)
  colab usage 2>&1 | head -3
  colab ssh -s "$S" -i ~/.ssh/colab_ed25519 -- bash -lc "nvidia-smi --query-gpu=name,memory.used,memory.total --format=csv,noheader; tail -3 /content/vllm.log; curl -s -m 5 127.0.0.1:8000/v1/models | head -c 200" ;;
down) colab stop -s "$S" ;;
*) sed -n 2,9p "$0" ;;
esac
