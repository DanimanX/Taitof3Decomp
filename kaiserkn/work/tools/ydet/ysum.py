"""ysum.py [BIN] [ENDS]: result of build/ydet/run*_?.txt. Prints every finding that known.tsv does not explain, writes sum.txt (all) and
untried.txt (never reached and no yield test visible in the source, with ? = not in known.tsv). Exit code 0 only for "0 findings"."""
import glob,bisect,re,collections,sys,subprocess,os
Y='build/ydet'; H=os.path.dirname(os.path.abspath(__file__)); B=sys.argv[1] if len(sys.argv)>1 else Y+'/ydet'; need=int(sys.argv[2]) if len(sys.argv)>2 else 8
F=[l.rstrip('\n').split('\t') for l in open(B+'.fns')]; A=[int(x[0],16) for x in F]
def ids(a):   # static name@file: the nearest Kk_ function after it, by address order of the objects
    i=bisect.bisect_right(A,a)-1; n=F[i][1]
    if n.startswith('Kk_'): return n
    j=i
    while j<len(F) and not F[j][1].startswith('Kk_'): j+=1
    return n+'@'+(F[j][1] if j<len(F) else '?')
S={}
for l in open(B+'.sites'):
    s,c,t=l.rstrip('\n').split('\t'); S[int(s,16)]=(c,t)
D=collections.OrderedDict(); T=collections.Counter(); end=0
for f in sorted(glob.glob(Y+'/run*_?.txt')):
    for l in open(f):
        if l.startswith('END'): end+=1
        elif l.startswith('YT'): _,s,n=l.split(); T[int(s,16)]+=int(n)
        elif l.startswith(('YF','YA')):
            m=re.match(r'Y[FA] (\w)(\w) site=(\w+) callee=(\w+) where=(\w+) Kk 0x(\w+)',l)
            D.setdefault((m[1],'result-1' if l[1]=='A' else {'r':'real','f':'forced','o':'old-66DE'}[m[2]],ids(int(m[5],16)),int(m[3],16),ids(int(m[4],16))),[]).append(m[6])
def lines(L):
    if not L: return {}
    o=subprocess.run(['addr2line','-e',B]+['%x'%(a-4) for a in L],capture_output=True,text=True).stdout.split('\n'); return {a:re.sub(r'.*/kk_','kk_',x).split(' ')[0] for a,x in zip(L,o)}
SL=lines(sorted({x[3] for x in D}|set(S)))
K={}          # known.tsv: class (result-1, real, forced, old-66DE, unseen), file, callee, reason
for l in open(H+'/known.tsv'):
    if l.strip() and l[0]!='#': c,f,t,why=l.rstrip('\n').split('\t'); K[c,f,t]=why
src={}
def text(f):
    if f not in src: src[f]=open('kaiserkn/src/'+f).read().split('\n')
    return src[f]
def visible(at,c):   # does the source show what happens after a yield at this call?
    m=re.match(r'(kk_\w+\.c):(\d+)',at)
    if not m: return False
    L=text(m[1]); i=int(m[2])-1
    if i>=len(L): return False
    t='\n'.join(L[i:i+(11 if c=='Kk_0066DE' else 5)]); near=L[max(0,i-12):i+12]
    if re.search(r'return (?!-1)\w+\(',L[i]): return True                                       # tail call
    if re.search(r'A86|\b(rc|k|q|y|status|st|res|ret|e|c)\b *(> 0|!= 0|== 1|\))',t): return True
    if re.search(r'pc != 0x\w+\)\s*return 0;',t): return True                                    # goes on only at one address
    M={k for k,b in re.findall(r'#define (\w+)\([^)]*\)((?:.*\\\n)*.*)','\n'.join(L)) if 'A86' in b}
    if any(re.search(r'\b'+k+r'\(\s*'+c+r'\b',x) for k in M for x in near): return True          # macro with the test inside
    if not re.search(r'\b'+c+r'\(',L[i]) and re.search(r'\b'+c+r'\((?:.*\n){0,4}.*A86','\n'.join(near)): return True
    if re.match(r'\s*(case \w+: ?)+ ?if \(\w+\(m, r\) < 0\) return -1; break;',L[i]):            # loop over segments: any other pc leaves
        return bool(re.search(r'\n\s*default: return 0;','\n'.join(L[i:i+80])))
    return False
bad=[]; known=0; o=open(Y+'/sum.txt','w'); u=open(Y+'/untried.txt','w')
for (k,cl,w,s,c),v in sorted(D.items(),key=lambda x:(x[0][1]!='real',x[0][2])):
    at=SL.get(s,'?'); why=K.get((cl,at.split(':')[0],c.split('@')[0])); x='\t'.join((cl,k,w,at,'callee '+c,v[0],why or '?')); print(x,file=o)
    if why: known+=1
    else: bad.append(x)
un=read=0
for a,(c,t) in sorted(S.items()):
    if a in T and not os.environ.get('ALL'): continue
    un+=1; at=SL.get(a,'?'); print('\t'.join(('untried','-',ids(a),at,t)),file=o)
    if visible(at,t): continue
    why=K.get(('unseen',at.split(':')[0],t)); print('\t'.join((ids(a),at,t,why or '?')),file=u)
    if why: read+=1
    else: bad.append('\t'.join(('untested','-',ids(a),at,'callee '+t,'never reached and no yield test in the source')))
if end!=need: bad.append(f'incomplete run: {end} of {need} processes ended')
if T and len(set(T)&set(S))<len(S)*0.75: bad.append('incomplete run: fewer than 75 % of the sites tried')
for x in bad: print(x)
print(f'{len(S)} call sites that can yield: {len(set(T)&set(S))} run, {un} only checked in the source; {known} known harmless (known.tsv)')
print(f'{len(bad)} findings'); sys.exit(1 if bad else 0)
