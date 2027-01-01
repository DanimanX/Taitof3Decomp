#!/usr/bin/env python3
"""exec_cov.py [--pct]: VALIDATED instruction coverage of pbobble3. An instruction of a function
(functions.tsv minus not_code.tsv, minus proven DATA ranges) counts only when its address is on a C
line that the passing full test really executed (gcov), in test entries without undecompiled pairs.
Writes pbobble3/work/exec_gaps.tsv (ADDR, missing bytes, span, file, C claimed but never run bytes)
and pbobble3/work/gcov_exec.tsv (routine credit for coverage_game.py). ~5 min the first time."""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
# one run at a time and no installs meanwhile; the commit loop already holds the lock on fd 8
VL = "pbobble3/work/night/.vlock"
if not (os.path.exists("/proc/self/fd/8") and os.path.realpath("/proc/self/fd/8") == os.path.realpath(VL)):
    LK = gap.Lock(VL); LK.__enter__()
B = "build/pb_cov"; os.makedirs(B + "/j", exist_ok=True)
fs = sorted(glob.glob("pbobble3/src/pb_*.c"))
names = {os.path.basename(f)[:-2] for f in fs}
for f in glob.glob(B + "/*.gcda"): os.remove(f)
for f in glob.glob(B + "/pb_*.o"):
    if os.path.basename(f)[:-2] not in names: os.remove(f)
def comp(f):
    o = f"{B}/{os.path.basename(f)[:-2]}.o"
    if not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(f):
        c = subprocess.run(["cc", "-std=c11", "-O0", "-w", "--coverage", *gap.IQ, "-c", f, "-o", o], capture_output=True, text=True)
        if c.returncode: sys.exit(c.stderr[:2000])
    return o
with ThreadPoolExecutor(7) as ex: objs = list(ex.map(comp, fs))
if os.path.exists(B + "/a.a"): os.remove(B + "/a.a")
subprocess.run(["ar", "rcs", B + "/a.a", *objs], check=True)
if gap.fulltest(): sys.exit("full test fails: no credit")
skip = set(re.findall(r"fn: (.*?)\s+\d+/\s*\d+ calls bit-exact \([1-9]\d* undecompiled", open("pbobble3/work/fulltest.out", errors="replace").read()))
inc = [l for l in open(gap.INC) if not any(f'"{s}"' in l for s in skip)]
open(B + "/fn_auto.inc", "w").writelines(inc)
R = os.getcwd()
c = subprocess.run(["cc", "-std=c11", "-O1", "-w", "--coverage", *gap.IQ, *gap.DEFS, f'-DGAME_INC="{R}/{B}/fn_auto.inc"',
                    '-DGAME_HDR="../pbobble3/src/pb_auto.h"', "-o", B + "/t", "tests/test_fn.c", B + "/a.a", "build/libf3.a"], capture_output=True, text=True)
if c.returncode: sys.exit(c.stderr[-2000:])
with open(B + "/t.out", "wb") as fo: subprocess.run([B + "/t"], stdout=fo, stderr=subprocess.DEVNULL, timeout=3400)
if "fn: PASS (0 failing" not in open(B + "/t.out", errors="replace").read()[-300:]: sys.exit("instrumented test fails")
good = set(); gap.multipath(0, 0)     # built once, before the threads (capstone is not thread-safe)
def cov(f):
    n = os.path.basename(f)[:-2]
    if not os.path.exists(f"{B}/{n}.gcda"): return set()
    out = subprocess.run(["gcov", "-t", f"{B}/{n}.o"], capture_output=True, text=True, errors="replace").stdout
    ex = {}; on = False
    for l in out.splitlines():
        p = l.split(":", 2)
        if len(p) != 3: continue
        if p[1].strip() == "0" and p[2].startswith("Source:"): on = p[2].endswith(os.path.basename(f))
        elif on and p[1].strip().isdigit(): ex.setdefault(int(p[1]), p[0].strip())
    return gap.executed_claims(open(f).read(), ex)
with ThreadPoolExecutor(7) as e2:
    for s in e2.map(cov, fs): good |= s
data = [(int(s, 16), int(e, 16)) for f in fs for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read())]
nc = {int(l.split()[0], 16) for l in open("pbobble3/work/not_code.tsv") if l.strip() and l[0] != "#"}
cl = gap.tree_claims(); tot = ok = 0; rows = []; ver = []; B1 = [set(), set()]; OPEN = set()   # unique bytes: Ghidra list / all; bytes of any open instruction
nf = len(open("pbobble3/work/functions.tsv").readlines()); xt = xk = 0
for k, l in enumerate(gap.code_rows()):
    p = l.split("\t")
    if not re.fullmatch(r"[0-9A-F]{6}", p[0]) or int(p[0], 16) in nc: continue
    a = int(p[0], 16); t = g = u = 0
    for i in gap.walk(a, int(p[1]), sorted(data)):
        t += i.size; r = range(i.address, i.address + i.size); B1[k >= nf].update(r)
        if i.address not in good: OPEN.update(r)
        if i.address in good: g += i.size
        elif i.address in cl: u += i.size
    tot += t; ok += g
    if k >= nf: xt += t; xk += g
    if g and k < nf: ver.append(p[0])
    if t > g: rows.append((t - g, p[0], t, f"pbobble3/src/pb_{p[0]}.c" if f"pb_{p[0]}" in names else "-", u))
rows.sort(reverse=True)
open("pbobble3/work/exec_good.txt.tmp", "w").write("\n".join(f"{x:06X}" for x in sorted(good)) + "\n"); os.replace("pbobble3/work/exec_good.txt.tmp", "pbobble3/work/exec_good.txt")
open("pbobble3/work/exec_gaps.tsv", "w").writelines(f"{a}\t{g}\t{t}\t{f}\t{u}\n" for g, a, t, f, u in rows)
open("pbobble3/work/gcov_exec.tsv", "w").writelines(["# routine whose C ran in the passing full test (exec_cov.py)\n"] + [v + "\n" for v in ver])
B1[1] -= B1[0]; xt, xk = len(B1[1]), len(B1[1] - OPEN); tot = len(B1[0]) + xt; ok = len(B1[0] - OPEN) + xk     # rows overlap: count each byte once
print(f"code in Ghidra functions: {ok - xk}/{tot - xt} = {int(1e4 * (ok - xk) / (tot - xt)) / 100:.2f}  code outside them: {xk}/{xt} validated")
print(f"validated instruction bytes: {ok}/{tot} = {int(1e4 * ok / tot) / 100:.2f}%; {len(rows)} routines with gaps ({tot - ok} B), "
      f"{sum(r[4] for r in rows)} B of them translated but never run; {len(skip)} test entries with undecompiled pairs left out; routines run: {len(ver)}")
