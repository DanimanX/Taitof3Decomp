"""yent.py SUM OUT: routines that hold the untried sites of SUM, each with every address at which its C can be entered"""
import re,sys
F=set()
for l in open(sys.argv[1]):
    p=l.rstrip('\n').split('\t')
    if p[0]=='untried' and (m:=re.match(r'kk_(\w{6})',p[3])): F.add(m[1])
with open(sys.argv[2],'w') as o:
    for f in sorted(F):
        t=re.sub(r'/\*.*?\*/','',open(f'kaiserkn/src/kk_{f}.c').read(),flags=re.S); E={int(f,16)}
        for m in re.finditer(r'switch \((?:\(uint32_t\) ?)?(?:r->pc|pc|entry)\) \{',t):
            d=1;i=m.end()
            while d and i<len(t): d+=(t[i]=='{')-(t[i]=='}'); i+=1
            E|={int(x,16) for x in re.findall(r'case 0x0*([0-9A-Fa-f]+)u?',t[m.end():i])}
        E|={int(x,16) for x in re.findall(r'(?:pc|entry) == 0x0*([0-9A-Fa-f]+)u?',t)}
        o.write(f+' '+' '.join('%X'%x for x in sorted(E-{0,0xA86}))+'\n')
print(len(F),'routines with untried sites')
