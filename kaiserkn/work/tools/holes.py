#!/usr/bin/env python3
"""holes.py [MAX=80]: unlisted, unmarked runs of up to MAX bytes that touch listed code (either side), with their decoding.
Every one must be either code (add to extra_code.tsv) or data (DATA mark in the C, or a line in holes_data.tsv: START END reason)."""
import glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
MAX = int(sys.argv[1]) if len(sys.argv) > 1 else 80
R = gap.G.rom; I = gap.insns(); sp = bytearray(0xA0002)
for a, n in I.items():
    if a < 0xA0000: sp[a:a + n] = b"\3" * n
for s, e in gap.data_ranges():
    for x in range(s, min(e + 1, 0xA0000)): sp[x] = sp[x] or 2
H = "kaiserkn/work/holes_data.tsv"
if os.path.exists(H):
    for l in open(H):
        if l[0] != "#": s, e = (int(x, 16) for x in l.split("\t")[:2]); sp[s:e] = b"\2" * (e - s)
x = 0xC0; k = t = 0
while x < 0xA0000:
    if sp[x]: x += 1; continue
    e = x
    while e < 0xA0000 and not sp[e]: e += 1
    if e - x <= MAX and (sp[x - 1] == 3 or sp[e] == 3):
        d, a = [], x
        while a < e and len(d) < 7:
            i = next(gap.md.disasm(R[a:a + 16], a, 1)); d.append(f"{i.mnemonic} {i.op_str}".strip() + ("" if a + i.size <= e else " (!)")); a += i.size
        p = {0: "-", 2: "D", 3: "C"}; print(f"{x:06X}\t{e:06X}\t{e - x}\t{p[sp[x - 1]]}{p[sp[e]]}\t{R[x:min(e, x + 12)].hex()}\t" + " ; ".join(d)[:120]); k += 1; t += e - x
    x = e
print(k, "holes", t, "bytes")
