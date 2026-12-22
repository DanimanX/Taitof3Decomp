#!/usr/bin/env python3
"""outside.py [--add]: real code that no list spans (functions.tsv, extra_code.tsv, DATA marks). Starts from every listed
instruction and follows, until nothing new appears: fall-through, branches, direct calls, word jump tables
(jmp T(pc,dn.w) with offsets from T), CPU-AI weight tables (16 words + handler.l, 0x24 bytes), and tables of long code
pointers / code pointers in immediates (these two only if the target decodes as clean code to its end; marked 'ptr').
Writes kaiserkn/work/outside_gaps.tsv (START, END, bytes, not validated bytes, how it was reached); --add appends to extra_code.tsv."""
import collections, glob, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
R = gap.G.rom; LIM = 0xA0000
good = {int(x, 16) for x in open("kaiserkn/work/exec_good.txt").read().split()}
w = lambda a: int.from_bytes(R[a:a + 2], "big")
L = lambda a: int.from_bytes(R[a:a + 4], "big")
base = gap.insns(); sp = bytearray(0x200000)         # 1 = listed span, 2 = DATA, 3 = first byte of a listed instruction
for l in gap.code_rows():
    p = l.split("\t")
    if re.fullmatch("[0-9A-F]{6}", p[0]): a = int(p[0], 16); sp[a:a + int(p[1])] = b"\1" * int(p[1])
for a in base: sp[a] = 3
for f in glob.glob("kaiserkn/src/kk_*.c"):
    for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read()):
        s, e = int(s, 16), int(e, 16) + 1; sp[s:e] = b"\2" * (e - s)
for l in open("kaiserkn/work/not_code.tsv"):
    if re.match("[0-9A-F]{6}\t", l) and sp[int(l[:6], 16)] == 0: sp[int(l[:6], 16)] = 2
C = {}
def ins(x):
    if x not in C:
        i = next(gap.md.disasm(R[x:x + 24], x, 1), None)
        C[x] = None if i is None or i.mnemonic.startswith((".", "dc")) else i
    return C[x]
OKM = set("move movea moveq movem lea pea jsr jmp bsr bra rts rte tst cmp cmpi cmpa cmpm add addi adda addq sub subi suba subq and andi or ori eor eori clr neg not ext extb swap lsl lsr asl asr rol ror btst bset bclr bchg mulu muls divu divs divsl divul exg dbra dbf st sf seq sne spl smi scc scs sge sgt sle slt trap link unlk negx addx subx roxl roxr bfextu bfexts bfins".split())
def stop(m): return m in ("bra", "jmp", "rts", "rte", "rtr", "stop", "illegal")
def target(i):
    m = i.mnemonic.split(".")[0]; g = re.fullmatch(r"(?:d\d, )?\$([0-9a-f]+)(?:\.[wl]|\(pc\))?", i.op_str)
    if g and (m in ("jsr", "jmp", "bsr", "bra") or m.startswith("db") or (m[0] == "b" and len(m) == 3)): return int(g[1], 16)
def clean(x):
    """the code at x decodes cleanly up to its end or up to a listed instruction"""
    n = 0
    while n < 400:
        if sp[x] == 3: return n >= 1
        if sp[x]: return False
        i = ins(x)
        if i is None: return False
        m = i.mnemonic.split(".")[0]; t = target(i)
        if m not in OKM and not (m[0] == "b" and len(m) == 3): return False
        if w(x) == 0 or (m == "ori" and re.search(r"#\$[0-9a-f]+, (\(a\d\)|-\(a\d\)|\(a\d\)\+|d\d)$", i.op_str) and i.mnemonic.endswith("b")): return False
        if t is not None and (t & 1 or not 0x100 <= t < LIM or sp[t] in (1, 2) or (sp[t] == 0 and ins(t) is None)): return False
        n += 1
        if stop(m): return n >= 2 or m == "rts"
        x += i.size
    return False
seen, src, todo, bad, ptr = {}, {}, [], [], {}
def push(x, why):
    if 0x400 <= x < LIM and not x & 1 and x not in seen and sp[x] == 0: todo.append((x, why)); src.setdefault(x, why)
def edges(x, i):
    m = i.mnemonic.split(".")[0]; t = target(i)
    if t is not None: push(t, f"{m} {x:06X}")
    if w(x) == 0x4EFB and w(x + 2) >> 8 in (0, 0x10, 0x20, 0x30, 0x40):                    # word offsets from the table
        d = w(x + 2) & 255; b = x + 2 + (d - 256 if d > 127 else d); lim = LIM; k = 0
        while b + 2 * k < lim and k < 300:
            v = w(b + 2 * k); y = b + ((v ^ 0x8000) - 0x8000)
            if y & 1 or v == 0 or y < 0x400: break
            if y > b: lim = min(lim, y)
            push(y, f"table {b:06X}"); k += 1
    for g in re.findall(r"\$([0-9a-f]{4,6})(?=\(pc|\.l|, |$|\()", i.op_str):
        b = int(g, 16)
        if b & 1 or not 0x400 <= b < LIM: continue
        if m == "lea" and 0x29000 <= x < 0x3D000:                                            # AI weight table
            k = 0
            while k < 40 and 0x400 <= L(b + 0x24 * k + 0x20) < LIM and not L(b + 0x24 * k + 0x20) & 1 and all(w(b + 0x24 * k + 2 * j) <= 0xFF for j in range(16)):
                push(L(b + 0x24 * k + 0x20), f"weights {b:06X}"); k += 1
            if k: continue
        k = 0
        while k < 300 and 0x400 <= (y := L(b + 4 * k)) < LIM and not y & 1 and (sp[y] == 3 or y in seen or clean(y)): k += 1
        if k >= 2:
            for j in range(k):
                y = L(b + 4 * j)
                if sp[y] == 0: push(y, f"ptr table {b:06X}")
    if m in ("move", "movea", "lea", "pea") and (g := re.match(r"#?\$([0-9a-f]{4,6})(?:\.l|\(pc\))?(?:, |$)", i.op_str)):
        y = int(g[1], 16)
        if 0x400 <= y < LIM and not y & 1 and sp[y] == 0 and y not in seen and (i.size >= 6 or "(pc)" in i.op_str) and clean(y): push(y, f"ptr {x:06X}")
for a in base: edges(a, ins(a)) if ins(a) else None
for a, n in base.items():                                                                    # fall-through out of a span
    i = ins(a)
    if i and not stop(i.mnemonic.split(".")[0]) and target(i) != 0x22B2 and sp[a + n] == 0 and clean(a + n): push(a + n, f"after {a:06X}")
while todo:
    x, why = todo.pop()
    while x not in seen and 0x400 <= x < LIM and sp[x] == 0:
        i = ins(x)
        if i is None: bad.append((x, why)); break
        seen[x] = i.size; edges(x, i); src.setdefault(x, why)
        if stop(i.mnemonic.split(".")[0]) or target(i) == 0x22B2: break
        x += i.size
runs = []
for a in sorted(seen):
    if runs and a <= runs[-1][1]: runs[-1][1] = max(runs[-1][1], a + seen[a]); runs[-1][2].append(a)
    else: runs.append([a, a + seen[a], [a]])
with open("kaiserkn/work/outside_gaps.tsv", "w") as fo:
    for s, e, l in runs:
        why = next((src[a] for a in l if not src[a].startswith("ptr")), src[l[0]])
        fo.write(f"{s:06X}\t{e:06X}\t{sum(seen[a] for a in l)}\t{sum(seen[a] for a in l if a not in good)}\t{why}\n")
z = collections.Counter(a >> 16 for a in seen for _ in range(seen[a]))
print(f"code in no list: {sum(seen.values())} bytes in {len(runs)} runs; not validated {sum(seen[a] for a in seen if a not in good)}; "
      f"stops at a bad decode: {len(bad)}", [f"{x:06X} ({y})" for x, y in bad[:12]])
print("by bank:", " ".join(f"{k:02X}:{v}" for k, v in sorted(z.items())))
if "--add" in sys.argv:
    with open("kaiserkn/work/extra_code.tsv", "a") as fo: fo.writelines(f"{s:06X}\t{e - s}\tEXTRA\n" for s, e, l in runs)
