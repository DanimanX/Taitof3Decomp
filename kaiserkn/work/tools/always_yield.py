#!/usr/bin/env python3
"""always_yield.py: ROM routines that never return to their caller before the task gives the frame back (jsr $a86).
Writes kaiserkn/work/always_yield.tsv; line_cov.py reads it. Candidates: every Kk_X / sKk_X that a C file calls and goes on after (all banks).
Static check: all paths from the first instruction are followed; each must meet jsr $a86, a jsr/bsr to a routine already on the list, or $cfe
(end of the task: it clears the active word of the task's stack slot and jumps into the scheduler $a92, so nothing comes back).
Only d0-d7 words set by moveq / move.w # and stepped by addq/subq are tracked (for `moveq #8,d1 ; subq ; bmi`). A computed jump, an
rts or anything undecoded takes the routine off. It holds for a call at the routine's OWN address only, not for another r->pc.
Run check: files given as arguments (outputs of yield_run / yield_trace: "Y address calls yields returns-without-yield") are added up.
One return without a yield takes the routine off, and everything whose proof used it."""
import functools, glob, os, re, sys
import capstone
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
OUT = "kaiserkn/work/always_yield.tsv"; YIELD = 0xA86; TASK_END = 0xCFE
rom = open("kaiserkn/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_M68K_020 | capstone.CS_MODE_BIG_ENDIAN)
CC = "ne eq mi pl cs cc hi ls ge lt gt le vs vc".split()


@functools.lru_cache(None)
def ins(a):
    for i in md.disasm(rom[a:a + 24], a, 1): return i.mnemonic, i.op_str, i.size


def target(o):
    m = re.search(r"(?:^|, )\$([0-9a-f]+)(\.[wl]|\(pc\))?$", o); return int(m[1], 16) if m else None


def walk(start, Y):
    """(reason why it may return or '', set of the yielding calls met)"""
    todo = [(start, ())]; seen = set(); met = set()
    while todo:
        a, v = todo.pop()
        while (a, v) not in seen:
            seen.add((a, v)); I = ins(a); d = dict(v)
            if len(seen) > 4000: return "too long", met
            if not I: return f"undecoded {a:06X}", met
            m, o, z = I; b = m.split(".")[0]; t = target(o)
            if b in ("rts", "rte", "rtr", "rtd"): return f"returns at {a:06X}", met
            if b in ("jsr", "bsr"):
                if t in (YIELD, TASK_END) or t in Y: met.add((a, t)); break
                a += z; v = (); continue
            if b in ("jmp", "bra"):
                if t in (YIELD, TASK_END): met.add((a, t)); break
                if t is None: return f"computed jump {a:06X}", met
                a = t; continue
            if b.startswith("db"): todo.append((t, ())); a += z; v = (); continue
            if b[0] == "b" and b[1:] in CC:
                k = d.get("last")
                if k in d and b in ("bmi", "bpl", "beq", "bne"):
                    x = d[k]; a = t if {"bmi": x >= 0x8000, "bpl": x < 0x8000, "beq": x == 0, "bne": x != 0}[b] else a + z; continue
                todo.append((t, v)); a += z; continue
            q = re.match(r"#\$([0-9a-f]+), (d\d)$", o); r = o.split(",")[-1].strip(); d.pop("last", None)
            if q and m in ("moveq", "move.w"): d[q[2]] = int(q[1], 16) & 0xFFFF; d["last"] = q[2]
            elif q and m in ("subq.w", "addq.w", "subi.w", "addi.w") and q[2] in d:
                d[q[2]] = (d[q[2]] + (1 if m[0] == "a" else -1) * int(q[1], 16)) & 0xFFFF; d["last"] = q[2]
            elif b in ("cmp", "cmpi", "cmpa", "tst", "btst", "bftst"): pass
            elif re.fullmatch(r"d\d", r): d.pop(r, None)
            elif b in ("movem", "exg") or ":" in r: d = {}
            v = tuple(sorted(d.items(), key=str)); a += z
    return "", met


def solve(cand):
    Y = {}; new = True
    while new:
        new = False
        for x in cand:
            if x not in Y and x != TASK_END:
                w, met = walk(x, Y)
                if not w: Y[x] = met; new = True
    return Y


def main():
    cand = set()
    for p in glob.glob("kaiserkn/src/kk_*.c"):
        s = open(p, errors="replace").read()
        cand |= {int(x, 16) for x in re.findall(r"(?:CALL\(|WAIT\(|if \()s?Kk_([0-9A-F]{6})(?:,|\(m, r\) < 0\) return -1;)", s)}
    run = {}
    for p in sys.argv[1:]:
        for l in open(p, errors="replace"):
            if l.startswith("Y "):
                q = l.split(); k = "rom" if os.path.basename(p).startswith("run") else "game"; e = run.setdefault(int(q[1], 16), {"rom": [0, 0], "game": [0, 0], "bad": 0})
                e[k][0] += int(q[2]); e[k][1] += int(q[3]); e["bad"] += int(q[4])
    bad = {a for a, e in run.items() if e["bad"]}; Y = solve(sorted(cand - bad)); static = solve(sorted(cand))
    with open(OUT + ".tmp", "w") as f:
        f.write("# always_yield.py: routines that never return before a yield (jsr $a86) or the end of the task ($cfe), when called at this address\n"
                "# ADDRESS\twhy it cannot return: every path meets one of these calls (at>target)\tcalls seen: ROM run from the captures (yielded)"
                "\tcalls seen: MAME play (yielded)\tproof\n")
        for a in sorted(Y):
            e = run.get(a, {"rom": [0, 0], "game": [0, 0]}); n = e["rom"][0] + e["game"][0]
            f.write(f"{a:06X}\t{' '.join(f'{x:06X}>{t:06X}' for x, t in sorted(Y[a]))}\t{e['rom'][0]} ({e['rom'][1]})\t{e['game'][0]} ({e['game'][1]})\t"
                    + ("path check + run" if e["rom"][1] + e["game"][1] else "path check only, no run shows its yield") + "\n")
    os.replace(OUT + ".tmp", OUT)
    print(f"candidates {len(cand)}, on the list {len(Y)}, yield seen in a run {sum(1 for a in Y if a in run and run[a]['rom'][1] + run[a]['game'][1])}")
    for a in sorted(set(static) - set(Y)): print(f"off the list: {a:06X}", "returned without a yield in a run" if a in bad else "its proof used one that is off")


if __name__ == "__main__": main()
