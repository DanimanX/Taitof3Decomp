#!/usr/bin/env python3
"""capall.py [JOBS=5]: capture every pbobble3 function a hit survey saw
(pbobble3/work/survey/hit_<state>.tsv: addr, first frame, ...) and that has no
capture yet, trying the states where it ran, earliest first, with a frame
budget of first-hit + 600. Appends "ADDR state pairs=N" to
pbobble3/work/capture_log.tsv. Never deletes other captures."""
import glob, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
jobs = int(sys.argv[1]) if len(sys.argv) > 1 else 5
hits = {}
for p in glob.glob("pbobble3/work/survey/hit_*.tsv"):
    st = os.path.basename(p)[4:-4]
    for ln in open(p):
        q = ln.split("\t")
        if len(q) >= 2 and len(q[0]) == 6:
            hits.setdefault(q[0], []).append((int(q[1]), st))
done = {ln.split()[0] for ln in open("pbobble3/work/capture_log.tsv")} if os.path.exists("pbobble3/work/capture_log.tsv") else set()
todo = [a for a in sorted(hits) if a not in done and not os.path.exists(f"pbobble3/work/ram/fn_{a}_pairs.bin")]
print(len(todo), "to capture", flush=True)

def one(a):
    hs = sorted(hits[a])[:3]
    env = dict(os.environ, CAP_FRAMEVAR="4079DE", CAP_STATES=" ".join(s for _, s in hs),
               CAP_MAXF=str(min(max(f for f, _ in hs) + 600, 3000)))
    r = subprocess.run(["scripts/capture_game.sh", "pbobble3", a], env=env, capture_output=True, text=True).stdout.strip()
    with open("pbobble3/work/capture_log.tsv", "a") as f:
        f.write((r or f"{a} - pairs=0") + "\n")
    return r

with ThreadPoolExecutor(jobs) as ex:
    for i, r in enumerate(ex.map(one, todo)):
        if i % 50 == 0:
            print(i, r, flush=True)
