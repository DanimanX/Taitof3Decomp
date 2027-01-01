#!/usr/bin/env bash
# Swarm orchestrator for pbobble3 (Puzzle Bobble 3), adapted from bublbob2 night3.sh: lanes hand chunks of unannotated
# routines to codex / agy (Gemini 4 Hydrogen), verify their drafts, accept the
# bit-exact ones (full test after each, undone if it breaks), commit + push.
# A tool that runs out of quota is paused until its reset time; lanes then use
# the other tool. Stops at GOAL% (or when pbobble3/work/night/STOP exists).
#   pbobble3/work/night/night.sh            (run in background)
# Env: CODEX_LANES (3) AGY_LANES (2) CHUNK (12) GOAL (60)
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"; cd "$ROOT"
N=pbobble3/work/night; mkdir -p $N/logs $N/done $N/rejected
GOAL=${GOAL:-70}; CHUNK=${CHUNK:-8}
say() { echo "$(date '+%m-%d %H:%M') $*" >> $N/night.log; }

annotated() { cat pbobble3/src/*.c 2>/dev/null | grep -o 'ROM 0x[0-9A-F]\{6\}' | cut -c7- | sort -u; }

# --- queue -------------------------------------------------------------------
Q=$N/${QUEUE:-queue.txt}; touch $Q   # filled by pbobble3/work/night/feed.sh (captured functions first)
take() { # take n addresses that are still unannotated
  ( flock 9
    annotated > $N/.ann
    grep -vxFf $N/.ann $Q > $N/.q${LP:-} || true
    head -n "$1" $N/.q${LP:-}; tail -n +$(( $1 + 1 )) $N/.q${LP:-} > $Q
  ) 9>$N/.qlock
}
requeue() { ( flock 9; { printf '%s\n' "$@"; cat $Q; } > $N/.q2${LP:-}; mv $N/.q2${LP:-} $Q ) 9>$N/.qlock; }

# --- quota pauses ------------------------------------------------------------
paused() { [ -f $N/pause_$1 ] && [ "$(cat $N/pause_$1)" -gt "$(date +%s)" ]; }
pick() { [ "$1" = codex ] && { paused codex || echo codex; return; }
  [ "$1" = claude ] && { paused claude || echo claude; return; }   # Claude Code swarm (user 12-20)   # codex lanes (user 12-19: "añade fuerzas")
  [ "${TOOL:-agy}" = strata ] && { echo strata; return; }; paused agy || echo agy; }   # TOOL=strata: local Strata only (user 12-18)   # pbobble3: agy Hydrogen swarm only (user, 12-17)
quota_check() { # tool log -> sets pause file, returns 0 if quota was hit
  local t=$1 log=$2 until now; now=$(date +%s)
  if [ "$t" = claude ]; then
    grep -qiE "usage limit|limit reached|rate.limit|resets? at" "$log" || return 1
    until=$((now + 3600))
  elif [ "$t" = codex ]; then
    grep -q "^ERROR: You.ve hit your usage limit" "$log" || return 1
    local at; at=$(grep -o 'try again at [0-9:]* [AP]M' "$log" | head -1 | sed 's/try again at //')
    at=$(grep -o 'try again at [^.]*' "$log" | head -1 | sed 's/try again at //; s/\([0-9]\)\(st\|nd\|rd\|th\),/\1/')
    until=$(date -d "$at" +%s 2>/dev/null || echo $((now + 3600)))
    [ "$until" -le "$now" ] && until=$((until + 86400))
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
  if [ -f $N/old/pb_$A.c ]; then mv $N/old/pb_$A.c pbobble3/src/pb_$A.c; return; fi   # a replaced partial file: put it back
  rm -f pbobble3/src/pb_$A.c
  sed -i "/^int Pb_$A(const f3mem_t \*m, f3regs_t \*r); \/\* ROM 0x$A \*\/$/d" pbobble3/src/pb_auto.h
  sed -i "/\"Pb 0x$A auto\"/d; /\"Pb 0x$A seg /d" pbobble3/tests/fn_auto.inc
}
verify_dir() { # dir [keep]: accept every bit-exact draft, then ONE full test;
  # on failure undo the batch's routines named in the failures (or all of them)
  local d=$1 keep=${2:-} f a r new=()
  for f in "$d"/pb_*.c; do
    [ -f "$f" ] || continue
    a=$(basename "$f" .c); a=${a#pb_}
    r=$(timeout 2400 python3 pbobble3/work/tools/install.py "$a" "$f" 2>&1 | grep -E '(RESULT|ACCEPTED|REFUSED)' | tr '\n' ' ')
    case "$r" in
      *ACCEPTED*) new+=("$a"); mv "$f" $N/done/; say "ACCEPT $a ($(basename $d)) $r" ;;
      *) [ -n "$keep" ] && continue; mv "$f" $N/rejected/; say "REJECT $a ($(basename $d)) $r" ;;
    esac
  done
  [ ${#new[@]} -eq 0 ] && return 0
  if make -s test-pbobble3 > $N/.test 2>&1 && grep -q "PASS" $N/.test; then rm -f $N/old/pb_*.c; return 0; fi
  local bad=() x; for x in "${new[@]}"; do grep -q "0x$x" $N/.test && bad+=("$x"); done
  [ ${#bad[@]} -eq 0 ] && bad=("${new[@]}")
  for x in "${bad[@]}"; do undo_accept "$x"; mv $N/done/pb_$x.c $N/rejected/ 2>/dev/null; say "UNDO $x: full test failed"; done
  make -s test-pbobble3 > $N/.test 2>&1 && grep -q "PASS" $N/.test || say "WARN full test still failing: $(grep -m2 -i fail $N/.test | tr '\n' ' ')"
}
commit_push() {
  git status --short pbobble3/src | grep -q . || return 0
  python3 pbobble3/work/tools/thin.py > $N/.thin 2>&1
  make -s coverage-pbobble3 > $N/.cov 2>&1
  local pct; pct=$(grep -o 'decompiled [0-9.]*%' $N/.cov | grep -o '[0-9.]*')
  if [ -s pbobble3/work/inj_recipes.tsv ]; then
    awk -F'\t' '{print $1"\t"$2"\t"$3" "$4}' pbobble3/work/inj_recipes.tsv >> pbobble3/work/capture_recipes.tsv
    : > pbobble3/work/inj_recipes.tsv
  fi
  local n; n=$(git status --short pbobble3/src | grep -c '^??')
  git add pbobble3/work/seg_map.tsv pbobble3/work/seg_recipes.tsv pbobble3/work/functions.tsv pbobble3/work/not_code.tsv 2>/dev/null; git add README.md pbobble3/docs pbobble3/src pbobble3/tests pbobble3/work/capture_recipes.tsv
  git -c user.name=DanimanX -c user.email=danimanx@protonmail.ch commit -qm "pbobble3: ${pct}%: $n more routines (drafted by ${TOOL:-agy}, verified bit-exact)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"
  local ap; ap=$(mktemp); printf '#!/bin/sh\ncase "$1" in *Username*) echo DanimanX;; *) cat ~/.token;; esac\n' > $ap; chmod +x $ap
  GIT_ASKPASS=$ap git pull -q --rebase --autostash origin main >> $N/night.log 2>&1
  GIT_ASKPASS=$ap git push -q origin main >> $N/night.log 2>&1 || say "push failed"
  rm -f $ap
  say "commit ${pct}% (+$n)"
  if awk -v p="$pct" -v g="$GOAL" 'BEGIN{exit !(p>=g)}'; then say "GOAL $GOAL% reached"; touch $N/STOP; fi
}
locked() { ( flock 8; "$@" ) 8>$N/.vlock; }
verify_commit() { verify_dir "$@"; commit_push; }

backup_ram() { # one tar.zst of pbobble3/work/ram per hour at most
  ( flock 7
    local f=~/backups/pbobble3_ram_$(date +%m%d_%H).tar.zst
    [ -f "$f" ] || tar -C pbobble3/work -I "zstd -T4" -cf "$f" ram 2>/dev/null
    ls -1t ~/backups/pbobble3_ram_*.tar.zst | tail -n +7 | xargs -r rm -f
  ) 7>$N/.block
}
# --- lanes -------------------------------------------------------------------
PROMPT_TAIL='No ejecutes git. PROHIBIDO borrar o mover archivos de pbobble3/work/ram/ salvo las capturas de tus propias funciones (cap.py/inj.py); nunca uses rm con comodines ni rm -r. No recapturar funciones que ya existen en pbobble3/src (sus capturas son las pruebas del repo). Si tras intentarlo de verdad una es imposible de capturar (tabla de datos, sin llamadores), sigue con la siguiente y explica por qué con direcciones. Al final, reporte corto con la línea RESULT de cada una.'
PROMPT_TAIL="$PROMPT_TAIL ${PROMPT_EXTRA:-}"
run_tool() { # tool dir log addrs...
  local t=$1 d=$2 log=$3; shift 3
  if [ "$t" = strata ]; then   # one request at a time on 192.168.10.8 (shared LAN model): one lane only
    STRATA_URL=http://192.168.10.8:8080 STRATA_ALIAS=qwen4-35b-a3b STRATA_EFFORTS=${STRATA_EFFORTS-low,high,high} DRAFT_DIR=$d \
      timeout 10800 python3 scripts/strata_game.py --game pbobble3 --max-size 100000 --retries ${RETRIES:-1} "$@" < /dev/null > "$log" 2>&1
  elif [ "$t" = claude ]; then
    timeout 10800 claude -p --model "${CLAUDE_MODEL:-sonnet}" --permission-mode acceptEdits \
      --allowedTools "Read" "Write" "Edit" "Glob" "Grep" "Bash(python3 pbobble3/work/tools/chk.py:*)" "Bash(python3 pbobble3/work/tools/seg.py:*)" \
        "Bash(python3 pbobble3/work/tools/cap.py:*)" "Bash(python3 pbobble3/work/tools/inj.py:*)" "Bash(python3 pbobble3/work/tools/pcrel.py:*)" \
        "Bash(python3 pbobble3/work/tools/cases.py:*)" "Bash(python3 pbobble3/work/tools/bytes.py:*)" "Bash(cat:*)" "Bash(head:*)" "Bash(tail:*)" "Bash(grep:*)" "Bash(ls:*)" "Bash(wc:*)" \
      --disallowedTools "Bash(git:*)" "Bash(rm:*)" -- \
      "Lee pbobble3/work/AGENT_BRIEF.md (reglas) y pbobble3/work/CAPTURE_BRIEF.md (captura con python3 pbobble3/work/tools/cap.py / inj.py, y la sección TRAMOS con seg.py para tareas que ceden con jsr \$A86). Para cada función: si chk.py listing (o seg.py list) muestra capturas, úsalas; si no, captura; traduce hasta BIT-EXACT (chk.py check o seg.py check). Funciones: $*. Escribe los drafts SOLO en $d/ (pb_ADDR.c). $PROMPT_TAIL" < /dev/null > "$log" 2>&1
  elif [ "$t" = codex ]; then
    timeout 10800 codex exec -s workspace-write -m "${CODEX_MODEL:-gpt-6.2-sol}" -c model_reasoning_effort=${CODEX_EFFORT:-medium} -C "$ROOT" \
      "Lee pbobble3/work/CAPTURE_BRIEF.md y pbobble3/work/AGENT_BRIEF.md y síguelos (recetas de ejemplo en pbobble3/work/capture_recipes.tsv; traducciones en pbobble3/src/; puedes llamar a lo declarado en pbobble3/src/pb_auto.h). Primero intenta captura normal (cap.py); si no hay pares o la captura es débil (una función vacía la pasaría), usa inyección (inj.py) con entradas que hagan trabajo real. Funciones a capturar y traducir hasta BIT-EXACT, una por una: $*. Escribe los drafts SOLO en $d/ (no en drafts/codex). $PROMPT_TAIL" < /dev/null > "$log" 2>&1
  else
    timeout 10800 agy --model "${AGY_MODEL:-gemini-4-hydrogen-high}" --mode accept-edits --sandbox --settings pbobble3/work/agy_settings.json -p \
      "Lee pbobble3/work/AGENT_BRIEF.md (reglas) y pbobble3/work/CAPTURE_BRIEF.md (cómo capturar con python3 pbobble3/work/tools/cap.py y python3 pbobble3/work/tools/inj.py; recetas de ejemplo en pbobble3/work/capture_recipes.tsv). Para cada función: si chk.py listing no muestra pares, captura con cap.py (si da 0 pares o la captura es débil, con inj.py) y traduce hasta BIT-EXACT; la captura debe hacer trabajo real. Si la función contiene trap #\$5 (o cap.py da 0 pares porque nunca retorna) usa pbobble3/work/tools/seg.py (sección TRAMOS). Si pbobble3/src/pb_ADDR.c ya existe está INCOMPLETA: parte de una copia y traduce todas las ramas que faltan (sección Incompletas). Funciones: $*. Escribe los drafts SOLO en $d/ (no en drafts/agy). $PROMPT_TAIL" < /dev/null > "$log" 2>&1
  fi
}
lane() { # name preferred-tool
  local L=$1 pref=$2 k=0 t chunk d log
  d=pbobble3/work/drafts/night/$L; mkdir -p $d
  while [ ! -f $N/STOP ]; do
    t=$(pick $pref)
    if [ -z "$t" ]; then sleep 300; continue; fi
    chunk=$(take $CHUNK | tr '\n' ' ')
    [ -z "${chunk// }" ] && { say "$L: queue empty, waiting"; sleep 90; continue; }
    k=$((k + 1)); log=$N/logs/${L}_$k.$t.log
    say "$L: $t round $k: $chunk"
    backup_ram
    run_tool $t $d $log $chunk
    if quota_check $t $log; then
      local left=() a; for a in $chunk; do [ -f $d/pb_$a.c ] || left+=($a); done
      [ ${#left[@]} -gt 0 ] && requeue "${left[@]}"
    fi
    locked verify_commit $d
  done
}

say "start ${LP:-}: goal $GOAL%, queue $(wc -l < $Q)"
i=0
for x in $(seq ${CODEX_LANES:-0}); do lane ${LP:-}C$x codex & sleep 20; done
for x in $(seq ${AGY_LANES:-6}); do lane ${LP:-}A$x agy & sleep 20; done
for x in $(seq ${CLAUDE_LANES:-0}); do lane ${LP:-}L$x claude & sleep 20; done
# stray drafts from earlier manual runs (NOSTRAY=1: another instance does it)
[ -n "${NOSTRAY:-}" ] || while [ ! -f $N/STOP ]; do
  sleep 1200
  for sd in pbobble3/work/drafts/agy pbobble3/work/drafts/codex pbobble3/work/drafts/night/*; do locked verify_dir $sd keep; done; locked commit_push
done &
wait
say "all lanes finished"
