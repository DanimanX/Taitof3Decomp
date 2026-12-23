#!/usr/bin/env python3
"""left.py: open code by zone: installed since the last exec_cov.py, drafted (last 6 h), untouched. -l lists the untouched/drafted rows."""
import glob, os, re, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
I = gap.insns(); g = gap.validated(); cl = gap.tree_claims(); dr = {}
for f in glob.glob("kaiserkn/work/drafts/gaps/**/*.c", recursive=True):
    if time.time() - os.path.getmtime(f) < 6 * 3600:
        for x in gap.claims(open(f, errors="replace").read()): dr.setdefault(x, f)
Z = sorted({a >> 16 for a in I}); T = [0] * 3
for z in Z:
    o = [x for x in I if x >> 16 == z and x not in g]
    k = [sum(I[x] for x in o if x in cl), sum(I[x] for x in o if x not in cl and x in dr), sum(I[x] for x in o if x not in cl and x not in dr)]
    T = [a + b for a, b in zip(T, k)]; print(f"{z:02X}xxxx installed {k[0]:6} drafted {k[1]:6} untouched {k[2]:6}")
print(f"total {sum(I.values())}: measured ok {sum(n for a, n in I.items() if a in g)}, installed since {T[0]}, drafted {T[1]}, untouched {T[2]}")
if "-l" in sys.argv:
    for l in gap.code_rows():
        p = l.split("\t")
        if not re.fullmatch("[0-9A-F]{6}", p[0]): continue
        o = [x for x in range(int(p[0], 16), int(p[0], 16) + int(p[1]), 2) if x in I and x not in g and x not in cl]
        if o: print(p[0], sum(I[x] for x in o), os.path.relpath(dr[o[0]], "kaiserkn/work/drafts/gaps") if o[0] in dr else "-")
