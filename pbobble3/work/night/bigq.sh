#!/usr/bin/env bash
# bigq.sh: untranslated functions without their own file, biggest first, dealt so each lane's chunk of 8 gets a mix
cd "$(dirname "$0")/../../.."; N=pbobble3/work/night
{ ls pbobble3/src/pb_*.c | sed 's/.*pb_//;s/\.c$//'; cat pbobble3/src/*.c | grep -o 'ROM 0x[0-9A-F]\{6\}' | cut -c7-; } | sort -u > $N/.done
awk -F'\t' 'NR==FNR{d[$1]=1;next} $1 ~ /^[0-9A-F]+$/ && !($1 in d){print $2"\t"$1}' $N/.done pbobble3/work/functions.tsv | sort -rn | cut -f2 \
 | awk '{b=int((NR-1)/48); i=(NR-1)%48; print b"\t"i%6"\t"i"\t"$1}' | sort -n -k1,1 -k2,2 -k3,3 | cut -f4
