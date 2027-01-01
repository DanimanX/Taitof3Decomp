#!/usr/bin/env python3
"""gaps.py ADDR [draft.c]: what is missing in pbobble3/src/pb_ADDR.c (or a draft): ranges absent from the C, and ranges
translated but marked 'not counted' (no capture runs them: they need an injected capture that does, then drop the mark)."""
import re, sys, os, capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../.."); a = sys.argv[1].upper(); A = int(a, 16)
t = open(sys.argv[2] if len(sys.argv) > 2 else f"pbobble3/src/pb_{a}.c").read(); rom = open("pbobble3/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
n = next(int(l.split("\t")[1]) for l in open("pbobble3/work/functions.tsv") if l.startswith(a + "\t")); I = list(md.disasm(rom[A:A + n], A)); M, U = set(), set()
for l in t.split("\n"):
    if "ROM 0x" in l or "partial 0x" in l: continue
    S = U if re.search("not counted|not translated|no capture reach|untranslated", l) else M
    S |= {int(x, 16) for x in re.findall("0x([0-9A-Fa-f]{6})", l)}
    for x, y in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", l):
        if 0 < int(y, 16) - int(x, 16) < 0x200: S |= set(range(int(x, 16), int(y, 16) + 1, 2))
for name, f in (("ABSENT", lambda x: x not in M and x not in U), ("NOT CAPTURED", lambda x: x in U and x not in M)):
    r = []
    for i in I:
        if f(i.address):
            if r and r[-1][1] == i.address: r[-1][1] += i.size
            else: r.append([i.address, i.address + i.size])
    print(name, sum(y - x for x, y in r), "of", n, "bytes:", " ".join(f"{x:06X}-{y:06X}" for x, y in r))
