#!/usr/bin/env python3
"""outside.py: real code that functions.tsv does not span. Follows fall-through, branches and direct calls (and the
addresses pushed as return addresses) from every counted instruction; writes kaiserkn/work/outside_gaps.tsv
(START, END, bytes, not validated bytes, one source instruction). --add appends the new runs to extra_code.tsv."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
rom = gap.G.rom; SZ = len(rom)
good = {int(x, 16) for x in open("kaiserkn/work/exec_good.txt").read().split()}
data = []
import glob
for f in glob.glob("kaiserkn/src/kk_*.c"):
    data += [(int(s, 16), int(e, 16)) for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read())]
isdata = lambda x: any(s <= x <= e for s, e in data)
base = gap.insns(); spans = set()
for a, n in base.items():
    for k in range(0, n, 2): spans.add(a + k)
C = {}
def ins(x):
    if x not in C: C[x] = next(iter(gap.md.disasm(rom[x:x + 24], x)), None)
    return C[x]
END = ("rts", "rte", "rtr", "jmp", "bra", "stop", "illegal")
# only instructions that really run (validated) are trusted as sources; new code is then followed statically
seen, src = {}, {}
todo = [(a, a) for a in base if a in good]
while todo:
    x, s = todo.pop()
    if x in seen or x & 1 or not 0x400 <= x < min(SZ, 0x100000) or isdata(x): continue
    i = ins(x)
    if i is None or i.mnemonic.startswith("."): continue
    seen[x] = i.size; src.setdefault(x, s)
    m = i.mnemonic.split(".")[0]; nx = x + i.size
    t = None
    g = re.fullmatch(r"(?:d\d, )?\$([0-9a-f]+)(?:\.[lw]|\(pc\))?", i.op_str)
    if g and (m in ("jsr", "jmp", "bsr", "bra") or m[0] == "b" and len(m) == 3 or m.startswith("db")): t = int(g[1], 16)
    if t is not None: todo.append((t, x))
    if m == "jsr" and t == 0x22B2:  # inline string after the call
        continue
    if m not in END: todo.append((nx, x))
out = sorted(a for a in seen if a not in spans)
runs = []
for a in out:
    if runs and a <= runs[-1][1]: runs[-1][1] = max(runs[-1][1], a + seen[a]); runs[-1][2].append(a)
    else: runs.append([a, a + seen[a], [a]])
tot = bad = 0
with open("kaiserkn/work/outside_gaps.tsv", "w") as fo:
    for s, e, l in runs:
        n = sum(seen[a] for a in l); b = sum(seen[a] for a in l if a not in good); tot += n; bad += b
        fo.write(f"{s:06X}\t{e:06X}\t{n}\t{b}\t{src[l[0]]:06X}\n")
print(f"code outside functions.tsv: {tot} bytes in {len(runs)} runs; {tot - bad} validated, {bad} not validated")
if "--add" in sys.argv:
    with open("kaiserkn/work/extra_code.tsv", "a") as fo: fo.writelines(f"{s:06X}\t{e - s}\tEXTRA\n" for s, e, l in runs)
