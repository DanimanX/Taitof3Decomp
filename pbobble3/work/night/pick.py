#!/usr/bin/env python3
"""pick.py LANE N: next N source files with open instructions (fewest tries first, then biggest gap), held for LANE; prints
'FILE_FUNC:ADDR,ADDR ...'. pick.py LANE 0 only releases. Run under flock."""
import collections, glob, json, os, re, sys
W = "pbobble3/work"; S = f"{W}/night/gap_state.json"; lane, n = sys.argv[1], int(sys.argv[2])
st = json.load(open(S)) if os.path.exists(S) else {"held": {}, "tries": {}}
st["held"] = {k: v for k, v in st["held"].items() if v != lane}
good = {int(x, 16) for x in open(f"{W}/exec_good.txt").read().split()}
where = {}
for f in glob.glob("pbobble3/src/pb_*.c"):
    for grp in re.findall(r"ROM ((?:0x[0-9A-F]{6}(?:,\s*)?)+)", open(f).read()):
        for a in re.findall(r"0x([0-9A-F]{6})", grp): where.setdefault(a, os.path.basename(f)[3:-2])
u = collections.defaultdict(list)
for l in open(f"{W}/exec_gaps.tsv"):
    a, g, *_ = l.split("\t"); own = os.path.exists(f"pbobble3/src/pb_{a}.c")
    u[a if own else where.get(a, a)].append((int(g), a))
mx = int(os.environ.get("MAXTRY", 4)); c = []
for f, v in u.items():
    if f in st["held"] or st["tries"].get(f, 0) >= mx: continue
    c.append((st["tries"].get(f, 0), -sum(g for g, _ in v), f))
c.sort(); big = sum(1 for _ in c); out = []; tot = 0
for t, g, f in c[:n]:
    if out and tot - g > 700: break          # do not overload a round
    tot -= g; out.append(f); st["held"][f] = lane; st["tries"][f] = t + 1
json.dump(st, open(S + ".tmp", "w")); os.replace(S + ".tmp", S)
print(" ".join(f + ":" + ",".join(a for _, a in u[f]) for f in out))
