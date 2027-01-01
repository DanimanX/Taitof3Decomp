#!/usr/bin/env python3
"""split.py [--write]: Ghidra merged several routines into one function (e.g. 06380C: 190 real bytes, 3970 in functions.tsv).
Cut functions.tsv where a routine really ends: after rts/rte/bra/jmp when no earlier branch goes past that point and the
next bytes are not a jump table. Only functions not translated, or translated under half (label 'partial'). Bytes are kept."""
import re, os, sys, glob, capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
T = "pbobble3/work/functions.tsv"; rom = open("pbobble3/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
L = open(T).read().rstrip("\n").split("\n"); src = "".join(open(f).read() for f in glob.glob("pbobble3/src/*.c"))
done = {int(x, 16) for x in re.findall(r"ROM 0x([0-9A-Fa-f]{6})", src)}
starts = {int(l.split("\t")[0], 16) for l in L if l[0] != "#"}
out = []; n = 0
for l in L:
    p = l.split("\t")
    if p[0][0] == "#" or int(p[0], 16) in done: out.append(l); continue
    a, size = int(p[0], 16), int(p[1]); cut = [a]; far = a; I = list(md.disasm(rom[a:a + size], a)); tab = False
    for k, i in enumerate(I):
        m = i.mnemonic.split(".")[0]; t = re.search(r"\$([0-9a-f]+)(?:\.[wl])?$", i.op_str); end = i.address + i.size
        if (m.startswith("b") and m not in ("bsr", "btst", "bset", "bclr", "bchg") and not m.startswith("bf") or m.startswith("db")) and t:
            v = int(t[1], 16)
            if a <= v < a + size: far = max(far, v)
        if m == "jmp" and "pc" in i.op_str: tab = True
        if m in ("rts", "rte", "bra", "jmp") and end > far and end < a + size and not tab and end not in starts: cut.append(end)
        if m in ("rts", "rte") and end > far: tab = False
    if len(cut) == 1: out.append(l); continue
    # Ghidra sizes count instruction bytes only: give each piece its own instruction bytes, keep the sum
    cut.append(a + size); n += len(cut) - 2
    if "-v" in sys.argv: print(p[0], size, [f"{x:06X}:{y - x}" for x, y in zip(cut, cut[1:])])
    for x, y in zip(cut, cut[1:]): out.append("\t".join([f"{x:06X}", str(y - x)] + (p[2:] if x == a else [f"FUN_{x:08x}"] + p[3:])))
print("new routines", n)
if "--write" in sys.argv: open(T, "w").write("\n".join(out) + "\n")
