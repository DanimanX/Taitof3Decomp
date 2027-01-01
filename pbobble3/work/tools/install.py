#!/usr/bin/env python3
"""install.py ADDR draft.c (orchestrator only): accept a draft; prints one line with ACCEPTED or REFUSED.
- captures by segments (seg_map.tsv) -> seg.py accept, else check_ea.py accept
- a file already in src/ labelled 'partial' is replaced only by a bit-exact draft that translates more of the routine;
  the old one is kept in work/night/old/ (night.sh undo restores it)
- a routine whose ROM code is just rts: the do-nothing C is the translation (accept-reviewed)"""
import re, os, sys, shutil, subprocess, glob, capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
A, d = sys.argv[1].upper(), sys.argv[2]; a = int(A, 16)
rom = open("pbobble3/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True
F = {l.split("\t")[0]: int(l.split("\t")[1]) for l in open("pbobble3/work/functions.tsv") if l[0] != "#"}
I = list(md.disasm(rom[a:a + F.get(A, 0)], a)); tot = sum(i.size for i in I) or 1
def frac(p):
    M = set()
    for l in open(p):
        if re.search(r"not counted|not translated|no capture reach|untranslated|ROM 0x", l): continue
        M |= {int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6})", l)}
        for x, y in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", l):
            if 0 < int(y, 16) - int(x, 16) < 0x200: M |= set(range(int(x, 16), int(y, 16) + 1, 2))
    D = [(int(x, 16), int(y, 16)) for x, y in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(p).read())]
    J = [i for i in I if not any(x <= i.address <= y for x, y in D)]
    return sum(i.size for i in J if i.address in M) / (sum(i.size for i in J) or 1)
s = open(d).read()
if f"partial 0x{A}" in s: s = s.replace(f"partial 0x{A}", f"ROM 0x{A}"); open(d, "w").write(s)
dst, H, old = f"pbobble3/src/pb_{A}.c", "pbobble3/src/pb_auto.h", f"pbobble3/work/night/old/pb_{A}.c"
had = os.path.exists(dst); h0 = open(H).read(); f1 = frac(d)
fix = os.path.exists("pbobble3/work/fix_ok.tsv") and A in {l.split("\t")[0] for l in open("pbobble3/work/fix_ok.tsv")}
if had and fix: os.makedirs(os.path.dirname(old), exist_ok=True); shutil.move(dst, old)
elif had:
    if f"partial 0x{A}" not in open(dst).read(): sys.exit(f"REFUSED: {A} already in src and complete")
    f0 = frac(dst)
    if f1 <= f0: sys.exit(f"REFUSED: draft translates {f1:.0%}, src has {f0:.0%}")
    os.makedirs(os.path.dirname(old), exist_ok=True); shutil.move(dst, old)
open(H, "w").write(h0.replace(f"/* partial 0x{A} */", f"/* ROM 0x{A} */"))
segs = [l.split()[0] for l in open("pbobble3/work/seg_map.tsv") if l.split()[1:] == [A]] if os.path.exists("pbobble3/work/seg_map.tsv") else []
seg = any(glob.glob(f"pbobble3/work/ram/seg_{r}_pairs.bin") for r in segs)
env = dict(os.environ, GAME="pbobble3")
def run(*c): 
    r = subprocess.run([sys.executable, *c], env=env, capture_output=True, text=True); return " ".join(l for l in (r.stdout + r.stderr).splitlines() if re.match("RESULT|ACCEPTED|REFUSED", l))
out = run(f"pbobble3/work/tools/seg.py", "accept", A, d) if seg else ""
if "ACCEPTED" not in out and glob.glob(f"pbobble3/work/ram/fn_{A}_pairs.bin"): out += " " + run("scripts/check_ea.py", "accept", A, d)
if "weak capture" in out and I and all(i.mnemonic in ("rts", "nop") for i in I): out = run("scripts/check_ea.py", "accept-reviewed", A, d)
# dead code (triage.py: nothing calls it, unver_ok.tsv): a complete translation by reading, labelled UNVERIFIED
ok = os.path.exists("pbobble3/work/unver_ok.tsv") and A in {l.split("\t")[0] for l in open("pbobble3/work/unver_ok.tsv")}
if not os.path.exists(dst) and f"ROM 0x{A}: UNVERIFIED" in "\n".join(s.split("\n")[:8]):
    if not ok: out = "REFUSED: UNVERIFIED is only for routines in unver_ok.tsv"
    elif f1 < .95: out = "REFUSED: UNVERIFIED needs the whole listing"
    elif "not counted" in s or "return -1" in s and s.count("return -1") > 3: out = "REFUSED: UNVERIFIED with untranslated paths"
    else:
        c = subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function", "-iquote", "src/auto", "-iquote", "pbobble3/src", "-c", d, "-o", "/dev/null"], capture_output=True, text=True)
        if c.returncode: out = "REFUSED: does not compile " + " ".join(c.stderr.split())[:150]
        else:
            shutil.copy(d, dst); h = open(H).read(); pr = f"int Pb_{A}(const f3mem_t *m, f3regs_t *r); /* ROM 0x{A} */\n"
            if pr not in h: open(H, "w").write(h.replace("/* END generated */", pr + "/* END generated */"))
            out = f"ACCEPTED UNVERIFIED {dst}"
if not os.path.exists(dst):
    open(H, "w").write(h0)
    if had: shutil.move(old, dst)
print(out.strip() or "REFUSED: no capture", f"translated {f1:.0%}")
