#!/usr/bin/env python3
"""thin.py: static helpers labelled 'ROM 0xSUB:' with less than half of their instructions translated (in all copies
together) are relabelled 'partial 0xSUB:' so they do not count as decompiled and return to the queue. Comments only."""
import re, glob, os, capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
rom = open("pbobble3/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
F = {int(l.split("\t")[0], 16): int(l.split("\t")[1]) for l in open("pbobble3/work/functions.tsv") if l[0] != "#"}
bad = re.compile(r"not counted|not translated|no capture reach|untranslated"); M, S = set(), {}
for p in glob.glob("pbobble3/src/pb_*.c"):
    S[p] = open(p).read()
    for l in S[p].split("\n"):
        if bad.search(l) or "ROM 0x" in l: continue
        M |= {int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6})", l)}
        for a, b in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", l):
            if 0 < int(b, 16) - int(a, 16) < 0x200: M |= set(range(int(a, 16), int(b, 16) + 1, 2))
own = {int(os.path.basename(p)[3:9], 16) for p in S}; n = 0
def thin(a):
    I = list(md.disasm(rom[a:a + F[a]], a)); t = sum(i.size for i in I)
    return t and sum(i.size for i in I if i.address in M) < t / 2
for p, s in S.items():
    def r(m):
        global n
        a = int(m[1], 16)
        if a in F and a not in own and thin(a): n += 1; return f"partial 0x{m[1]}"
        return m[0]
    t = re.sub(r"ROM 0x([0-9A-Fa-f]{6})(?=:)", r, s)
    if t != s: open(p, "w").write(t)
# routines with their own file: same rule, both ways (label in the .c and in pb_auto.h), so the count follows the code
H = "pbobble3/src/pb_auto.h"; h = h0 = open(H).read(); o = []
for a in sorted(own & set(F)):
    x = f"0x{a:06X}"; new = "partial" if thin(a) else "ROM"
    if new == "partial": o.append(x)
    h = re.sub(rf"/\* (?:ROM|partial) {x} \*/", f"/* {new} {x} */", h)
    for q in glob.glob("pbobble3/src/pb_*.c"):
        s = open(q).read(); own_file = q.endswith(f"pb_{a:06X}.c")
        t = re.sub(rf"\bROM {x}\b", f"partial {x}", s) if new == "partial" else (re.sub(rf"\bpartial {x}\b", f"ROM {x}", s) if own_file else s)
        if t != s: open(q, "w").write(t)
if h != h0: open(H, "w").write(h)
print("relabelled", n, "| own files under half:", len(o), *o)
