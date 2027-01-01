#!/usr/bin/env python3
"""seg.py: SEGMENTS of pbobble3 task bodies (routines that yield with `trap #$5`; from kaiserkn/work/tools/seg.py).

`trap #$5` hands the CPU to the next task; a frame later the task resumes at the instruction after the trap. Such a
routine is verified by segments: from a resume PC (its entry, or the instruction after a trap #5) to the next exit.
Exits (EXIT= to change them): every `trap #$5`, rts, rte of the routine (the state BEFORE that instruction runs), and
001108 (the trap handler, for a trap #5 inside a callee, after the exception frame has been pushed).
The C keeps the signature int Pb_FUNC(const f3mem_t *m, f3regs_t *r) and:
  - starts at r->pc (switch on r->pc: the entry, or a resume PC),
  - at a `trap #$5` / rts / rte: r->pc = <address of that instruction>; return 0;  (do not push or pop anything)
  - a path no captured segment reaches: translate it, comment '(no capture reaches it yet, not counted)'.
D0-D7, A0-A6, SP, PC and all RAM are compared.

  seg.py list FUNC                     resume PCs and exits
  seg.py cap FUNC all|RESUME [N=20] [MAXF=1500] [STATES="P_play2500 ..."] [EXIT=..] [F3_xxx=..]   natural capture
  seg.py inj FUNC RESUME STATE HOOK [N=20] [MAXF=200] [EXIT=..] [F3_INJECT_REGS=..] [F3_POKE8=..] [F3_POKESETS=..]
                                       injected capture: RESUME is run from hook PC HOOK (0803CC: every frame) with
                                       your registers and pokes, up to the first exit
  seg.py check FUNC draft.c            run the draft on every captured segment of FUNC
  seg.py accept FUNC draft.c           (orchestrator only)
"""
import glob, os, re, subprocess, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg

G = sg.Game("pbobble3")
MAP = "pbobble3/work/seg_map.tsv"


def segmap():
    m = {}
    if os.path.exists(MAP):
        for ln in open(MAP):
            f = ln.split()
            if len(f) >= 2:
                m[f[0].upper()] = f[1].upper()
    return m


def insns(a):
    return list(sg.md.disasm(G.rom[a:a + G.funcs.get(a, 0)], a))


def istrap(i):
    return bytes(i.bytes) == b"\x4e\x45"


def resumes(a):
    return [a] + [i.address + 2 for i in insns(a) if istrap(i)]


def exits_of(a):
    return ",".join(f"{i.address:06X}" for i in insns(a) if istrap(i) or i.mnemonic in ("rts", "rte")) + ",001108"


def run_seg(func, cap, src):
    """build tests/test_fn.c in FN1_SEG mode on capture seg_<cap>; (pass, pairs, undec), text"""
    exe = f"build/pb_seg_{cap}"
    inc = ["-iquote", "src/auto", "-iquote", "pbobble3/src"]
    c0 = subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function", *inc,
                         "-c", src, "-o", "/dev/null"], capture_output=True, text=True)
    if c0.returncode:
        return None, "COMPILE ERROR:\n" + (c0.stderr or c0.stdout)[:3000]
    others = [sg.obj_of(G, f, inc) for f in glob.glob("pbobble3/src/pb_*.c") if not f.endswith(f"pb_{func}.c")]
    c = subprocess.run(["cc", "-std=c11", "-O1", "-w", *inc, f"-DFN1=Pb_{func}", f'-DFN1_ADDR="{cap}"',
                        '-DFN1_DIR="pbobble3/work/ram/seg_"', "-DFN1_SEG", "-DCMP_STACK",
                        '-DGAME_ROM="pbobble3/work/maincpu.bin"', "-o", exe, "tests/test_fn.c", src, *others,
                        "build/libf3.a"], capture_output=True, text=True)
    if c.returncode:
        return None, "COMPILE/LINK ERROR:\n" + (c.stderr or c.stdout)[:3000]
    import resource
    try:
        with open(f"{exe}.out", "wb") as fo:
            subprocess.run([exe], stdout=fo, stderr=subprocess.STDOUT, timeout=120,
                           preexec_fn=lambda: (resource.setrlimit(resource.RLIMIT_CPU, (150, 150)),
                                               resource.setrlimit(resource.RLIMIT_FSIZE, (1 << 28, 1 << 28))))
    except subprocess.TimeoutExpired:
        for f in (f"{exe}.out", exe):
            if os.path.exists(f): os.remove(f)
        return None, "TIMEOUT: the translation loops forever on the captured input"
    with open(f"{exe}.out", "rb") as fo:
        fo.seek(0, 2); n = fo.tell(); fo.seek(max(0, n - 20000))
        out = fo.read().decode("utf-8", "replace")
    os.remove(f"{exe}.out"); os.remove(exe)
    out = "\n".join(l for l in out.splitlines() if not l.startswith("f3mem:"))
    m = re.search(r"(\d+)/\s*(\d+) calls bit-exact \((\d+) undecompiled", out)
    return ((int(m.group(1)), int(m.group(2)), int(m.group(3))) if m else None), out[-2500:]


def check(func, src, quiet=False):
    caps = sorted(r for r, f in segmap().items() if f == func and glob.glob(f"pbobble3/work/ram/seg_{r}_pairs.bin"))
    if not caps:
        print(f"RESULT {func}: NO SEGMENT CAPTURES (seg.py cap {func} RESUME first)"); return False
    if f"ROM 0x{func}" not in open(src).read():
        print(f"RESULT {func}: REFUSED (the file must start with /* ROM 0x{func}: ... */)"); return False
    ok, tot = True, 0
    for cp in caps:
        res, out = run_seg(func, cp, src)
        good = bool(res and res[1] > 0 and res[0] == res[1] and res[2] == 0)
        ok &= good; tot += res[1] if res else 0
        print(f"  segment {cp}: " + (f"{res[0]}/{res[1]} bit-exact, {res[2]} undecompiled" if res else out.splitlines()[0]))
        if not good and not quiet:
            print("\n".join("    " + l for l in out.strip().splitlines()[-25:]))
    ok &= tot >= 3
    print(f"RESULT {func}: " + (f"BIT-EXACT on {len(caps)} segments, {tot} pairs" if ok else f"NOT BIT-EXACT ({tot} pairs in {len(caps)} segments)"))
    return ok


def accept(func, src):
    if not check(func, src, quiet=True):
        print("REFUSED"); return
    # weak captures: a stub that only yields (or only returns) must not pass every segment
    for body in [f"r->pc = 0x{x}u;" for x in exits_of(int(func, 16)).split(",")]:
        stub = f"build/pb_segnull_{func}.c"
        open(stub, "w").write(f'/* ROM 0x{func}: stub */\n#include "pb_auto.h"\nint Pb_{func}(const f3mem_t *m, f3regs_t *r) {{ (void)m; {body} return 0; }}\n')
        caps = sorted(r for r, f in segmap().items() if f == func and glob.glob(f"pbobble3/work/ram/seg_{r}_pairs.bin"))
        res = [run_seg(func, cp, stub)[0] for cp in caps]
        if all(x and x[1] > 0 and x[0] == x[1] for x in res):
            print("REFUSED: WEAK (a do-nothing stub passes every segment capture)"); return
    dst = f"pbobble3/src/pb_{func}.c"
    if os.path.exists(dst):
        print("REFUSED: already in pbobble3/src"); return
    open(dst, "w").write(open(src).read())
    hp = "pbobble3/src/pb_auto.h"; h = open(hp).read()
    proto = f"int Pb_{func}(const f3mem_t *m, f3regs_t *r); /* ROM 0x{func} */\n"
    if proto not in h:
        open(hp, "w").write(h.replace("/* END generated */", proto + "/* END generated */"))
    ip = "pbobble3/tests/fn_auto.inc"; inc = open(ip).read()
    for r, f in sorted(segmap().items()):
        if f == func and glob.glob(f"pbobble3/work/ram/seg_{r}_pairs.bin"):
            line = f'    {{ "Pb 0x{func} seg {r}", "pbobble3/work/ram/seg_{r}", Pb_{func}, SEGREGS }},\n'
            if line not in inc:
                inc += line
    open(ip, "w").write(inc)
    print(f"ACCEPTED {dst}")


def cap(func, rs, args, inj=None):
    env = dict(os.environ, F3_GAME="pbobble3", F3_FRAMEVAR="4079DE", F3_GFX="1", F3_SPR="1", F3_DPRAM="1", F3_EXITPC="1")
    n, maxf = "20", "200" if inj else "1500"
    states = "P_play2500 P_play5000 V_vs3000 P_select A_attract1000 A_attract4000"
    exits = exits_of(int(func, 16))
    for kv in args:
        k, v = kv.split("=", 1)
        if k == "N": n = v
        elif k == "MAXF": maxf = v
        elif k == "STATES": states = v
        elif k == "EXIT": exits = v
        elif k.startswith("F3_") and k not in ("F3_GAME", "F3_OUT", "F3_EXITPC"): env[k] = v
        else: sys.exit("bad arg " + kv)
    env["F3_MAXFRAMES"] = maxf
    if rs == "ALL":
        rs = func
        env["F3_ENTRIES"] = ",".join(f"{x:06X}" for x in resumes(int(func, 16)))
    if inj:
        states = inj[0]; env.update(F3_INJECT=rs, F3_INJECT_AT=inj[1], F3_INJECT_ABORT="1"); env.setdefault("F3_NOIRQ", "1")
    for st in states.split():
        for f in glob.glob(f"pbobble3/work/ram/seg_{rs}_*"): os.remove(f)
        r = subprocess.run(["timeout", "-s", "KILL", "900", "scripts/capture_fn.sh", rs, exits, n,
                            f"pbobble3/work/ram/seg_{rs}", st], env=env, capture_output=True, text=True)
        m = re.search(r"pairs=(\d+)", (r.stdout or "") + (r.stderr or ""))
        if m and int(m.group(1)) > 0:
            open(MAP, "a").write(f"{rs}\t{func}\n")
            open("pbobble3/work/seg_recipes.tsv", "a").write(f"{rs}\t{func}\t{st}\t{'inj:' + inj[1] if inj else 'cap'}\tEXIT={exits} {' '.join(args)}\n")
            print(f"{rs} (segment of {func}) {st} pairs={m.group(1)} exits={exits}"); return
    for f in glob.glob(f"pbobble3/work/ram/seg_{rs}_*"): os.remove(f)
    print(f"{rs} (segment of {func}) - pairs=0")


if __name__ == "__main__":
    if len(sys.argv) < 3: sys.exit(__doc__)
    cmd, func = sys.argv[1], sys.argv[2].upper()
    if cmd == "list":
        a = int(func, 16)
        mp = segmap()
        for x in resumes(a):
            X = f"{x:06X}"
            have = "captured" if glob.glob(f"pbobble3/work/ram/seg_{X}_pairs.bin") and mp.get(X) == func else "-"
            print(f"{X} {'entry' if x == a else 'after trap #5'} {have}")
        print("exits", exits_of(a))
    elif cmd == "inj" and len(sys.argv) >= 6:
        cap(func, sys.argv[3].upper(), sys.argv[6:], (sys.argv[4], sys.argv[5].upper()))
    elif cmd == "cap" and len(sys.argv) >= 4:
        cap(func, sys.argv[3].upper(), sys.argv[4:])
    elif cmd == "check" and len(sys.argv) == 4:
        sys.exit(0 if check(func, sys.argv[3]) else 1)
    elif cmd == "accept" and len(sys.argv) == 4:
        accept(func, sys.argv[3])
    else:
        sys.exit(__doc__)
