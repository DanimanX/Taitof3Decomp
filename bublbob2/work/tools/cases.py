# usage: cases.py ADDR draft.c "<C expr to print>" "<line marker to insert before>"
import sys,os,re,collections
a,src,expr,marker=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4]
sys.argv=['x'];sys.path.insert(0,'scripts');import strata_game as sg
s=open(src).read().replace('#include "bb_auto.h"','#include "bb_auto.h"\n#include <stdio.h>',1)
assert marker in s
s=s.replace(marker,'printf("CASE %u\\n", (unsigned)('+expr+'));\n'+marker,1)
open('build/bb_cases.c','w').write(s)
G=sg.Game('bublbob2');res,out=sg.build_run(G,int(a,16),'build/bb_cases.c')
print(res,collections.Counter(re.findall(r'CASE (\d+)',out)))
