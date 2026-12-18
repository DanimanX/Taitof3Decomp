#!/usr/bin/env python3
"""span_cov.py ADDR DRAFT.c: how much of ADDR's Ghidra span (functions.tsv size)
the draft translates. An instruction counts as covered when the draft mentions
its address as 0xXXXXXX (the per-instruction comments every translation has).
Bytes that capstone cannot decode (inline strings, tables) are not counted;
also not counted: ranges listed in the draft as  /* DATA 0xSTART-0xEND: why */
A range comment 0xSTART..0xEND (or 0xSTART-0xEND) covers every instruction
in it (unrolled loops, repeated blocks). (DATA ranges: use that only for real data inside the span, e.g. inline strings after
jsr $1d58, with evidence). Prints the covered % and the uncovered runs.
A big routine is accepted only at 100%."""
import re, sys, capstone
a = int(sys.argv[1], 16); raw = open(sys.argv[2]).read()
# Lines that only list an instruction as not translated do not count.
src = "\n".join(l for l in raw.split("\n") if not re.search(r"not counted|not translated|no capture reach|untranslated", l))
n = next(int(l.split("\t")[1]) for l in open("kaiserkn/work/functions.tsv") if l.startswith(f"{a:06X}\t"))
rom = open("kaiserkn/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
ment = {int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6})", src)}
rng = [(int(s, 16), int(e, 16)) for s, e in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", src)]
data = [(int(s, 16), int(e, 16)) for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", raw)]
covered = lambda x: x in ment or any(s <= x <= e for s, e in rng)
ins = [i for i in md.disasm(rom[a:a + n], a) if not i.mnemonic.startswith(".")
       and not any(s <= i.address <= e for s, e in data)]
tot = sum(i.size for i in ins); cov = sum(i.size for i in ins if covered(i.address))
runs, cur = [], None
for i in ins:
    if covered(i.address):
        if cur: runs.append(cur); cur = None
    else:
        cur = [cur[0], i.address] if cur else [i.address, i.address]
if cur: runs.append(cur)
print(f"SPAN {a:06X}: {cov}/{tot} instruction bytes covered ({100 * cov / max(tot, 1):.1f}%)")
for s, e in runs[:40]:
    print(f"  uncovered 0x{s:06X}-0x{e:06X}")
