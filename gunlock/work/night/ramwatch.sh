#!/bin/bash
# Kill codewhale (unsandboxed) if gunlock/work/ram loses more than 20 files;
# runs until gunlock/work/night/STOP. Log: gunlock/work/night/night.log
cd "$(dirname "$0")/../../.."; R=gunlock/work/ram; N=gunlock/work/night
base=$(ls $R | wc -l)
while [ ! -f $N/STOP ]; do
  n=$(ls $R | wc -l)
  [ $n -gt $base ] && base=$n
  if [ $n -lt $((base - 20)) ]; then
    pkill -f 'codewhal[e]'; echo "$(date '+%m-%d %H:%M') WARN ramwatch: ram $base -> $n files, codewhale killed; restore from ~/backups/gunlock_ram_*.tar.zst" >> $N/night.log
    echo $(( $(date +%s) + 86400 )) > $N/pause_whale; base=$n
  fi
  sleep 5
done
