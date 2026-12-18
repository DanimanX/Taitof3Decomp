#!/usr/bin/env python3
"""inj_batch.py LIST [JOBS=3]: injected captures for untranslated routines with
no usable capture (none, or < 3 pairs, or weak). Per routine, variants are
tried in order until one gives >= 3 pairs that an empty function does NOT pass:
  1. each direct caller that a hit survey saw run, as hook, in that state
     (MAXF = first hit + 300)
  2. the generic per-frame hook 000B02 in P_play2500 (820 recipes use it),
     with A0 = the value the survey saw at entry, then with the hook's own regs
  3. 000BAC in P_play2500
The previous capture is kept (restored) when no variant is strong.
Appends "ADDR STATE pairs=N inj:HOOK" to capture_log.tsv for strong ones.
Prints one line per routine: ADDR strong|weak|none <detail>."""
import glob, os, re, shutil, subprocess, sys, capstone
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg
G = sg.Game("kaiserkn")
L, jobs = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 3
rom = G.rom
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020)
funcs = sorted((int(l.split("\t")[0], 16), int(l.split("\t")[1])) for l in open("kaiserkn/work/functions.tsv")
               if l[:1] != "#" and re.match(r"[0-9A-F]{6}\t\d+", l))
hits = {}   # addr -> [(frame, state, A0)]
for p in glob.glob("kaiserkn/work/survey/hit_*.tsv"):
    st = os.path.basename(p)[4:-4]
    for ln in open(p):
        q = ln.rstrip("\n").split("\t")
        if len(q) >= 2 and len(q[0]) == 6:
            hits.setdefault(q[0], []).append((int(q[1]), st, q[2] if len(q) > 2 else ""))
callers = {}
for a, n in funcs:
    for i in md.disasm(rom[a:a + n], a):
        if i.mnemonic.split(".")[0] in ("jsr", "bsr"):
            t = i.op_str.strip().lstrip("$").split(".")[0]
            try: t = int(t, 16)
            except ValueError: continue
            callers.setdefault(f"{t:06X}", set()).add(f"{a:06X}")
BK = "kaiserkn/work/ram_prev_injbatch"; os.makedirs(BK, exist_ok=True)


def variants(a):
    v = []
    for c in sorted(callers.get(a, ()), key=lambda c: min(hits[c])[0] if c in hits else 1 << 30):
        if c in hits:
            f, st, _ = min(hits[c])
            v.append((st, c, [f"MAXF={min(f + 300, 3000)}"]))
    a0s = sorted({h[2] for h in hits.get(a, []) if re.fullmatch(r"[0-9A-F]{8}", h[2] or "")})
    if a0s:
        v.append(("P_play2500", "000B02", ["MAXF=200", "F3_INJECT_REGS=A0=" + "|".join(x[2:] for x in a0s[:4])]))
    v.append(("P_play2500", "000B02", ["MAXF=200"]))
    v.append(("P_play2500", "000BAC", ["MAXF=200"]))
    v = v[:6]
    # INJ_STATES="st1 st2 ..": also try both generic hooks in these states
    for st in os.environ.get("INJ_STATES", "").split():
        for hook in ("000B02", "000BAC"):
            if a0s: v.append((st, hook, ["MAXF=200", "F3_INJECT_REGS=A0=" + "|".join(x[2:] for x in a0s[:4])]))
            v.append((st, hook, ["MAXF=200"]))
    return v


def one(a):
    if G.done(int(a, 16)):
        return f"{a} skip translated"
    old = glob.glob(f"kaiserkn/work/ram/fn_{a}_*")
    for f in old: shutil.copy2(f, BK)
    best = "none"
    for st, hook, extra in variants(a):
        try:
            r = subprocess.run(["python3", "kaiserkn/work/tools/inj.py", a, st, hook, "N=20", *extra],
                               capture_output=True, text=True, timeout=1200).stdout
        except subprocess.TimeoutExpired:
            continue
        m = re.search(r"pairs=(\d+)", r); n = int(m.group(1)) if m else 0
        if n >= 3:
            if not sg.null_passes(G, int(a, 16)):
                with open("kaiserkn/work/capture_log.tsv", "a") as f:
                    f.write(f"{a} {st} pairs={n} inj:{hook} {' '.join(extra)}\n")
                return f"{a} strong {st} inj:{hook} pairs={n} {' '.join(extra)}"
            best = "weak"
    for f in glob.glob(f"kaiserkn/work/ram/fn_{a}_*"): os.remove(f)
    for f in old: shutil.copy2(os.path.join(BK, os.path.basename(f)), f)
    return f"{a} {best}"


todo = [l.split()[0] for l in open(L) if l.strip()]
print(len(todo), "to try", flush=True)
with ThreadPoolExecutor(jobs) as ex:
    for r in ex.map(one, todo): print(r, flush=True)
