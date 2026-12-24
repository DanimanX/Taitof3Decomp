#!/usr/bin/env python3
"""line_cov.py: executable C LINES of kaiserkn/src that the last instrumented full test (exec_cov.py, build/kk_cov) never ran.
Reads only; takes ~30 s. Left out of the gap: `return -1` / `default:` lines (failure passed on), lines whose own comment or the
comment just above has 'not counted: <reason>' (impossible, trap), lone braces/break/continue, lines with only a label. Lines, not branches: a one-line
`if (x) return 0;` counts as run even when x was never true.
Writes kaiserkn/work/line_gaps.tsv, biggest gap first:
  FILE  FUNCTION  kind(kk = Kk_ function itself, st = private function)  dead(1 = never entered)  lines  open lines  stale(1 = the
  source changed after that test: line numbers may have moved)  open line numbers  unreachable line numbers
"unreachable: callee always yields" (last column; all of them, also of functions without open lines, in line_unreachable.tsv;
counted apart: neither run nor open): the flag line `r->sr = ...` and the fall-through
into the label directly behind a call of a routine of kaiserkn/work/always_yield.tsv (always_yield.py) at its own address. For a label
line gcov counts the arrivals from above only; the statement after the label is entered through r->pc and stays a normal line.
If such a flag line HAS run, the list is wrong: it is printed as CONTRADICTION and the exit status is 1.
With arguments (ADDR ...) it also prints the open lines of those files."""
import collections, glob, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
B = "build/kk_cov"; OUT = "kaiserkn/work/line_gaps.tsv"; UNR = "kaiserkn/work/line_unreachable.tsv"


def cov(o):
    n = os.path.basename(o)[:-2]; src = f"kaiserkn/src/{n}.c"
    if not os.path.exists(src): return None
    p = subprocess.run(["gcov", "-t", "-j", o], capture_output=True, text=True, errors="replace").stdout
    for l in p.splitlines():
        if l.startswith("{"):
            for f in json.loads(l)["files"]:
                if os.path.basename(f["file"]) == n + ".c": return n, f, os.path.getmtime(src) > os.path.getmtime(o)
    return n, None, False


def always():
    p = "kaiserkn/work/always_yield.tsv"
    return {l[:6] for l in open(p) if l[0] != "#"} if os.path.exists(p) else set()


SR = re.compile(r"\s*r->sr = \(uint16_t\)\(r->d\[0\] == 0u \? 4u : \(r->d\[0\] >> 28\) & 8u\);\s*")


def after_yield(L, k, Y, macro):
    """callee when line k is the flag line or the label directly behind a call that always yields, else ''"""
    code = lambda j: re.sub(r"/\*.*?\*/", "", L[j - 1]).rstrip()
    def up(j):
        j -= 1
        while j > 0 and (not code(j).strip() or code(j).lstrip().startswith(("/*", "*"))): j -= 1
        return j
    if not (SR.fullmatch(code(k)) or re.fullmatch(r"\s*L_\w+:", code(k))): return ""
    j = up(k)
    if j and not SR.fullmatch(code(k)) and SR.fullmatch(code(j)): j = up(j)
    if j < 1: return ""
    m = re.fullmatch(r"\s*CALL\(Kk_(\w{6}), 0x0*([0-9A-F]+)u, \w+\);", code(j))
    if m: return m[1] if macro and m[1] in Y and int(m[1], 16) == int(m[2], 16) else ""
    if re.fullmatch(r"\s*if \(r->pc == 0x0*CFEu\) return s?Kk_000CFE\(m, r\);", code(j)): j = up(j)
    if not re.fullmatch(r"\s*if \(r->pc == 0x0*A86u(?: \|\| r->pc == 0x0*CFEu)?\) return 0;", code(j)): return ""
    m = re.fullmatch(r"\s*if \((s?)Kk_(\w{6})\(m, r\) < 0\) return -1;", code(j := up(j)))
    if not m or m[2] not in Y: return ""
    if m[1]:                    # private copy: fine when it has no other entry, else like the shared one
        t = "\n".join(L); i = t.find(f"int sKk_{m[2]}(const f3mem_t *m, f3regs_t *r)\n{{")
        if i >= 0 and "switch (r->pc)" not in t[i:t.index("\n}", i)] and "if (r->pc ==" not in t[i:t.index("\n}", i)].replace("if (r->pc == 0x00000A86u) return 0;", "").replace("if (r->pc == 0x000A86u) return 0;", ""): return m[2]
    w = re.search(r"r->pc = (\w+);\s*$", code(up(j)))
    return m[2] if w and re.fullmatch("0x0*" + m[2].lstrip("0") + "u", w[1]) else ""


def kind(L, k, seen):
    """why line k (1-based) is not an open gap, or '' when it is one"""
    s = re.sub(r"/\*.*?\*/", "", L[k - 1]); w = L[k - 1]; j = k - 2
    while j >= 0 and (not L[j].strip() or L[j].lstrip().startswith(("/*", "*"))) and j + 1 not in seen: w += " " + L[j]; j -= 1
    if "not counted: " in w: return "impossible/trap"
    if re.search(r"return\s+-1\s*;|\bdefault\s*:|return rc;|return st;", s): return "failure exit"
    if re.fullmatch(r"\s*[A-Za-z_]\w*\s*:\s*;?\s*", s): return "label"      # no code: gcov counts only the arrivals from the line above
    if re.fullmatch(r"[\s{}]*|\s*(break|continue)\s*;", s): return "syntax"
    return ""


def main():
    no, nd = len(glob.glob(B + "/kk_*.o")), len(glob.glob(B + "/kk_*.gcda"))
    if nd < 0.9 * no: print(f"REFUSED: {nd} coverage files for {no} objects: exec_cov.py is running or did not finish. Nothing written."); return 2
    with ThreadPoolExecutor(6) as e: R = [x for x in e.map(cov, sorted(glob.glob(B + "/kk_*.o"))) if x]
    C = collections.Counter(); rows = []; Y = always(); wrong = []
    for n, f, stale in R:
        if f is None: C["files without coverage"] += 1; continue
        src = f"kaiserkn/src/{n}.c"; L = open(src, errors="replace").read().split("\n"); stale = stale or os.path.getmtime(src) > os.path.getmtime(f"{B}/{n}.o")   # replaced while this ran; C["stale files"] += stale
        cnt = collections.Counter(); own = {}
        for x in f["lines"]: cnt[x["line_number"]] += x["count"]; own.setdefault(x["line_number"], x.get("function_name", "?"))
        ent = {x["name"]: x["execution_count"] for x in f["functions"]}
        num = collections.Counter(own.values()); op = collections.defaultdict(list); un = collections.defaultdict(list)
        macro = re.search(r"#define CALL\(fn, target, ret\)(?:.*\\\n)*.*", "\n".join(L)); macro = bool(macro and "r->pc = (target)" in macro[0] and "A86u" in macro[0])
        C["executable lines"] += len(cnt); C["functions"] += len(ent)
        for k in sorted(cnt):
            if k > len(L): continue
            y = "" if stale else after_yield(L, k, Y, macro)
            if cnt[k]:
                if y and SR.fullmatch(re.sub(r"/\*.*?\*/", "", L[k - 1]).rstrip()): wrong.append(f"{n} line {k}: Kk_{y} came back without a yield")
                continue
            if y: C["unreachable: callee always yields"] += 1; un[own[k]].append(k); continue
            C["never run"] += 1; w = kind(L, k, cnt); C["  " + (w or "OPEN")] += 1
            if not w: op[own[k]].append(k)
        for g, v in ent.items():
            if not v: C["functions never entered"] += 1
            if op[g] or un[g]:
                kd = "kk" if g.startswith("Kk_") and g[3:] == n[3:] else "st"; C["  OPEN " + kd] += len(op[g])
                rows.append((len(op[g]), n[3:], g, kd, int(not v), num[g], int(stale), op[g], un[g]))
    rows.sort(key=lambda r: (-r[0], r[1], r[2]))
    open(OUT + ".tmp", "w").writelines(["# FILE\tFUNCTION\tkind\tdead\tlines\topen\tstale\topen line numbers (line_cov.py)\tunreachable: callee always yields\n"] +
        [f"{n}\t{g}\t{kd}\t{d}\t{t}\t{o}\t{s}\t{','.join(map(str, ks))}\t{','.join(map(str, us))}\n" for o, n, g, kd, d, t, s, ks, us in rows if ks])
    os.replace(OUT + ".tmp", OUT)
    open(UNR + ".tmp", "w").writelines(["# FILE\tFUNCTION\tkind\tline numbers: unreachable, callee always yields (line_cov.py)\n"] +
        [f"{n}\t{g}\t{kd}\t{','.join(map(str, us))}\n" for o, n, g, kd, d, t, s, ks, us in sorted(rows, key=lambda r: r[1:3]) if us])
    os.replace(UNR + ".tmp", UNR)
    for k, v in C.items(): print(f"{v:7d} {k}")
    print(f"open: {C['  OPEN']}/{C['executable lines']} = {100 * C['  OPEN'] / max(1, C['executable lines']):.2f}% of the executable C lines")
    for a in sys.argv[1:]:
        L = open(f"kaiserkn/src/kk_{a}.c").read().split("\n")
        for r in rows:
            if r[1] == a:
                print(f"== {a} {r[2]}")
                for k in r[7]: print(f"{k:5d} {L[k - 1][:170]}")
    for w in wrong: print("CONTRADICTION", w, "(take it off kaiserkn/work/always_yield.tsv)")
    return 1 if wrong else 0


sys.exit(main())
