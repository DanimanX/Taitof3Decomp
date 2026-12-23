#!/usr/bin/env python3
"""magic.py: constants in the C that no ROM instruction of that file explains (possible values tuned to a capture).
For each src file: every hex/decimal literal >= 0x100 outside comments, minus the numbers derivable from the ROM bytes and operands
of the instructions the file claims. Prints FILE count: line: literal."""
import glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
R = gap.G.rom; M = 0xFFFFFFFF; tot = {}
def nums(xs):
    s = set()
    for x in xs:
        i = next(gap.md.disasm(R[x:x + 24], x, 1), None)
        if i is None: continue
        b = R[x:x + i.size]; s |= {x, x + i.size}
        for k in range(0, len(b) - 1, 2):
            w = int.from_bytes(b[k:k + 2], "big"); sx = (w - 0x10000 if w & 0x8000 else w) & M
            for v in (w, sx, -sx & M, w << 16, -w & 0xFFFF, w & 0xFF, ~sx & M, ~w & 0xFFFF, (x + k + sx) & M): s.add(v)
            if k + 4 <= len(b): l = int.from_bytes(b[k:k + 4], "big"); s |= {l, -l & M, ~l & M}
        for g in re.findall(r"\$([0-9a-f]+)", i.op_str):
            v = int(g, 16); s |= {v, -v & M, -v & 0xFFFF, ~v & M, v + 2, v + 4, v + 1, v - 1}
        for sh in re.findall(r"#\$?([0-9a-f]+), d\d", i.op_str):
            n = int(sh, 16)
            if n < 32: s |= {1 << n, ~(1 << n) & M, (1 << n) - 1}
    return s
OK = {0xFFFF, 0xFFFF0000, 0xFFFFFF00, 0xFF00, 0x8000, 0x80000000, 0x7FFF, 0x7FFFFFFF, 0xFFFFFFFF, 0x10000, 0x100, 0xFF0000, 0xFF000000, 0xFFFFFF, 0x1FFFF, 0xA86, 0x410000, 0xFFFF8000, 0x276, 0x700, 0x2700}
for f in sorted(glob.glob("kaiserkn/src/kk_*.c")):
    t = open(f).read(); cl = [x for x in gap.claims(t) if x < 0x200000 and not x & 1]
    if not cl: continue
    known = nums(cl); out = []; inc = False
    for n, l in enumerate(t.splitlines(), 1):
        c = ""; k = 0
        while k < len(l):
            if inc:
                e = l.find("*/", k)
                if e < 0: break
                inc = False; k = e + 2
            else:
                e = l.find("/*", k)
                if e < 0: c += l[k:]; break
                c += l[k:e]; inc = True; k = e + 2
        c = c.split("//")[0]
        for h in re.findall(r"\b(0x[0-9A-Fa-f]+|\d{3,})[uUlL]*\b", c):
            v = int(h, 0)
            if v < 0x100 or v in OK or v in known: continue
            if any((v + d) & M in known for d in (-6, -4, -3, -2, -1, 1, 2, 3, 4, 6)): continue
            out.append((n, h, l.strip()[:110]))
    if out: tot[f] = out
for f, o in sorted(tot.items(), key=lambda t: -len(t[1])):
    print(os.path.basename(f), len(o)); [print(f"   {n}: {h}  | {l}") for n, h, l in (o if "-v" in sys.argv else o[:3])]
print(len(tot), "files,", sum(len(o) for o in tot.values()), "literals")
