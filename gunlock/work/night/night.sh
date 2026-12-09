#!/usr/bin/env bash
# Overnight orchestrator for gunlock (Rayforce), adapted from bublbob2 night3.sh: lanes hand chunks of unannotated
# routines to codex / agy (Gemini 4 Hydrogen), verify their drafts, accept the
# bit-exact ones (full test after each, undone if it breaks), commit + push.
# A tool that runs out of quota is paused until its reset time; lanes then use
# the other tool. Stops at GOAL% (or when gunlock/work/night/STOP exists).
#   gunlock/work/night/night.sh            (run in background)
# Env: CODEX_LANES (3) AGY_LANES (2) CHUNK (12) GOAL (60)
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; cd "$ROOT"
N=gunlock/work/night; mkdir -p $N/logs $N/done $N/rejected
GOAL=${GOAL:-30}; CHUNK=${CHUNK:-12}
say() { echo "$(date '+%m-%d %H:%M') $*" >> $N/night.log; }

annotated() { cat gunlock/src/*.c 2>/dev/null | grep -o 'ROM 0x[0-9A-F]\{6\}' | cut -c7- | sort -u; }

# --- queue -------------------------------------------------------------------
touch $N/queue.txt   # filled by gunlock/work/night/feed.sh (captured functions)
take() { # take n addresses that are still unannotated
  ( flock 9
    annotated > $N/.ann
    grep -vxFf $N/.ann $N/queue.txt > $N/.q || true
    head -n "$1" $N/.q; tail -n +$(( $1 + 1 )) $N/.q > $N/queue.txt
  ) 9>$N/.qlock
}
requeue() { ( flock 9; { printf '%s\n' "$@"; cat $N/queue.txt; } > $N/.q2; mv $N/.q2 $N/queue.txt ) 9>$N/.qlock; }

# --- quota pauses ------------------------------------------------------------
paused() { [ -f $N/pause_$1 ] && [ "$(cat $N/pause_$1)" -gt "$(date +%s)" ]; }
# DeepSeek peak pricing (2x): Mon-Fri 01:00-04:00 and 06:00-10:00 UTC. The user
# wants codewhale only off-peak: whale_secs = seconds left before the next peak
# window (0 while in one); a whale run is capped to that.
whale_secs() {
  local now t d h; now=$(date -u +%s)
  for t in $(seq 0 300 86400); do
    d=$(date -u -d @$((now + t)) +%u); h=$((10#$(date -u -d @$((now + t)) +%H)))
    if [ "$d" -le 5 ] && { [ $h -ge 1 -a $h -lt 4 ] || [ $h -ge 6 -a $h -lt 10 ]; }; then echo $t; return; fi
  done
  echo 86400
}
pick() { # gunlock: agy first; codex when agy has no quota (user, 12-07); codewhale off-peak only (user, 12-08)
  if ! paused agy; then echo agy; elif ! paused codex; then echo codex
  elif [ "${USE_WHALE:-0}" = 1 ] && ! paused whale && [ "$(whale_secs)" -ge 2400 ]; then echo whale; fi   # user 12-09: no codewhale unless asked (USE_WHALE=1)
}
quota_check() { # tool log -> sets pause file, returns 0 if quota was hit
  local t=$1 log=$2 until now; now=$(date +%s)
  if [ "$t" = codex ]; then
    grep -q "^ERROR: You.ve hit your usage limit" "$log" || return 1
    local at; at=$(grep -o 'try again at [0-9:]* [AP]M' "$log" | head -1 | sed 's/try again at //')
    at=$(grep -o 'try again at [^.]*' "$log" | head -1 | sed 's/try again at //; s/\([0-9]\)\(st\|nd\|rd\|th\),/\1/')
    until=$(date -d "$at" +%s 2>/dev/null || echo $((now + 3600)))
    [ "$until" -le "$now" ] && until=$((until + 86400))
  elif [ "$t" = whale ]; then
    grep -qiE "insufficient.?balance|402 Payment|quota exceeded" "$log" || return 1
    until=$((now + 3600))
  else
    grep -qiE "^(jetski|error).*(quota|RESOURCE_EXHAUSTED|Resets in)" "$log" || return 1
    local q h m; q=$(grep -o 'Resets in [0-9hms]*' "$log" | head -1)
    h=$(echo "$q" | grep -oE '[0-9]+h' | tr -d h); m=$(echo "$q" | grep -oE '[0-9]+m' | tr -d m)
    until=$(( now + ${h:-0}*3600 + ${m:-0}*60 + 120 ))
  fi
  echo $((until + 120)) > $N/pause_$t
  say "$t quota hit, paused until $(date -d @$until '+%H:%M')"
  return 0
}

# --- verify / accept / commit ------------------------------------------------
undo_accept() { # addr
  local A=$1
  rm -f gunlock/src/gl_$A.c
  sed -i "/^int Gl_$A(const f3mem_t \*m, f3regs_t \*r); \/\* ROM 0x$A \*\/$/d" gunlock/src/gl_auto.h
  sed -i "/\"Gl 0x$A auto\"/d" gunlock/tests/fn_auto.inc
}
verify_dir() { # dir [keep]: accept every bit-exact draft, then ONE full test;
  # on failure undo the batch's routines named in the failures (or all of them)
  local d=$1 keep=${2:-} f a r new=()
  for f in "$d"/gl_*.c; do
    [ -f "$f" ] || continue
    a=$(basename "$f" .c); a=${a#gl_}
    r=$(GAME=gunlock timeout 600 python3 scripts/check_ea.py accept "$a" "$f" 2>&1 | grep -E '^(RESULT|ACCEPTED|REFUSED)' | tr '\n' ' ')
    case "$r" in
      *ACCEPTED*) new+=("$a"); mv "$f" $N/done/; say "ACCEPT $a ($(basename $d)) $r" ;;
      *) [ -n "$keep" ] && continue; mv "$f" $N/rejected/; say "REJECT $a ($(basename $d)) $r" ;;
    esac
  done
  [ ${#new[@]} -eq 0 ] && return 0
  make -s test-gunlock > $N/.test 2>&1 && grep -q "PASS" $N/.test && return 0
  local bad=() x; for x in "${new[@]}"; do grep -q "0x$x" $N/.test && bad+=("$x"); done
  [ ${#bad[@]} -eq 0 ] && bad=("${new[@]}")
  for x in "${bad[@]}"; do undo_accept "$x"; mv $N/done/gl_$x.c $N/rejected/ 2>/dev/null; say "UNDO $x: full test failed"; done
  make -s test-gunlock > $N/.test 2>&1 && grep -q "PASS" $N/.test || say "WARN full test still failing: $(grep -m2 -i fail $N/.test | tr '\n' ' ')"
}
commit_push() {
  git status --short gunlock/src | grep -q . || return 0
  make -s coverage-gunlock > $N/.cov 2>&1
  local pct; pct=$(grep -o 'decompiled [0-9.]*%' $N/.cov | grep -o '[0-9.]*')
  if [ -s gunlock/work/inj_recipes.tsv ]; then
    awk -F'\t' '{print $1"\t"$2"\t"$3" "$4}' gunlock/work/inj_recipes.tsv >> gunlock/work/capture_recipes.tsv
    : > gunlock/work/inj_recipes.tsv
  fi
  local n; n=$(git status --short gunlock/src | grep -c '^??')
  git add README.md gunlock/docs gunlock/src gunlock/tests gunlock/work/capture_recipes.tsv
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch commit -qm "gunlock: ${pct}%: $n more routines (drafted by agy/codex/Strata lanes, verified bit-exact)

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"
  local ap; ap=$(mktemp); printf '#!/bin/sh\ncase "$1" in *Username*) echo DanimanX;; *) cat ~/.token;; esac\n' > $ap; chmod +x $ap
  GIT_ASKPASS=$ap git pull -q --rebase --autostash origin main >> $N/night.log 2>&1
  GIT_ASKPASS=$ap git push -q origin main >> $N/night.log 2>&1 || say "push failed"
  rm -f $ap
  say "commit ${pct}% (+$n)"
  if awk -v p="$pct" -v g="$GOAL" 'BEGIN{exit !(p>=g)}'; then say "GOAL $GOAL% reached"; touch $N/STOP; fi
}
locked() { ( flock 8; "$@" ) 8>$N/.vlock; }
verify_commit() { verify_dir "$@"; commit_push; }

backup_ram() { # one tar.zst of gunlock/work/ram per hour at most; keep the last 6
  ( flock 7
    local f=~/backups/gunlock_ram_$(date +%m%d_%H).tar.zst
    [ -f "$f" ] || tar -C gunlock/work -I "zstd -T4" -cf "$f" ram 2>/dev/null
    ls -1t ~/backups/gunlock_ram_*.tar.zst | tail -n +7 | xargs -r rm -f
  ) 7>$N/.block
}
# --- lanes -------------------------------------------------------------------
PROMPT_TAIL='No ejecutes git. PROHIBIDO borrar o mover archivos de gunlock/work/ram/ salvo las capturas de tus propias funciones (cap.py/inj.py); nunca uses rm con comodines ni rm -r. No recapturar funciones que ya existen en gunlock/src (sus capturas son las pruebas del repo). Si una es imposible (Line-A $Axxx, puertos 0x4A0000, espera de VBlank, tabla de datos), sigue con la siguiente. Al final, reporte corto con la línea RESULT de cada una.'
run_tool() { # tool dir log addrs...
  local t=$1 d=$2 log=$3; shift 3
  if [ "$t" = codex ]; then
    timeout 10800 codex exec -s workspace-write -m gpt-6.2-sol -c model_reasoning_effort=medium -C "$ROOT" \
      "Lee gunlock/work/CAPTURE_BRIEF.md y gunlock/work/AGENT_BRIEF.md y síguelos (recetas de ejemplo en gunlock/work/capture_recipes.tsv; traducciones en gunlock/src/; puedes llamar a lo declarado en gunlock/src/gl_auto.h). Primero intenta captura normal (cap.py); si no hay pares o la captura es débil (una función vacía la pasaría), usa inyección (inj.py) con entradas que hagan trabajo real. Funciones a capturar y traducir hasta BIT-EXACT, una por una: $*. Escribe los drafts SOLO en $d/ (no en drafts/codex). $PROMPT_TAIL" < /dev/null > "$log" 2>&1
  elif [ "$t" = whale ]; then
    local lim; lim=$(whale_secs); [ "$lim" -gt 10800 ] && lim=10800
    timeout $((lim - 120)) codewhale -C "$ROOT" exec --auto --sandbox workspace-write \
      "Lee gunlock/work/AGENT_BRIEF.md (reglas, herramientas, ejemplos) y síguelo. Las funciones ya están capturadas: mira python3 gunlock/work/tools/chk.py listing ADDR y traduce hasta BIT-EXACT con chk.py check. NO captures (no uses cap.py, inj.py ni MAME): si una función no tiene pares o la captura es débil, sáltala. Puedes llamar a lo declarado en gunlock/src/gl_auto.h. Funciones, una por una: $*. Escribe los drafts SOLO en $d/. No ejecutes git. PROHIBIDO borrar, mover o escribir archivos de gunlock/work/ram/ (son las pruebas del repo); nunca uses rm con comodines (*) ni rm -r. $PROMPT_TAIL" < /dev/null > "$log" 2>&1
  else
    timeout 10800 agy --model "Gemini 4 Hydrogen (High)" --mode accept-edits --sandbox --settings gunlock/work/agy_settings.json -p \
      "Lee gunlock/work/AGENT_BRIEF.md (reglas) y gunlock/work/CAPTURE_BRIEF.md (cómo capturar con python3 gunlock/work/tools/cap.py y python3 gunlock/work/tools/inj.py; recetas de ejemplo en gunlock/work/capture_recipes.tsv). Para cada función: si chk.py listing no muestra pares, captura con cap.py (si da 0 pares o la captura es débil, con inj.py) y traduce hasta BIT-EXACT; la captura debe hacer trabajo real. Funciones: $*. Escribe los drafts SOLO en $d/ (no en drafts/agy). $PROMPT_TAIL" > "$log" 2>&1
  fi
}
lane() { # name preferred-tool
  local L=$1 pref=$2 k=0 t chunk d log
  d=gunlock/work/drafts/night/$L; mkdir -p $d
  while [ ! -f $N/STOP ]; do
    t=$(pick $pref)
    if [ -z "$t" ]; then sleep 300; continue; fi
    chunk=$(take $CHUNK | tr '\n' ' ')
    [ -z "${chunk// }" ] && { sleep 300; continue; }
    k=$((k + 1)); log=$N/logs/${L}_$k.$t.log
    say "$L: $t round $k: $chunk"
    backup_ram
    run_tool $t $d $log $chunk
    if quota_check $t $log; then
      local left=() a; for a in $chunk; do [ -f $d/gl_$a.c ] || left+=($a); done
      [ ${#left[@]} -gt 0 ] && requeue "${left[@]}"
    fi
    locked verify_commit $d
  done
}

strata_lane() { # local Qwen (free): drafts only, verified like the others
  local d=gunlock/work/drafts/night/S1 chunk; mkdir -p $d
  while [ ! -f $N/STOP ]; do
    if ! curl -s -m 5 http://192.168.10.8:8080/v1/models >/dev/null; then sleep 600; continue; fi
    chunk=$(take_small 5 | tr '\n' ' ')
    [ -z "${chunk// }" ] && { sleep 300; continue; }
    say "S1: strata: $chunk"
    DRAFT_DIR=$d STRATA_URL=http://192.168.10.8:8080 STRATA_ALIAS=qwen4-35b-a3b STRATA_EFFORTS=low,high,xhigh timeout 21600 \
      python3 scripts/strata_game.py --game gunlock --max-size 2500 --min-pairs 3 $chunk >> $N/logs/S1.log 2>&1
    local a left=(); for a in $chunk; do [ -f $d/gl_$a.c ] || left+=($a); done
    [ ${#left[@]} -gt 0 ] && echo "${left[@]}" | tr ' ' '\n' >> $N/strata_left.txt   # for agy/codex later
    [ ${#left[@]} -gt 0 ] && requeue_tail "${left[@]}"
    locked verify_commit $d
  done
}
take_small() { # n smallest queued functions (Strata does best on short ones)
  python3 gunlock/work/tools/leafs.py > /dev/null 2>&1
  ( flock 9
    annotated > $N/.ann
    grep -vxFf $N/.ann $N/queue.txt | grep -vxFf <(cat $N/strata_left.txt 2>/dev/null; echo none) | grep -xFf $N/leafs.txt > $N/.qs || true
    awk -F'\t' 'NR==FNR{q[$1]=1;next} ($1 in q){print $2"\t"$1}' $N/.qs gunlock/work/functions.tsv | sort -n | head -n "$1" | cut -f2 > $N/.pick
    cat $N/.pick; grep -vxFf <(cat $N/.pick; echo none) $N/queue.txt > $N/.q4; mv $N/.q4 $N/queue.txt
  ) 9>$N/.qlock
}
requeue_tail() { ( flock 9; printf '%s\n' "$@" >> $N/queue.txt ) 9>$N/.qlock; }

say "start: goal $GOAL%, queue $(wc -l < $N/queue.txt)"
i=0
for x in $(seq ${CODEX_LANES:-0}); do lane ${LP:-}C$x codex & sleep 20; done
for x in $(seq ${AGY_LANES:-3}); do lane ${LP:-}A$x agy & sleep 20; done
for x in $(seq ${WHALE_LANES:-0}); do lane ${LP:-}W$x whale & sleep 20; done
[ "${STRATA_LANES:-1}" -gt 0 ] && { strata_lane & }
# stray drafts from earlier manual runs
while [ ! -f $N/STOP ]; do
  sleep 1200
  for sd in gunlock/work/drafts/agy gunlock/work/drafts/codex gunlock/work/drafts/night/*; do locked verify_dir $sd keep; done; locked commit_push
done &
wait
say "all lanes finished"
