#!/usr/bin/env bash
# Block while DeepSeek is in peak pricing (2x): Mon-Fri 01:00-04:00 and 06:00-10:00 UTC.
# Chinese public holidays are off-peak too but are not modelled here.
while :; do
  d=$(date -u +%u); h=$(date -u +%H); h=$((10#$h))
  if [ "$d" -le 5 ] && { [ $h -ge 1 -a $h -lt 4 ] || [ $h -ge 6 -a $h -lt 10 ]; }; then sleep 300; else break; fi
done
