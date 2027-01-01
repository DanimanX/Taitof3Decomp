#!/usr/bin/env bash
# gapnight.sh: agy (Gemini 4 Hydrogen) swarm that closes open instructions (GAP_BRIEF.md). Env: AGY_LANES (6) CHUNK (6). Stop: touch GAP_STOP
set -uo pipefail
cd "$(dirname "$0")/../../.."; W=pbobble3/work; N=$W/night; mkdir -p $N/logs $N/gdone $N/grej
say() { echo "$(date '+%m-%d %H:%M') $*" >> $N/gap.log; }
pick() { ( flock 9; python3 $N/pick.py "$1" "$2" ) 9>$N/.glock; }
lane() {
  local L=$1 k=0 c d log r f a until now q h m; d=$W/drafts/gapn/$L; mkdir -p $d
  while [ ! -f $N/GAP_STOP ]; do
    now=$(date +%s); until=$(cat $N/pause_agy 2>/dev/null || echo 0); [ "$until" -gt "$now" ] && { sleep 120; continue; }
    c=$(pick $L ${CHUNK:-6}); [ -z "$c" ] && { sleep 120; continue; }
    k=$((k+1)); log=$N/logs/g${L}_$(date +%d%H%M).log; say "$L round $k: $c"
    timeout 9000 agy --model gemini-4-hydrogen-high --mode accept-edits --sandbox --settings $W/agy_settings.json -p \
"Lee pbobble3/work/GAP_BRIEF.md y síguelo (antes, AGENT_BRIEF.md y CAPTURE_BRIEF.md de la misma carpeta). Objetivo: que cada instrucción pendiente de estas rutinas la ejecute una captura de MAME que pase. Lista (FICHERO:DIRECCIONES con huecos; FUNC es el nombre del fichero): $c. Haz todas, una por una. Escribe los drafts SOLO en $d/ como pb_FUNC.c y déjalos con gap.py check en OK. No ejecutes git ni borres nada. Al final, reporte corto con la línea RESULT de cada una y lo que queda abierto con su motivo." < /dev/null > $log 2>&1
    if grep -qiE "^(jetski|error).*(quota|RESOURCE_EXHAUSTED|Resets in)" $log; then
      q=$(grep -o 'Resets in [0-9hms]*' $log | head -1); h=$(echo "$q" | grep -oE '[0-9]+h' | tr -d h); m=$(echo "$q" | grep -oE '[0-9]+m' | tr -d m)
      echo $(( $(date +%s) + ${h:-0}*3600 + ${m:-10}*60 + 240 )) > $N/pause_agy; say "$L quota: ${q:-?}"
    fi
    for f in $d/pb_??????.c; do
      [ -f $f ] || continue; a=$(basename $f .c); a=${a#pb_}
      r=$(timeout 2400 python3 $W/tools/gap.py accept $a $f 2>&1 | grep -E 'RESULT|ACCEPTED|REFUSED|still to|NEVER' | cut -c1-230 | tr '\n' ' ')
      case "$r" in *ACCEPTED*) mv $f $N/gdone/; say "ACCEPT $a ($L) $r";; *) mv $f $N/grej/; say "REJECT $a ($L) $r";; esac
    done
  done
  pick $L 0
}
say "start: ${AGY_LANES:-6} lanes"
for x in $(seq ${AGY_LANES:-6}); do lane G$x & sleep 15; done; wait; say "all lanes finished"
