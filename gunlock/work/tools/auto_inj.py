#!/usr/bin/env python3
"""auto_inj.py UNHIT_LIST [JOBS=4]: injected captures for functions no state
runs. For each one, its direct callers (jsr/bsr in the ROM) that DO run in a
saved state are used as hooks: at the caller's entry the function is called
with the registers the game has there (tools/inj.py, N=12 MAXF=300). First
hook with pairs wins. Appends "ADDR STATE pairs=N inj:HOOK" to
capture_log.tsv (feed.sh queues those with >= 3 pairs; check_ea still
refuses weak ones)."""
import glob, os, re, subprocess, sys, capstone
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
L, jobs = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 4
rom = open("gunlock/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020)
funcs = sorted((int(l.split("\t")[0], 16), int(l.split("\t")[1])) for l in open("gunlock/work/functions.tsv") if not l.startswith("#"))
hits = {}
for p in glob.glob("gunlock/work/survey/hit_*.tsv"):
    st = os.path.basename(p)[4:-4]
    for ln in open(p):
        q = ln.split("\t")
        if len(q) >= 2 and len(q[0]) == 6: hits.setdefault(q[0], []).append((int(q[1]), st))
callers = {}
for a, n in funcs:
    for i in md.disasm(rom[a:a + n], a):
        if i.mnemonic.split(".")[0] in ("jsr", "bsr"):
            t = i.op_str.strip().lstrip("$").split(".")[0]
            try: t = int(t, 16)
            except ValueError: continue
            callers.setdefault(f"{t:06X}", set()).add(f"{a:06X}")
todo = [a.strip() for a in open(L) if a.strip() and a.strip() not in hits]
plan = []
for a in todo:
    hs = sorted((min(hits[c])[0], c, min(hits[c])[1]) for c in callers.get(a, ()) if c in hits)
    if hs: plan.append((a, hs[:3]))
print(len(todo), "unhit,", len(plan), "with a running caller", flush=True)

def one(job):
    a, hs = job
    for _, c, st in hs:
        r = subprocess.run(["python3", "gunlock/work/tools/inj.py", a, st, c, "N=12", "MAXF=300"],
                           capture_output=True, text=True, timeout=900).stdout
        m = re.search(r"pairs=(\d+)", r); n = int(m.group(1)) if m else 0
        if n:
            with open("gunlock/work/capture_log.tsv", "a") as f: f.write(f"{a} {st} pairs={n} inj:{c}\n")
            return f"{a} {st} inj:{c} pairs={n}"
    return f"{a} - pairs=0"

with ThreadPoolExecutor(jobs) as ex:
    for r in ex.map(one, plan): print(r, flush=True)
