"""yconv.py BIN run files..: result that each may-yield function gives when it yields: seen at a real yield (YR lines), else read in the source"""
import sys,re,os
B=sys.argv[1]; F=[l.rstrip('\n').split('\t') for l in open(B+'.fns')]; seen={}
for f in sys.argv[2:]:
    for l in open(f):
        if l.startswith('YR'): _,a,c=l.split(); seen[a]=int(c)
src={}
def text(k):
    if k not in src: src[k]=open(f'kaiserkn/src/kk_{k}.c').read()
    return src[k]
with open(B+'.conv','w') as o:
    j=0
    nx=[None]*len(F); cur=None
    for i in range(len(F)-1,-1,-1):
        if F[i][1].startswith('Kk_'): cur=F[i][1][3:]
        nx[i]=cur
    for i,(a,n,m) in enumerate(F):
        if m!='1': continue
        c=seen.get(a)
        if c is None and not n.startswith('Kk_') and nx[i] and os.path.exists(f'kaiserkn/src/kk_{nx[i]}.c'):
            t=re.search(r'^(?:static |int )[^\n;]*\b'+re.escape(n)+r'\([^;{]*\)\s*\{.*?^\}',text(nx[i]),re.S|re.M)
            v=[int(x) for x in re.findall(r'A86u\)?;?\s*(?:/\*.*?\*/)?\s*\{?\s*return (-?\d+)',t[0])] if t else []
            c=max(v) if v else 0
        if c: o.write(f'{a} {c}\n')
