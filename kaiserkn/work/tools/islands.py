#!/usr/bin/env python3
"""islands.py [LIMIT_HEX]: code in no list, found without any reference. Every unlisted word of the ROM is classified as code or data with a
two-state model (Viterbi): code = valid 68020 instructions with the opcode/extension frequencies of the listed code, data = the word
frequencies and repetition of the unlisted space. Writes kaiserkn/work/islands.tsv: START, bytes, score (bits), how it ends, first instructions."""
import collections, glob, math, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
R = gap.G.rom; LIM = int(next((a for a in sys.argv[1:] if a[0] != "-"), "A0000"), 16)
w = lambda a: int.from_bytes(R[a:a + 2], "big")
NC = {l[:6] for l in open("kaiserkn/work/not_code.tsv")}      # rows that start in data: what lies behind may be code
I = gap.insns(); sp = bytearray(len(R))
for l in gap.code_rows():
    p = l.split("\t")
    if re.fullmatch("[0-9A-F]{6}", p[0]) and p[0] not in NC: a = int(p[0], 16); sp[a:a + int(p[1])] = b"\1" * int(p[1])
for f in [] if "-nodata" in sys.argv else glob.glob("kaiserkn/src/kk_*.c"):   # -nodata: test the DATA marks too
    for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read()):
        s, e = int(s, 16), int(e, 16) + 1; sp[s:e] = b"\2" * (e - s)
for a, n in I.items(): sp[a:a + n] = b"\3" * n
op, ext, bi, dat = (collections.Counter() for _ in range(4)); nx = 0
key = lambda a: w(a) & 0xFF00 if w(a) >> 12 == 6 or w(a) >> 12 == 7 else w(a)
for a, n in I.items():
    op[key(a)] += 1
    for k in range(2, n, 2): ext[w(a + k)] += 1; nx += 1
for a in range(0x400, 0xA0000, 2):
    if not sp[a]: dat[w(a)] += 1
no, nd = sum(op.values()), sum(dat.values())
lg = math.log2
def P(c, n, v, al=0.3): return (c[v] + al * 65536 * 2 ** -16 * 1.0) / (n + al * 65536)
# data: mixture of the global word frequency and "same as one of the 8 words before"
def pd(a):
    r = sum(w(a - k) == w(a) for k in range(2, 18, 2)) / 8
    return lg(0.7 * P(dat, nd, w(a)) + 0.3 * r + 1e-9)
def ins(x):
    i = next(gap.md.disasm(R[x:x + 24], x, 1), None)
    return None if i is None or i.mnemonic.startswith((".", "dc")) or i.size < 2 else i
def stops(i): return i.mnemonic.split(".")[0] in ("bra", "jmp", "rts", "rte")
IN, OUT = -14.0, 0.0        # cost of starting an island
rows = []
x = 0x400
while x < LIM:
    if sp[x]: x += 2; continue
    e = x
    while e < LIM and not sp[e]: e += 2
    # score of the best island starting at each word: best[a] = gain of being code from a on, ending at a terminator or at listed code
    best, nxt = {}, {}
    for a in range(e - 2, x - 2, -2):
        i = ins(a)
        if i is None or a + i.size > e: continue
        t = re.fullmatch(r"(?:d\d, )?\$([0-9a-f]+)(?:\.[wl]|\(pc\))?", i.op_str); m = i.mnemonic.split(".")[0]; bonus = 0
        if t and (m in ("jsr", "jmp", "bsr", "bra") or m.startswith("db") or (m[0] == "b" and len(m) == 3)):
            t = int(t[1], 16)
            if t & 1 or t >= 0xA0000 or sp[t] in (1, 2): continue          # into the middle of an instruction or into data
            bonus = 8 if t in I else 0
        g = lg(P(op, no, key(a)) / (256 if key(a) != w(a) else 1)) + sum(lg(0.5 * P(ext, nx, w(a + k)) + 0.5 / 65536) for k in range(2, i.size, 2)) + bonus - sum(pd(a + k) for k in range(0, i.size, 2))
        n = a + i.size; c = []
        if stops(i): c.append((g, None))
        if n == e and n < len(sp) and sp[n] == 3 and n in I: c.append((g + 4, None))
        if n in best: c.append((g + best[n], n))
        if c: best[a], nxt[a] = max(c, key=lambda t: t[0])
    # non-overlapping islands of highest total score
    S = {e: (0, None)}
    for a in range(e - 2, x - 2, -2):
        S[a] = (S[a + 2][0], None)
        if a in best and best[a] + IN > 0:
            n, q = a, a
            while n is not None: q, n = n, nxt[n]
            q += ins(q).size
            if best[a] + IN + S[q][0] > S[a][0]: S[a] = (best[a] + IN + S[q][0], q)
    a = x
    while a < e:
        q = S[a][1]
        if q is None: a += 2; continue
        d, k = [], a
        while k < q and len(d) < 4: i = ins(k); d.append(f"{i.mnemonic} {i.op_str}".strip()); k += i.size
        rows.append((a, q - a, best[a], "joins" if q == e and q in I else "end", " ; ".join(d))); a = q
    x = e
rows = [r for r in rows if "-all" in sys.argv or r[2] > 14]
open("kaiserkn/work/islands.tsv", "w").write("".join(f"{a:06X}\t{n}\t{s:.0f}\t{k}\t{d}\n" for a, n, s, k, d in rows))
print(len(rows), "islands,", sum(r[1] for r in rows), "bytes; unlisted space:", sum(1 for a in range(0x400, LIM, 2) if not sp[a]) * 2, "bytes")
for lo, hi in ((14, 20), (20, 30), (30, 60), (60, 1e9)): q = [r for r in rows if lo < r[2] <= hi]; print(f"  score {lo}-{hi:g}: {len(q)} islands {sum(r[1] for r in q)} B")
