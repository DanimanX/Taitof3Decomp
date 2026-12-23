import sys; sys.path.insert(0,"kaiserkn/work/tools"); import gap
I=gap.insns(); g=gap.validated(); n=0
for a,k in sorted(I.items()):
    for x in range(a+2,a+k,2):
        if x in I:
            n+=1
            if n<60: i=next(gap.md.disasm(gap.G.rom[a:a+24],a,1)); print(f"{a:06X} {i.mnemonic} {i.op_str} [{a in g}] overlaps {x:06X} [{x in g}]")
c=set()
for a,k in I.items(): c|=set(range(a,a+k,2))
v=set()
for a,k in I.items():
    if a in g: v|=set(range(a,a+k,2))
print("overlaps",n,"| unique code bytes",len(c)*2,"validated",len(v)*2,f"= {100*len(v)/len(c):.2f}%")
