#!/usr/bin/env python3
"""recap_low.py [JOBS=3]: functions whose capture has only 1-2 pairs and that
are not translated yet: try every state where a survey saw them (up to 6),
with a 6000-frame budget, keeping the capture with the most pairs (the old
capture is restored when nothing beats it). Appends to capture_log.tsv."""
import glob, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
jobs = int(sys.argv[1]) if len(sys.argv) > 1 else 3
last = {}
for ln in open("gunlock/work/capture_log.tsv"):
    q = ln.split()
    if len(q) >= 3: last[q[0]] = int(q[2].split("=")[1])
done = set()
for f in glob.glob("gunlock/src/gl_*.c"):
    done |= set(re.findall(r"ROM 0x([0-9A-F]{6})", open(f).read()))
hits = {}
for p in glob.glob("gunlock/work/survey/hit_*.tsv"):
    st = os.path.basename(p)[4:-4]
    for ln in open(p):
        q = ln.split("\t")
        if len(q) >= 2 and len(q[0]) == 6: hits.setdefault(q[0], []).append((int(q[1]), st))
todo = [a for a, n in last.items() if 1 <= n <= 2 and a not in done and a in hits]
print(len(todo), "to recapture", flush=True)

def one(a):
    keep = tempfile.mkdtemp(prefix=f"rl_{a}_", dir="gunlock/work/night")
    for f in glob.glob(f"gunlock/work/ram/fn_{a}_*"): shutil.copy2(f, keep)
    best, bst = last[a], None
    for fr, st in sorted(hits[a])[:6]:
        env = dict(os.environ, CAP_FRAMEVAR="402260", CAP_STATES=st, CAP_MAXF=str(min(fr + 6000, 9000)))
        r = subprocess.run(["scripts/capture_game.sh", "gunlock", a], env=env, capture_output=True, text=True).stdout
        m = re.search(r"pairs=(\d+)", r); n = int(m.group(1)) if m else 0
        if n > best:
            best, bst = n, st
            for f in glob.glob(f"{keep}/fn_{a}_*"): os.remove(f)
            for f in glob.glob(f"gunlock/work/ram/fn_{a}_*"): shutil.copy2(f, keep)
        if best >= 10: break
    for f in glob.glob(f"gunlock/work/ram/fn_{a}_*"): os.remove(f)
    for f in glob.glob(f"{keep}/fn_{a}_*"): shutil.copy2(f, "gunlock/work/ram/")
    shutil.rmtree(keep)
    if bst:
        with open("gunlock/work/capture_log.tsv", "a") as fo: fo.write(f"{a} {bst} pairs={best}\n")
    return f"{a} {last[a]} -> {best}"

with ThreadPoolExecutor(jobs) as ex:
    for r in ex.map(one, todo): print(r, flush=True)
