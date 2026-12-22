#!/usr/bin/env python3
"""real_cov.py [--pct]: instruction-level translation coverage of kaiserkn.
An instruction of a Ghidra function (functions.tsv, minus not_code.tsv) counts as
translated when some kaiserkn/src/*.c mentions its address (0xXXXXXX, or inside a
0xA..0xB / 0xA-0xB range) on a line that does NOT mark it untranslated ("not counted",
"not translated", "no capture reach", "untranslated"). /* DATA 0xA-0xB: why */ ranges
are left out of the total. Same rule as span_cov.py, over the whole source tree.
Writes kaiserkn/work/real_gaps.tsv: ADDR <tab> gap_bytes <tab> span_bytes <tab> own_file
(own_file: kaiserkn/src/kk_ADDR.c when it defines Kk_ADDR, else "-"), biggest gap first.
--pct prints only the percentage (for scripts/colab_autostop.sh)."""
import re, glob, sys, bisect, capstone, os
G = "kaiserkn"
rom = open(f"{G}/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
bad = re.compile(r"not counted|not translated|no capture reach|untranslated")
ment, rng, data = set(), [], []
for f in glob.glob(f"{G}/src/*.c"):
    for ln in open(f):
        data += [(int(s, 16), int(e, 16)) for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", ln)]
        if bad.search(ln):
            continue
        ment |= {int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6})(?![0-9A-Fa-f])", ln)}
        rng += [(int(s, 16), int(e, 16)) for s, e in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", ln)]
# wide ranges describe data areas (e.g. the ROM checksum 0x000000..0x1FFF8D), not translated code
rng = [(s, e) for s, e in rng if 0 <= e - s <= 0x400]
rng.sort(); rs = [s for s, e in rng]; mx = max((e - s for s, e in rng), default=0)
def inrng(x):
    i = bisect.bisect_right(rs, x)
    j = bisect.bisect_left(rs, x - mx)
    return any(rng[k][1] >= x for k in range(j, i))
indata = lambda x: any(s <= x <= e for s, e in data)
nc = {int(l.split()[0], 16) for l in open(f"{G}/work/not_code.tsv") if l.strip() and not l.startswith("#")}
tot = cov = 0; rows = []
for l in open(f"{G}/work/functions.tsv"):
    p = l.split("\t")
    if not re.match(r"[0-9A-F]{6}$", p[0]):
        continue
    a, n = int(p[0], 16), int(p[1])
    if a in nc:
        continue
    t = c = 0
    for i in md.disasm(rom[a:a + n], a):
        if i.mnemonic.startswith(".") or indata(i.address):
            continue
        t += i.size
        if i.address in ment or inrng(i.address):
            c += i.size
    tot += t; cov += c
    if t > c:
        own = f"{G}/src/kk_{a:06X}.c"
        own = own if os.path.exists(own) and re.search(rf"\bint Kk_{a:06X}\(", open(own).read()) else "-"
        rows.append((t - c, a, t, own))
pct = 100.0 * cov / tot
if "--pct" in sys.argv:
    print(f"{pct:.1f}"); sys.exit()
rows.sort(reverse=True)
with open(f"{G}/work/real_gaps.tsv", "w") as f:
    for g, a, t, own in rows:
        f.write(f"{a:06X}\t{g}\t{t}\t{own}\n")
print(f"instruction bytes translated: {cov}/{tot} = {pct:.1f}%; {len(rows)} functions with gaps "
      f"({sum(g for g, *_ in rows)} B), {sum(1 for r in rows if r[3] != '-')} of them in their own file")
