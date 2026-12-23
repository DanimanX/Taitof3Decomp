#!/usr/bin/env python3
"""rom_cov.py [-n]: instruction coverage of kaiserkn that depends on no source comment. rom_run (Musashi) executes the ROM from the plain
`pre` state of every registered capture; an address is "ROM-run" when it runs in a pair where the C translation and the ROM end equal.
-n: only the tables again, from the last run. Output: kaiserkn/work/rom_cov.txt (addresses), kaiserkn/work/rom_gaps.tsv (runs of
instructions that only the comment metric, exec_good.txt, credits: START, bytes, files that claim them, captures of those files that do
not run entirely), build/rom_cov/pairs.txt (every entry with pairs that could not be compared).
Needs Musashi, which is not in this repository: git clone https://github.com/kstenerud/Musashi, checkout 313ebf1, and give its folder in
MUSASHI=... (m68kops.c is generated on the first run)."""
import glob, os, re, subprocess, sys
from collections import Counter, defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gap
T = os.environ.get("ROMCOV_OUT", "build/rom_cov"); M = os.environ.get("MUSASHI", "kaiserkn/work/drafts/gaps/z2/mus"); J = 6; os.makedirs(T, exist_ok=True)
if "-n" not in sys.argv:
    if not os.path.exists(M + "/m68kcpu.c"): sys.exit(f"no Musashi in {M}: see the comment at the top")
    if not os.path.exists(M + "/m68kops.c"):
        subprocess.run(["cc", "-w", "-o", T + "/m68kmake", M + "/m68kmake.c"], check=True)
        subprocess.run([os.path.abspath(T + "/m68kmake"), ".", "m68k_in.c"], cwd=M, check=True, stdout=subprocess.DEVNULL)
    for f in ("m68kcpu", "m68kops", "m68kdasm", "softfloat/softfloat"):
        o = f"{T}/{os.path.basename(f)}.o"
        if not os.path.exists(o): subprocess.run(["cc", "-O2", "-w", "-I", M, "-c", f"{M}/{f}.c", "-o", o], check=True)
    if os.path.exists(T + "/o.a"): os.remove(T + "/o.a")
    subprocess.run(["ar", "rcs", T + "/o.a", *gap.objs()], check=True)
    c = subprocess.run(["cc", "-std=gnu11", "-O2", "-w", *gap.IQ, *[d for d in gap.DEFS if "GAME_ROM" in d], "-I", M,
                        '-DGAME_INC="../kaiserkn/tests/fn_auto.inc"', '-DGAME_HDR="../kaiserkn/src/kk_auto.h"', "-o", T + "/rom_run",
                        "kaiserkn/work/tools/rom_run.c", *[f"{T}/{x}.o" for x in ("m68kcpu", "m68kops", "m68kdasm", "softfloat")],
                        T + "/o.a", "build/libf3.a", "-lm"], capture_output=True, text=True)
    if c.returncode: sys.exit(c.stderr[-2000:])
    ps = [subprocess.Popen(f"nice {T}/rom_run {k} {J} 2>/dev/null | head -c 60000000 > {T}/part{k}.txt", shell=True) for k in range(J)]
    for p in ps: p.wait()
seen = {}; E = defaultdict(list); tot = Counter()
for k in range(J):
    t = open(f"{T}/part{k}.txt").read().split("\n")
    if "END" not in t[-2:]: sys.exit(f"part {k} did not finish")
    for l in t:
        if l.startswith("A "): _, a, n = l.split(" ", 2); seen.setdefault(int(a, 16), n)
        elif l.startswith("E "):
            n, v, c, w = l[2:].split("\t"); v = [int(x) for x in v.split()]
            for x, y in zip(("pairs", "equal", "frame", "undec", "differ", "limit"), v): tot[x] += y
            tot["entries"] += 1; tot["whole"] += v[0] == v[1]; tot["none"] += v[1] == 0
            m = re.search(r"0x(\w{6})", n)
            if v[0] != v[1] or not v[0]: E[m[1] if m else "?"].append((n, v, c, w))
open(T + "/pairs.txt", "w").writelines(f"{n}\tpairs {v[0]} equal {v[1]} frame {v[2]} undec {v[3]} differ {v[4]} limit {v[5]}\t{w}\n" for f in sorted(E) for n, v, c, w in E[f])
open("kaiserkn/work/rom_cov.txt", "w").write("\n".join(f"{a:06X}" for a in sorted(seen)) + "\n")
I = gap.insns(); good = gap.validated(); S = set(seen); cl = defaultdict(set)
A = {k: {a for a in I if (a in good, a in S) == v} for k, v in (("both", (True, True)), ("only comments", (True, False)), ("only ROM run", (False, True)), ("neither", (False, False)))}
print(f"entries {tot['entries']} (every pair compared: {tot['whole']}, none: {tot['none']}); pairs {tot['pairs']}: equal {tot['equal']}, "
      f"cross a frame {tot['frame']}, C stops {tot['undec']}, differ {tot['differ']}, no end {tot['limit']}")
N = len(I); B = sum(I.values())
for k, s in A.items(): b = sum(I[a] for a in s); print(f"{k:14s} {len(s):6d} instructions {100 * len(s) / N:6.2f}%  {b:7d} bytes {100 * b / B:6.2f}%")
print(f"{'total':14s} {N:6d}                      {B:7d}")
for f in glob.glob("kaiserkn/src/kk_*.c"):
    for a in gap.claims(open(f).read()):
        if a in A["only comments"]: cl[a].add(f[-8:-2])
def runs(s):
    r = []
    for a in sorted(s):
        if r and r[-1][0] + r[-1][1] == a: r[-1][1] += I[a]; r[-1][2] |= cl[a]
        else: r.append([a, I[a], set(cl[a])])
    return r
R = runs(A["only comments"])
def why(f): return f"{f}: " + "; ".join(sorted({w for _, _, _, w in E[f]}))[:120]
with open("kaiserkn/work/rom_gaps.tsv", "w") as o:
    for a, n, f in R: o.write(f"{a:06X}\t{n}\t{','.join(sorted(f)[:12])}{',..' if len(f) > 12 else ''}\t{' | '.join(why(x) for x in sorted(f) if x in E)[:300] or 'captures run'}\n")
z = Counter(); zb = Counter(); zn = Counter()
for a, n, f in R: z[a >> 16] += 1; zb[a >> 16] += n
for a in A["neither"]: zn[a >> 16] += I[a]
print("zone: runs/bytes only by comments, bytes in neither"); print("  ".join(f"{k:02X}xxxx {z[k]}/{zb[k]},{zn[k]}" for k in sorted(set(z) | set(zn))))
print(f"{len(R)} runs in kaiserkn/work/rom_gaps.tsv, {sum(not any(x in E for x in f) for _, _, f in R)} of them with runnable captures")
