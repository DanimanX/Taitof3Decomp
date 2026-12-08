#!/usr/bin/env python3
"""leafs.py: gunlock functions that are self-contained for a small model:
last instruction is rts/rte inside the Ghidra size, jsr/bsr only to translated routines or to at most 2 self-contained ones, no jmp/Line-A,
no branch leaving the function, no indexed PC-relative jumps. Writes gunlock/work/night/leafs.txt."""
import os, capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
rom = open("gunlock/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020)
import glob, re
done = set()
for f in glob.glob("gunlock/src/gl_*.c"):
    done |= {int(x, 16) for x in re.findall(r"ROM 0x([0-9A-F]{6})", open(f).read())}
def tgt(i):
    t = i.op_str.strip().lstrip("$").split(".")[0]
    try: return int(t, 16)
    except ValueError: return None
out, pure = [], set()
rows = []
for ln in open("gunlock/work/functions.tsv"):
    q = ln.split("\t")
    if ln.startswith("#") or len(q) < 2: continue
    a, n = int(q[0], 16), int(q[1])
    ins = list(md.disasm(rom[a:a + n], a))
    if not ins or ins[-1].address + ins[-1].size != a + n: continue
    if ins[-1].mnemonic not in ("rts", "rte"): continue
    if any(i.mnemonic.split(".")[0] in ("jmp", "trap") or i.mnemonic.startswith("dc") for i in ins): continue
    def outside(i):
        m = i.mnemonic.split(".")[0]
        if m == "bsr" or not ((m.startswith("b") and m not in ("btst", "bset", "bclr", "bchg") and not m.startswith("bf")) or m.startswith("db")):
            return False
        t = i.op_str.split(",")[-1].strip().lstrip("$")
        try: t = int(t, 16)
        except ValueError: return True
        return not (a <= t < a + n)
    if any(outside(i) for i in ins): continue
    calls = {tgt(i) for i in ins if i.mnemonic.split(".")[0] in ("jsr", "bsr")}
    if not calls: pure.add(a)
    rows.append((a, calls))
for a, calls in rows:
    und = [c for c in calls if c not in done]
    # untranslated callees are fine when they are short self-contained routines
    # (strata_game lists them; the draft translates them as static helpers)
    if len(und) <= 2 and all(c in pure for c in und):
        out.append(f"{a:06X}")
open("gunlock/work/night/leafs.txt", "w").write("\n".join(out) + "\n")
print(len(out), "leaf functions")
