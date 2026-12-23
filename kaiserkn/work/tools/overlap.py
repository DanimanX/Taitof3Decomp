"""overlap.py [--write]: listed instructions that overlap. --write: those the ROM never runs, inside one that it does run (rom_cov.txt),
go to kaiserkn/work/false_decode.tsv and stop counting as code (they are operand words of a false entry point)."""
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

if "--write" in sys.argv:
    rom = {int(l.split()[0], 16) for l in open("kaiserkn/work/rom_cov.txt") if l.strip() and l[0] != "#"}
    old = {l for l in open(gap.FD)} if gap.os.path.exists(gap.FD) else set()
    new = {f"{x:06X}\tinside {a:06X}\n" for a, k in I.items() if a in rom for x in range(a + 2, a + k, 2) if x in I and x not in rom}
    gap.put(gap.FD, "".join(sorted(old | new))); print("false decodes:", len(old | new))
