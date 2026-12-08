#!/bin/bash
# wait for more_caps4 (survey + capall) then injection-capture what is still unhit
cd /mnt/DISK01/PROCESOS/Taitof3Decomp
until grep -q "to capture" gunlock/work/more_caps4.out 2>/dev/null; do sleep 60; done
while ps -eo cmd | grep -q "^python3 gunlock/work/tools/capall"; do sleep 60; done
cat gunlock/work/survey/hit_*.tsv | cut -f1 | sort -u > gunlock/work/survey/.hit_all
grep -v '^#' gunlock/work/functions.tsv | cut -f1 | sort | comm -23 - gunlock/work/survey/.hit_all > gunlock/work/survey/unhit_final.txt
python3 gunlock/work/tools/auto_inj.py gunlock/work/survey/unhit_final.txt 4
