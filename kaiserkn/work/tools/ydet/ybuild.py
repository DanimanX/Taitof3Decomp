"""ybuild.py [OUT]: build the yield detector. DRAFTS=file.c,.. replaces kk_ files of the same name (control)."""
import sys,os,glob,subprocess,re,bisect
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'kaiserkn/work/tools'); import gap
Z='kaiserkn/work/tools/ydet'; T='build/ydet'; os.makedirs(T+'/o',exist_ok=True); os.makedirs(T+'/src',exist_ok=True); out=sys.argv[1] if len(sys.argv)>1 else T+'/ydet'
F=['-std=gnu11','-O1','-g1','-w','-fno-inline','-fno-ipa-cp','-fno-ipa-icf','-fno-ipa-sra','-fno-partial-inlining','-fno-optimize-sibling-calls','-no-pie','-fno-pie','-finstrument-functions',*gap.IQ]
rep={}
for d in filter(None,os.environ.get('DRAFTS','').split(',')): rep[re.search(r'kk_\w{6}',d)[0]]=d
H=max(os.path.getmtime(f) for f in glob.glob('include/*.h')+glob.glob('kaiserkn/include/*.h')+['kaiserkn/src/kk_auto.h'])
def cc(f):
    b=os.path.basename(f)[:-2]; src=rep.get(b,f); o=f'{T}/o/{b}{"_ctl" if b in rep else ""}.o'
    c=src if b in rep else f'{T}/src/{b}.c'; d=open(src,'rb').read()      # the build and ysum.py use this copy: the live file may change during a run
    new=b not in rep and (not os.path.exists(c) or open(c,'rb').read()!=d)
    if new: open(c,'wb').write(d)
    if new or not os.path.exists(o) or os.path.getmtime(o)<max(os.path.getmtime(c),H): subprocess.run(['cc',*F,'-c',c,'-o',o],check=True)
    return o
with ThreadPoolExecutor(6) as ex: O=list(ex.map(cc,sorted(glob.glob('kaiserkn/src/kk_*.c'))))
ar=out+'.a'
if os.path.exists(ar): os.remove(ar)
subprocess.run(['ar','rcs',ar,*O],check=True)
D=[x for x in gap.DEFS if 'GAME_ROM' in x]
def link(tab,ret=[]):
    open(out+'_tab.c','w').write('#include <stdint.h>\ntypedef struct{uint32_t fn; uint8_t may;}yfn_t;\nconst yfn_t yd_tab[60000]={'+','.join('{0x%xu,%d}'%x for x in tab)+'};\nconst int yd_n=%d;\n'%len(tab)+'const yfn_t yd_ret[60000]={'+','.join('{0x%xu,%d}'%x for x in ret)+'};\nconst int yd_rn=%d;\n'%len(ret))
    subprocess.run(['cc','-std=gnu11','-O1','-g1','-w','-no-pie','-fno-pie',*gap.IQ,*D,'-DGAME_INC="../kaiserkn/tests/fn_auto.inc"','-DGAME_HDR="../kaiserkn/src/kk_auto.h"','-o',out,Z+'/ydet.c',out+'_tab.c','-Wl,--whole-archive',ar,'-Wl,--no-whole-archive','build/libf3.a','-lm'],check=True)
def graph():
    fn={}; cur=None; ret=[]; pend=[]; P=subprocess.Popen(['objdump','-d','--no-show-raw-insn',out],stdout=subprocess.PIPE,text=True)
    for l in P.stdout:
        m=re.match(r'([0-9a-f]+) <([^>]+)>:',l)
        if m: cur=fn.setdefault(int(m[1],16),[m[2],0,[]]); pend=[]; continue
        m=re.match(r' *([0-9a-f]+):\s+(\S+)\s*(.*)',l)
        if not m or cur is None: continue
        if pend:
            k=re.match(r'w0, w(19|2[0-8])\b',m[3]) if m[2]=='mov' else None; c=re.match(r'w0, #(\S+)',m[3]) if m[2]=='mov' else None
            if k: ret.append((pend[0],int(k[1])-19)); pend=[]
            elif c: v=int(c[1],16)&0xFFFFFFFF; ret.append((pend[0],10 if v==0 else 11 if v==0xFFFFFFFF else 99)); pend=[]
            elif m[2]=='ret' or re.match(r'(x|w)0,',m[3]) and m[2]!='ldp': pend=[]
        if m[2]=='mov' and re.search(r'#0xa86\b',m[3]): cur[1]=1
        elif m[2] in('bl','b'):
            t=re.match(r'([0-9a-f]+) <([^>+]+)>',m[3])
            if t:
                cur[2].append((int(m[1],16)+4,int(t[1],16)))
                if t[2]=='__cyg_profile_func_exit': pend=[int(m[1],16)+4]
    return fn,sorted(ret)
link([]); fn,ret=graph()
NOT=re.compile(r'(__cyg|yd_|yflag|yexit|yt$|yidx|ymay|main|tf_main|_|printf|siglong)')
for a_ in fn:
    if NOT.match(fn[a_][0]): fn[a_][1]=0; fn[a_][2]=[]
rev={}
for a,x in fn.items():
    for _,t in x[2]: rev.setdefault(t,set()).add(a)
def close(st):
    M=set(st); st=list(st)
    while st:
        for c in rev.get(st.pop(),()):
            if c not in M: M.add(c); st.append(c)
    return M
org={a for a,x in fn.items() if x[1]}; may=close(org); KILL=('Kk_000B56','Kk_000B98')   # these only leave when a task removes itself
frc=close({a for a in org if fn[a][0] not in KILL})
link([(a,(1 if a in may else 0)|(2 if a in frc and fn[a][0]!='Kk_0066DE' else 0)) for a in sorted(fn)],ret)
fn2,_=graph(); assert sorted(fn2)==sorted(fn),'layout moved'
may=frc
with open(out+'.sites','w') as o:
    for a,x in fn2.items():
        for s,t in x[2]:
            if t in may and t in fn2: o.write(f'{s:x}\t{x[0]}\t{fn2[t][0]}\n')
with open(out+'.fns','w') as o:
    for a,x in sorted(fn2.items()): o.write(f'{a:x}\t{x[0]}\t{int(a in may)}\n')
print(len(fn),'functions,',len(may),'may yield')
