import os,sys
lo,hi=(int(x) for x in (sys.argv[2:4] if len(sys.argv)>3 else (30,99999)))
f={}
for l in open('elvactr/work/functions.tsv'):
    p=l.split('\t')
    if not p[0].startswith('#'): f[p[0].upper().zfill(6)]=int(p[1])
tried={l.split('\t')[0] for l in open('elvactr/work/strata_results.tsv')}
import glob
for w in glob.glob('elvactr/work/drafts/wave*.txt'):
    tried |= set(open(w).read().split())
cap=set()
for lg in ('capture_log.tsv','capture_log2.tsv','inject_log.tsv','inject_log2.tsv'):
    if not os.path.exists('elvactr/work/'+lg): continue
    cap|={l.split()[0].upper().zfill(6) for l in open('elvactr/work/'+lg) if len(l.split())>1 and l.split()[1]!='-'}
c=[a for a in cap if lo<=f.get(a,0)<=hi and a not in tried and not os.path.exists(f'elvactr/src/ea_{a}.c') and not os.path.exists(f'elvactr/work/drafts/ea_{a}.c')]
c.sort(key=lambda a:-f[a])
print(" ".join(c[:int(sys.argv[1])]))
print(len(c), sum(f[a] for a in c), file=sys.stderr)
