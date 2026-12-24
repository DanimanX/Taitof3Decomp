#!/usr/bin/env python3
"""gap.py: complete the untranslated PATHS of kaiserkn routines (goal: 100% of instructions).

A path counts only when a MAME capture runs it: `check` builds the draft with gcov, runs it on
every capture of the routine (old fn_/seg_ ones and new gap_ ones) and refuses any newly claimed
instruction address (0xADDR comment) that sits on a line no passing capture executed.

  gap.py show ADDR             runs of ADDR not validated yet (untranslated, or translated but never
        run by a passing capture; as of the last exec_cov.py), its C file, its captures
  gap.py cap FUNC TAG STATE HOOK|- [MODE=full|seg] [EXIT=ret|PC,PC] [N=12] [MAXF=300] [F3_xxx=..]
        extra capture kaiserkn/work/ram/gap_FUNC_TAG_* (never touches the old captures).
        HOOK = PC where FUNC is injected (000276 = per frame); "-" = natural entry at FUNC.
        TAG = lowercase letters/digits. MODE=seg: the C sets r->pc to the exit (task bodies,
        explicit exits); it adds F3_EXITPC=1. MODE=full: rts-style, PC not compared.
        With an EXIT list and a HOOK, F3_INJECT_ABORT=1 is added.
  gap.py check FUNC draft.c    all captures bit-exact, 0 undecompiled, new claims executed
  gap.py accept FUNC draft.c   check, then install (takes the lock; the old file is kept in
        kaiserkn/work/gaps_prev/). Creates the entry too when FUNC is a new file.
  gap.py fix FUNC draft.c      accept a BUG FIX that adds no bytes: a capture must fail with the
        installed C and pass with the draft
  gap.py safe FUNC DRAFT        install an edit that no capture can tell apart yet (caller test, comment): all captures must still pass
  gap.py register FUNC TAG..   make captures a permanent test when the INSTALLED C passes it (C was right, only the capture was missing)
  gap.py drop FUNC TAG         delete one of YOUR gap captures that is not installed
  gap.py fulltest              (orchestrator) incremental full test"""
import collections, fcntl, glob, os, re, shutil, subprocess, sys, tempfile, time, resource
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg
import capstone
G = sg.Game("kaiserkn")
RAM, MAP, INC, HDR = "kaiserkn/work/ram", "kaiserkn/work/gap_map.tsv", "kaiserkn/tests/fn_auto.inc", "kaiserkn/src/kk_auto.h"
IQ = ["-iquote", "src/auto", "-iquote", "kaiserkn/src"]
DEFS = ["-DCMP_STACK", '-DGAME_ROM="kaiserkn/work/maincpu.bin"']
BAD = re.compile(r"not counted|not translated|no capture reach|untranslated")
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020); md.skipdata = True


os.makedirs("build/tmp", exist_ok=True); os.environ["TMPDIR"] = os.path.abspath("build/tmp")   # /tmp is a small RAM disk; gcc temporaries go to the disk


def put(path, text):
    """replace a shared file in one step, so nobody reads it half written"""
    t = f"{path}.{os.getpid()}.tmp"; open(t, "w").write(text); os.replace(t, path)


class Lock:
    def __init__(s, p): s.p = p
    def __enter__(s): s.f = open(s.p, "w"); fcntl.flock(s.f, fcntl.LOCK_EX)
    def __exit__(s, *a): s.f.close()


def code_rows():
    """functions.tsv plus extra_code.tsv (real code Ghidra left out of every function, found by outside.py)"""
    x = "kaiserkn/work/extra_code.tsv"
    return list(open("kaiserkn/work/functions.tsv")) + (list(open(x)) if os.path.exists(x) else [])


def data_ranges():
    out = []
    for f in glob.glob("kaiserkn/src/kk_*.c"):
        out += [(int(s, 16), int(e, 16)) for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read())]
    return sorted(out)


FD = "kaiserkn/work/false_decode.tsv"     # addresses inside another instruction, which the ROM runs while it never runs these (overlap.py --write)
FALSE = {int(l.split("\t")[0], 16) for l in open(FD) if l[0] != "#"} if os.path.exists(FD) else set()


def walk(a, n, data):
    """instructions of a..a+n; decoding restarts right after each DATA range, so a table never misaligns the code behind it"""
    e = a + n
    for ds, de in [d for d in data if d[1] >= a and d[0] < e] + [(e, e)]:
        if a < ds:
            for i in md.disasm(G.rom[a:ds + (10 if ds == e else 0)], a):       # the last instruction may end behind the row
                if i.address >= ds: break
                if not i.mnemonic.startswith(".") and i.address not in FALSE: yield i
        a = max(a, (de + 2) & ~1)


def insns():
    nc = {int(l.split()[0], 16) for l in open("kaiserkn/work/not_code.tsv") if l.strip() and l[0] != "#"}
    out = {}; data = data_ranges()
    for l in code_rows():
        p = l.split("\t")
        if re.fullmatch(r"[0-9A-F]{6}", p[0]) and int(p[0], 16) not in nc:
            a = int(p[0], 16)
            for i in walk(a, int(p[1]), data): out[i.address] = i.size
    return out


def line_claims(l):
    """addresses one source line claims as translated (same rule as real_cov.py)"""
    if BAD.search(l): return set()
    s = {int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]{6})(?![0-9A-Fa-f])", l)}
    for b, e in re.findall(r"0x([0-9A-Fa-f]{6})\s*(?:\.\.|-)\s*0x([0-9A-Fa-f]{6})", l):
        b, e = int(b, 16), int(e, 16)
        if 0 <= e - b <= 0x400: s |= set(range(b, e + 1))
    return s


def claims(text):
    s = set()
    for l in text.split("\n"): s |= line_claims(l)
    return s


def tree_claims(skip=None):
    s = set()
    for f in glob.glob("kaiserkn/src/*.c"):
        if f != skip: s |= claims(open(f).read())
    return s


def validated():
    """addresses the full test really executes (written by exec_cov.py)"""
    p = "kaiserkn/work/exec_good.txt"
    return {int(x, 16) for x in open(p).read().split()} if os.path.exists(p) else tree_claims()


def rows(path):
    return [l.split() for l in open(path)] if os.path.exists(path) else []


def captures(func):
    """[(prefix, mode)] of every capture that tests Kk_FUNC"""
    out = []
    for pfx, mode in re.findall(r'"Kk 0x' + func + r'[^"]*",\s*"([^"]+)",\s*Kk_' + func + r',\s*(\w+)', open(INC).read()):
        out.append((pfx, "seg" if mode == "SEGREGS" else "full"))
    have = {p for p, _ in out}
    for f, tag, mode in rows(MAP):
        p = f"{RAM}/gap_{func}_{tag}"
        if f == func and p not in have and os.path.exists(p + "_pairs.bin"): out.append((p, mode))
    return out


def limits():
    resource.setrlimit(resource.RLIMIT_CPU, (200, 200)); resource.setrlimit(resource.RLIMIT_FSIZE, (1 << 28, 1 << 28))


def objs(skip=None):
    fs = [f for f in glob.glob("kaiserkn/src/kk_*.c") if f != skip]
    with ThreadPoolExecutor(6) as ex: return list(ex.map(lambda f: sg.obj_of(G, f, IQ), fs))


def make_ar(ar, o):
    for k in range(5):      # another worker may replace an object while ar reads it: try again
        if subprocess.run(["ar", "rcs", ar, *o], stderr=subprocess.DEVNULL if k < 4 else None).returncode == 0: return
        if os.path.exists(ar): os.remove(ar)
        time.sleep(1)
    sys.exit("ar failed 5 times")


def run_all(func, src, cov=True, only=None):
    """{prefix: (ok, n, undec, tail)}, executed-line map of src (or None), error"""
    c = subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function", *IQ, "-c", src,
                        "-o", "/dev/null"], capture_output=True, text=True)
    if c.returncode: return None, None, "COMPILE ERROR:\n" + c.stderr[:3000]
    old = f"kaiserkn/src/kk_{func}.c"
    others = objs(old)
    with tempfile.TemporaryDirectory(dir="build", prefix="gap_") as T:
        d = f"{T}/draft.c"; shutil.copy(src, d)
        c = subprocess.run(["cc", "-std=c11", "-O0", "-w", *(["--coverage"] if cov else []), *IQ, "-c", d, "-o", f"{T}/draft.o"],
                           capture_output=True, text=True)
        if c.returncode: return None, None, c.stderr[:3000]
        ar = f"{T}/others.a"
        make_ar(ar, others)
        res = {}
        for k, (pfx, mode) in enumerate(x for x in captures(func) if only is None or x[0] in only):
            exe = f"{T}/t{k}"
            c = subprocess.run(["cc", "-std=c11", "-O1", "-w", *(["--coverage"] if cov else []), *IQ, *DEFS, f"-DFN1=Kk_{func}",
                                '-DFN1_ADDR=""', f'-DFN1_DIR="{pfx}"', "-DFN1_SEG" if mode == "seg" else "-DFN1_FULL",
                                "-o", exe, "tests/test_fn.c", f"{T}/draft.o", ar, "build/libf3.a"], capture_output=True, text=True)
            if c.returncode: return None, None, "LINK ERROR:\n" + c.stderr[:3000]
            try:
                with open(f"{exe}.out", "wb") as fo:
                    subprocess.run([exe], stdout=fo, stderr=subprocess.STDOUT, timeout=180, preexec_fn=limits)
            except subprocess.TimeoutExpired:
                res[pfx] = (0, 1, 0, f"TIMEOUT on {pfx}: the C loops forever"); continue
            with open(f"{exe}.out", "rb") as fo:
                fo.seek(0, 2); n = fo.tell(); fo.seek(max(0, n - 20000)); out = fo.read().decode("utf-8", "replace")
            out = "\n".join(l for l in out.splitlines() if not l.startswith("f3mem"))
            m = re.search(r"(\d+)/\s*(\d+) calls bit-exact \((\d+) undecompiled", out)
            res[pfx] = (int(m[1]), int(m[2]), int(m[3]), out[-2500:]) if m else (0, 0, 0, out[-2500:] or "crashed (no result line)")
        ex = None
        if cov and glob.glob(f"{T}/draft.gcda"):
            subprocess.run(["gcov", "-o", ".", "draft.o"], cwd=T, capture_output=True)
            if os.path.exists(f"{T}/draft.c.gcov"):
                ex = {}
                for l in open(f"{T}/draft.c.gcov", errors="replace"):
                    p = l.split(":", 2)
                    if len(p) == 3 and p[1].strip().isdigit(): ex[int(p[1])] = p[0].strip()
        return res, ex, ""


def executed_claims(text, ex):
    """addresses claimed on executed lines INSIDE a function body. A comment-only line belongs to the next code line of the same
    body; file headers and comments above a function never count (they describe, they do not translate)."""
    good = set(); pend = set(); body = False
    for n, l in enumerate(text.split("\n"), 1):
        one = not body and l[:1] not in (" ", "\t", "/", "#", "}", "") and "{" in l and l.rstrip().endswith("}") and "=" not in l.split("{")[0]
        if not body and not one:
            if l.startswith("{") or (l[:1] not in (" ", "\t", "/", "#", "}", "*", "") and re.sub(r"/\*.*?\*/", "", l).rstrip().endswith("{") and "=" not in l): body = True
            pend = set(); continue
        if body and l.startswith("}"): body = False; pend = set(); continue
        st = ex.get(n, "-"); c = line_claims(l)
        if st in ("-", ""): pend |= c; continue
        if not st.startswith(("#", "=")): good |= c | pend
        pend = set()
    return good


def check(func, src, quiet=False, fix=False, safe=False):
    text = open(src).read(); old = f"kaiserkn/src/kk_{func}.c"
    if not re.search(rf"\bint Kk_{func}\(", text): print(f"RESULT {func}: REFUSED (no int Kk_{func}())"); return None
    I = insns(); before = tree_claims() & I.keys(); val = validated()
    new = (claims(text) & I.keys()) - val
    lost = before - (tree_claims(old) | claims(text))
    if not captures(func): print(f"RESULT {func}: NO CAPTURES (gap.py cap first)"); return None
    res, ex, err = run_all(func, src)
    if res is None: print(err); print(f"RESULT {func}: BUILD/RUN FAILED"); return None
    ok = True
    for p, (a, n, u, out) in res.items():
        g = n > 0 and a == n and u == 0; ok &= g
        print(f"  {os.path.basename(p)}: {a}/{n} bit-exact, {u} undecompiled")
        if not g and not quiet: print("\n".join("    " + l for l in out.splitlines()[-22:]))
    good = executed_claims(text, ex or {})
    dead = sorted(new - good - before)
    stale = sorted((new - good) & before)
    if stale: print(f"  still to capture: {sum(I[x] for x in stale)} bytes translated here that no capture runs:", " ".join(f"{x:06X}" for x in stale[:60]))
    gain = sum(I[x] for x in new & good); loss = sum(I[x] for x in lost)
    if dead:
        print(f"  {sum(I[x] for x in dead)} bytes claimed as translated but NEVER EXECUTED by a capture (capture them, or mark those "
              "lines '(no capture reaches it yet, not counted)'):", " ".join(f"{x:06X}" for x in dead[:60]))
    if loss: print(f"  {loss} bytes no longer claimed:", " ".join(f"{x:06X}" for x in sorted(lost)[:40]))
    if safe:  # no new behaviour that a capture could show yet (a caller test, a comment): everything passes and nothing is lost
        ok = ok and not dead and not loss
        print(f"RESULT {func}: " + ("OK (safe)" if ok else "NOT ACCEPTABLE as a safe edit")); return 0 if ok else None
    if fix:   # bug fix without new bytes: the installed C must fail a capture that the draft passes
        ires, _, _ = run_all(func, old, cov=False)
        bad = [os.path.basename(p) for p, (a, n, u, _) in (ires or {}).items() if n == 0 or a != n or u]
        print("  installed C fails:", " ".join(bad) or "nothing")
        ok = ok and not dead and not loss and bool(bad)
        print(f"RESULT {func}: " + ("OK (fix)" if ok else "NOT ACCEPTABLE as a fix")); return 0 if ok else None
    ok = ok and not dead and gain > loss
    print(f"RESULT {func}: " + ("OK" if ok else "NOT ACCEPTABLE") + f", +{gain} bytes executed and bit-exact" + (f", -{loss}" if loss else ""))
    return gain - loss if ok else None


def accept(func, src, fix=False, safe=False):
    tested = {p for p, _ in captures(func)}          # a capture made while the check runs is not tested yet: do not register it
    if check(func, src, quiet=True, fix=fix, safe=safe) is None: print("REFUSED"); return 1
    dst = f"kaiserkn/src/kk_{func}.c"; isnew = not os.path.exists(dst)
    if isnew:
        stub = f"build/gapnull_{func}_{os.getpid()}.c"; weak = False
        for body in ("push_long(m, r, 0u); r->pc = 0x000A86u;", "r->a[7] += 4u;"):
            open(stub, "w").write(f'#include "kk_auto.h"\nint Kk_{func}(const f3mem_t *m, f3regs_t *r) {{ (void)m; {body} return 0; }}\n')
            res, _, _ = run_all(func, stub, cov=False)
            weak |= bool(res) and all(n and a == n for a, n, *_ in res.values())
        os.remove(stub)
        if weak: print("REFUSED: WEAK captures (a do-nothing stub passes)"); return 1
    if not isnew:
        t0 = os.path.getmtime(dst)
        if not callers_ok(func, src): print("REFUSED: this version breaks the callers listed above (keep the old contract with them, or fix them too)"); return 1
    with Lock("kaiserkn/work/night/.vlock"):
        if isnew and os.path.exists(dst): print("REFUSED: somebody installed it meanwhile, re-check"); return 1
        code = open(src).read(); os.makedirs("kaiserkn/work/gaps_prev", exist_ok=True)
        if not isnew: shutil.copy2(dst, f"kaiserkn/work/gaps_prev/kk_{func}.c.{int(time.time())}")
        if not isnew and os.path.getmtime(dst) != t0: print("REFUSED: the src file changed meanwhile, rebase your draft"); return 1
        inc = open(INC).read(); h = open(HDR).read()
        for p, mode in captures(func):
            if p in tested and f'"{p}"' not in inc:
                inc += f'    {{ "Kk 0x{func} {os.path.basename(p)[len("gap_" + func) + 1:]} gap", "{p}", Kk_{func}, {"SEGREGS" if mode == "seg" else "FULLREGS"} }},\n'
        proto = f"int Kk_{func}(const f3mem_t *m, f3regs_t *r); /* ROM 0x{func} */\n"
        if f"int Kk_{func}(" not in h: put(HDR, h.replace("/* END generated */", proto + "/* END generated */"))
        open(dst + ".tmp", "w").write(code); os.replace(dst + ".tmp", dst); put(INC, inc)
    print(f"ACCEPTED {dst}"); return 0


def cap(func, tag, state, hook, args):
    if not re.fullmatch(r"[a-z0-9]{1,12}", tag): sys.exit("TAG: lowercase letters/digits")
    pfx = f"{RAM}/gap_{func}_{tag}"
    if f'"{pfx}"' in open(INC).read(): sys.exit(f"{tag} is already an installed test of {func}: use another TAG")
    env = dict(os.environ, F3_GAME="kaiserkn", F3_FRAMEVAR="40810E", F3_GFX="1", F3_SPR="1", F3_DPRAM="1")
    o = dict(MODE="full", EXIT="ret", N="12", MAXF="300")
    for kv in args:
        k, v = kv.split("=", 1)
        if k in o: o[k] = v
        elif k.startswith("F3_") and k not in ("F3_GAME", "F3_OUT", "F3_ENTRY", "F3_EXIT", "F3_SAMPLES"): env[k] = v
        else: sys.exit("bad arg " + kv)
    if int(o["N"]) > 40: sys.exit("N <= 40 (disk)")
    env["F3_MAXFRAMES"] = o["MAXF"]
    if o["MODE"] == "seg": env["F3_EXITPC"] = "1"
    if hook != "-":
        env.update(F3_INJECT=func, F3_INJECT_AT=hook)
        if o["EXIT"] != "ret": env.setdefault("F3_INJECT_ABORT", "1")
    for f in glob.glob(pfx + "_*"): os.remove(f)
    r = subprocess.run(["timeout", "-s", "KILL", "600", "scripts/capture_fn.sh", func, o["EXIT"], o["N"], pfx, state],
                       env=env, capture_output=True, text=True)
    m = re.search(r"pairs=(\d+)", r.stdout + r.stderr); n = int(m[1]) if m else 0
    if not n:
        for f in glob.glob(pfx + "_*"): os.remove(f)
        print(f"{func} {tag} pairs=0"); print((r.stdout + r.stderr)[-400:]); return
    with Lock("kaiserkn/work/night/.gapmap"):
        rs = [x for x in rows(MAP) if x[:2] != [func, tag]] + [[func, tag, o["MODE"]]]
        put(MAP, "".join("\t".join(x) + "\n" for x in sorted(rs)))
        open("kaiserkn/work/gap_recipes.tsv", "a").write("\t".join([func, tag, state, hook, " ".join(args)]) + "\n")
    print(f"{func} {tag} {state} pairs={n}")


def drop(func, tag):
    pfx = f"{RAM}/gap_{func}_{tag}"
    if f'"{pfx}"' in open(INC).read(): sys.exit("installed test: not dropped")
    for f in glob.glob(pfx + "_*"): os.remove(f)
    with Lock("kaiserkn/work/night/.gapmap"):
        rs = [x for x in rows(MAP) if x[:2] != [func, tag]]
        put(MAP, "".join("\t".join(x) + "\n" for x in rs))
    print("dropped", func, tag)


def show(a):
    n = max(int(l.split("\t")[1]) for l in code_rows() + [f"{a}\t0"] if l.startswith(a + "\t")); x = int(a, 16); cl = tree_claims(); val = validated()
    own = [f for f in glob.glob("kaiserkn/src/*.c") if re.search(rf"ROM (?:0x[0-9A-Fa-f]{{6}},\s*)*0x{a}", open(f).read())]
    data = [(int(s, 16), int(e, 16)) for f in own for s, e in re.findall(r"DATA 0x([0-9A-Fa-f]{6})-0x([0-9A-Fa-f]{6})", open(f).read())]
    print(f"{a}: span {n} bytes, mentioned in {' '.join(own)}")
    cur = None
    def flush():
        if cur: print(f"  {cur[2]:<26} 0x{cur[0]:06X}..0x{cur[1]:06X}")
    for i in md.disasm(G.rom[x:x + n], x):
        k = i.address
        if i.mnemonic.startswith(".") or k in val or any(s <= k <= e for s, e in data): flush(); cur = None; continue
        st = "translated, never captured" if k in cl else "untranslated"
        if cur and cur[2] == st: cur[1] = k
        else: flush(); cur = [k, k, st]
    flush()
    for p, m in captures(a): print("  capture", os.path.basename(p), m)


def callers_ok(func, src):
    """run the installed tests of every routine that (transitively) calls Kk_FUNC, linked with the draft"""
    calls = {}
    for f in glob.glob("kaiserkn/src/kk_*.c"):
        me = os.path.basename(f)[3:-2]
        for x in set(re.findall(r"\bKk_([0-9A-F]{6})\b", open(f).read())) - {me}: calls.setdefault(x, set()).add(me)
    todo, aff = [func], set()
    while todo:
        for c in calls.get(todo.pop(), ()):
            if c not in aff: aff.add(c); todo.append(c)
    aff.discard(func)
    inc = [l for l in open(INC) if (m := re.search(r", Kk_([0-9A-F]{6}),", l)) and m[1] in aff]
    if not inc: return True
    print(f"testing {len(inc)} captures of {len(aff)} callers", flush=True)
    with tempfile.TemporaryDirectory(dir="build", prefix="gapcall_") as T:
        d = f"{T}/kk_{func}.c"; shutil.copy(src, d); open(f"{T}/i.inc", "w").writelines(inc)
        subprocess.run(["ar", "rcs", f"{T}/a.a", *objs(f"kaiserkn/src/kk_{func}.c")], check=True)
        c = subprocess.run(["cc", "-std=c11", "-O1", "-w", *IQ, *DEFS, f'-DGAME_INC="{os.path.abspath(T)}/i.inc"', '-DGAME_HDR="../kaiserkn/src/kk_auto.h"',
                            "-o", f"{T}/t", "tests/test_fn.c", d, f"{T}/a.a", "build/libf3.a"], capture_output=True, text=True)
        if c.returncode: print(c.stderr[-1500:]); return False
        out = subprocess.run([f"{T}/t"], capture_output=True, text=True, errors="replace").stdout
    ok = "fn: PASS (0 failing" in out[-200:]
    if not ok:
        for l in out.splitlines():
            m = re.search(r"calls bit-exact", l) and re.search(r"(\d+)/\s*(\d+) calls", l)
            if m and (m[1] != m[2] or m[2] == "0"): print("   ", l[:130])
    return ok


def register(func, *tags):
    """make gap captures a permanent test when the INSTALLED C passes them (for captures that prove code already right)"""
    src = f"kaiserkn/src/kk_{func}.c"; pfx = {t: f"{RAM}/gap_{func}_{t}" for t in tags}; bad = 0
    mode = {x[1]: x[2] for x in rows(MAP) if x[0] == func}
    for t in [t for t in tags if t not in mode]: print(f"REFUSED {func} {t}: no such capture in gap_map.tsv"); pfx.pop(t); bad = 1
    if not pfx: return 1
    t0 = os.path.getmtime(src)
    res, _, err = run_all(func, src, cov=False, only=set(pfx.values()))       # only the new ones, outside the lock: others can go on
    good = []
    for t, p in pfx.items():
        r = (res or {}).get(p)
        if r is None or r[0] != r[1] or not r[1] or r[2]: print(f"REFUSED {func} {t}: {r and r[:3]} {err[-300:] if err else ''}"); bad = 1
        else: good.append((t, p, r))
    with Lock("kaiserkn/work/night/.vlock"):
        if os.path.getmtime(src) != t0: print(f"REFUSED {func}: the src file changed meanwhile, register again"); return 1
        inc = open(INC).read()
        for t, p, r in good:
            if f'"{p}"' in inc: print("already registered", func, t); continue
            inc += f'    {{ "Kk 0x{func} {t} gap", "{p}", Kk_{func}, {"SEGREGS" if mode[t] == "seg" else "FULLREGS"} }},\n'
            print(f"REGISTERED {func} {t} {r[0]}/{r[1]}")
        put(INC, inc)
    return bad


def fulltest():
    o = objs()
    with tempfile.TemporaryDirectory(dir="build", prefix="gapfull_") as T:
        make_ar(f"{T}/a.a", o)
        c = subprocess.run(["cc", "-std=c11", "-O1", "-w", *IQ, *DEFS, '-DGAME_INC="../kaiserkn/tests/fn_auto.inc"',
                            '-DGAME_HDR="../kaiserkn/src/kk_auto.h"', "-o", f"{T}/t", "tests/test_fn.c", f"{T}/a.a", "build/libf3.a"],
                           capture_output=True, text=True)
        if c.returncode: print("fn: BUILD FAILED\n" + c.stderr[-2000:]); return 1
        with open("kaiserkn/work/fulltest.out", "wb") as fo: subprocess.run([f"{T}/t"], stdout=fo, stderr=subprocess.DEVNULL, timeout=3000)
    last = ""
    for l in open("kaiserkn/work/fulltest.out", errors="replace"):
        m = re.search(r"fn: (.*?)\s+(\d+)/\s*(\d+) calls", l)
        if m and m[2] != m[3]: print(l.rstrip()[:160])
        last = l
    print(last.strip()); return 0 if "fn: PASS (0 failing" in last else 1


if __name__ == "__main__":
    a = sys.argv[1:]
    if len(a) >= 2: a[1] = a[1].upper()
    if a[:1] == ["show"] and len(a) == 2: show(a[1])
    elif a[:1] == ["cap"] and len(a) >= 5: cap(a[1], a[2], a[3], a[4].upper(), a[5:])
    elif a[:1] == ["check"] and len(a) == 3: sys.exit(0 if check(a[1], a[2]) is not None else 1)
    elif a[:1] == ["accept"] and len(a) == 3: sys.exit(accept(a[1], a[2]))
    elif a[:1] == ["fix"] and len(a) == 3: sys.exit(accept(a[1], a[2], fix=True))
    elif a[:1] == ["safe"] and len(a) == 3: sys.exit(accept(a[1], a[2], safe=True))
    elif a[:1] == ["drop"] and len(a) == 3: drop(a[1], a[2])
    elif a[:1] == ["register"] and len(a) >= 3: sys.exit(register(a[1], *a[2:]))
    elif a == ["fulltest"]: sys.exit(fulltest())
    else: sys.exit(__doc__)
