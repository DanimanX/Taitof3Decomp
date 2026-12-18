#!/usr/bin/env bash
# feed.sh: every 5 min, append to kaiserkn/work/night/queue.txt the functions
# (24..2500 bytes, not translated, not queued/tried) whose capture has >= 3 pairs.
cd "$(dirname "$0")/../../.."; N=kaiserkn/work/night
while [ ! -f $N/STOP ]; do
  ( flock 9
    touch $N/queue.txt $N/fed.txt
    awk '$3 ~ /^pairs=/ {split($3,p,"="); if (p[2]+0 >= 3) print $1}' kaiserkn/work/capture_log.tsv | sort -u > $N/.cap
    awk -F'\t' 'NR==FNR{c[$1]=1;next} ($1 in c) && $2>=24 && $2<=2500 {print $1}' $N/.cap kaiserkn/work/functions.tsv \
      | grep -vxFf <(cat $N/fed.txt; echo none) > $N/.new || true
    cat $N/.new >> $N/queue.txt; cat $N/.new >> $N/fed.txt
    # queue empty: requeue every untranslated routine (small first), at most 3 more passes
    if [ ! -s $N/queue.txt ] && [ "$(cat $N/.passes 2>/dev/null || echo 0)" -lt 3 ]; then
      ls kaiserkn/src/kk_*.c | sed 's/.*kk_//;s/\.c$//' > $N/.done
      awk -F'\t' 'NR==FNR{d[$1]=1;next} $1 ~ /^[0-9A-F]+$/ && !($1 in d) {print ($2<24?100000+$2:$2)"\t"$1}' $N/.done kaiserkn/work/functions.tsv | sort -n | cut -f2 > $N/queue.txt
      echo $(( $(cat $N/.passes 2>/dev/null || echo 0) + 1 )) > $N/.passes
      echo "$(date '+%m-%d %H:%M') feed: queue empty, requeued $(wc -l < $N/queue.txt) untranslated (pass $(cat $N/.passes))" >> $N/night.log
    fi
  ) 9>$N/.qlock
  sleep 300
done
