#!/usr/bin/env bash
# feed.sh: every 5 min, append to gunlock/work/night/queue.txt the functions
# (24..2500 bytes, not translated, not queued/tried) whose capture has >= 3 pairs.
cd "$(dirname "$0")/../../.."; N=gunlock/work/night
while [ ! -f $N/STOP ]; do
  ( flock 9
    touch $N/queue.txt $N/fed.txt
    awk '$3 ~ /^pairs=/ {split($3,p,"="); if (p[2]+0 >= 3) print $1}' gunlock/work/capture_log.tsv | sort -u > $N/.cap
    awk -F'\t' 'NR==FNR{c[$1]=1;next} ($1 in c) && $2>=24 && $2<=2500 {print $1}' $N/.cap gunlock/work/functions.tsv \
      | grep -vxFf <(cat $N/fed.txt; echo none) > $N/.new || true
    cat $N/.new >> $N/queue.txt; cat $N/.new >> $N/fed.txt
  ) 9>$N/.qlock
  sleep 300
done
