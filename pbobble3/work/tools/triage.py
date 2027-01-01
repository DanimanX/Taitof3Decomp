#!/usr/bin/env python3
"""triage.py [--write]: sort the untranslated entries of functions.tsv by evidence from the ROM's control flow.
Flow is followed from every translated routine (branches and fall-through; calls separately).
  FRAG  the entry lies inside the flow of another routine P and nothing calls it: not a routine. Its row is removed and
        P's size grows to take its bytes (the bytes stay in the total).
  LIVE  called or jumped to by followed code, or executed in a survey: must be translated and verified.
  PTR   no code reference, only a 32-bit value equal to its address somewhere in the ROM.
  DEAD  no reference at all.    +inv: its own flow hits undecodable bytes or leaves the code area (data, not code)"""
import re, os, sys, glob, capstone, collections
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
TS = "pbobble3/work/functions.tsv"; rom = open("pbobble3/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020)
L = [l.rstrip("\n").split("\t") for l in open(TS)]; F = {int(p[0], 16): int(p[1]) for p in L if p[0][0] != "#"}
nc = {int(l.split("\t")[0], 16) for l in open("pbobble3/work/not_code.tsv") if l.strip()}
src = "".join(open(f).read() for f in glob.glob("pbobble3/src/*.c"))
lab = {int(x, 16) for x in re.findall(r"ROM 0x([0-9A-Fa-f]{6})", src)}; part = {int(x, 16) for x in re.findall(r"partial 0x([0-9A-Fa-f]{6})", src)}
left = [a for a in F if a not in lab and a not in nc]
cache = {}
def dec(a):
    if a not in cache: cache[a] = next(md.disasm(rom[a:a + 24], a, 1), None)
    return cache[a]
def flow(a, lim=6000):
    seen, calls, bad, st = {}, set(), 0, [a]
    while st and len(seen) < lim:
        x = st.pop()
        while x not in seen:
            i = dec(x) if 0x400 <= x < len(rom) - 24 and not x & 1 else None
            if i is None or i.mnemonic.startswith((".", "dc")): bad += 1; break
            seen[x] = i.size; m = i.mnemonic.split(".")[0]; t = re.match(r"(?:d\d, )?\$([0-9a-f]+)(?:\.[wl])?$", i.op_str); v = int(t[1], 16) if t else None
            if m in ("jsr", "bsr"):
                if v is not None: calls.add(v)
            elif m in ("rts", "rte", "rtr", "stop", "illegal"): break
            elif m in ("bra", "jmp"):
                if v is None: break
                if v in F and v != a and not (a < v < a + F.get(a, 0)) and m == "jmp": calls.add(v); break
                x = v; continue
            elif re.match(r"b(hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le|hs|lo)$|db", m) and v is not None: st.append(v)
            x += i.size
    return seen, calls, bad
hit = set()
for f in glob.glob("pbobble3/work/survey/hit_*.tsv"):
    for l in open(f):
        try: hit.add(int(l.split()[0], 16))
        except ValueError: pass
un = {int(x, 16) for x in re.findall(r"ROM 0x([0-9A-Fa-f]{6}): UNVERIFIED", src)}
roots = sorted((lab | part) - un); fl = {a: flow(a) for a in roots if a in F}; called = set().union(*(c for _, c, _ in fl.values()))
new = [a for a in left if a in called]                      # close over calls made by live but untranslated routines
while new:
    a = new.pop(); s = flow(a); fl[a] = s
    for c in s[1] - called:
        called.add(c)
        if c in left: new.append(c)
owner = {}
for p, (seen, _, _) in fl.items():
    for x, n in seen.items():
        for k in range(x, x + n, 2): owner.setdefault(k, set()).add((p, k == x))
res = collections.defaultdict(list)
for a in left:
    own = [(p, s) for p, s in owner.get(a, ()) if p < a]
    if own and a not in called: res["FRAG"].append((a, max(p for p, s in own), "start" if any(s for _, s in own) else "mid-instruction")); continue
    k = "LIVE" if a in called or a in hit or a in part else "PTR" if rom.count(a.to_bytes(4, "big")) else "DEAD"
    s, c, b = flow(a); inv = b or any(v >= 0x150000 or (0x400 > v) or v & 1 or dec(v) is None for v in c)
    res[k + ("+inv" if inv else "")].append((a, F[a], rom.count(a.to_bytes(4, "big"))))
for k, v in sorted(res.items()):
    print(k, len(v), sum(F[x[0]] for x in v), "B:", " ".join(f"{x[0]:06X}:{F[x[0]]}" + (f"<{x[1]:06X}{'m' if x[2][0] == 'm' else ''}" if k == "FRAG" else "") for x in sorted(v, key=lambda x: -F[x[0]])[:400]))
if "--write" in sys.argv:
    gone = {}
    for a, p, _ in sorted(res["FRAG"]):
        while p in gone: p = gone[p]
        gone[a] = p; e = a + F[a]
        # grow P only over bytes that no other routine owns
        nxt = min([x for x in F if x > p and x not in gone and x != a] + [1 << 30]); F[p] = max(F[p], min(e, nxt) - p)
    open(TS, "w").write("\n".join("\t".join([p[0], str(F[int(p[0], 16)])] + p[2:]) if p[0][0] != "#" else "\t".join(p) for p in L if p[0][0] == "#" or int(p[0], 16) not in gone) + "\n")
    open("pbobble3/work/fragments.tsv", "a").write("".join(f"{a:06X}\t{p:06X}\t{w}\n" for a, p, w in res["FRAG"]))
