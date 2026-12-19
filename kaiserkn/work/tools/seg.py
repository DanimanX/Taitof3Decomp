#!/usr/bin/env python3
"""seg.py: task-body SEGMENTS of kaiserkn (routines that yield with jsr $A86).

A task body never returns: `jsr $A86` saves the registers on the task's stack and
switches task; one frame later the task resumes right after that jsr. So such a
routine is verified by segments: from a resume PC (the routine's entry, or the
instruction after a `jsr $A86`) to the next arrival at 000A86 (or another exit).
The C keeps the usual signature, int Kk_FUNC(const f3mem_t *m, f3regs_t *r), and:
  - starts at r->pc (a switch on r->pc jumps to the resume label; the routine's
    entry address when r->pc is the entry),
  - at `jsr $A86` does push_long(m, r, <next insn>); r->pc = 0x000A86; return 0;
    (that is the machine state MAME sees on arrival at 000A86),
  - for any other exit listed at capture time sets r->pc to it and returns 0,
  - a path no captured segment reaches: comment '(no capture reaches it yet)' and
    return -1 (counted as undecompiled, never as a pass).
Registers D0-D7, A0-A6, SP and PC are compared (SEGREGS), plus all RAM.

  seg.py list FUNC                       resume PCs of FUNC (entry + after each jsr $A86)
  seg.py cap FUNC all|RESUME [N=20] [MAXF=1500] [STATES="P_play2500 ..."] [EXIT=000A86] [F3_xxx=..]
                                         natural capture -> kaiserkn/work/ram/seg_<ID>_* (recorded in
                                         kaiserkn/work/seg_map.tsv). "all": a pair starts at whichever
                                         resume PC of FUNC is reached first (ID = FUNC); RESUME: only
                                         that one (ID = RESUME). The regs.tsv PC column says which.
                                         When a state never reaches the task, try others (see
                                         kaiserkn/work/survey/hit_<STATE>.tsv: first frame each PC ran)
  seg.py check FUNC draft.c              run the draft on every captured segment of FUNC
  seg.py accept FUNC draft.c             (orchestrator only) check, then install it
"""
import glob, os, re, subprocess, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg

G = sg.Game("kaiserkn")
MAP = "kaiserkn/work/seg_map.tsv"
YIELD = 0x000A86


def segmap():
    m = {}
    if os.path.exists(MAP):
        for ln in open(MAP):
            f = ln.split()
            if len(f) >= 2:
                m[f[0].upper()] = f[1].upper()
    return m


def resumes(a):
    n = G.funcs.get(a, 0)
    out = [a]
    for i in sg.md.disasm(G.rom[a:a + n], a):
        if i.mnemonic.split(".")[0] in ("jsr", "bsr") and i.op_str.replace(".w", "").replace(".l", "") in ("$a86",):
            out.append(i.address + i.size)
    return out


def run_seg(func, cap, src):
    """build tests/test_fn.c in FN1_SEG mode on capture seg_<cap>; (pass, pairs, undec), text"""
    exe = f"build/kk_seg_{cap}"
    inc = ["-iquote", "src/auto", "-iquote", "kaiserkn/src"]
    c0 = subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function", *inc,
                         "-c", src, "-o", "/dev/null"], capture_output=True, text=True)
    if c0.returncode:
        return None, "COMPILE ERROR:\n" + (c0.stderr or c0.stdout)[:3000]
    others = [sg.obj_of(G, f, inc) for f in glob.glob("kaiserkn/src/kk_*.c") if not f.endswith(f"kk_{func}.c")]
    c = subprocess.run(["cc", "-std=c11", "-O1", "-w", *inc, f"-DFN1=Kk_{func}", f'-DFN1_ADDR="{cap}"',
                        '-DFN1_DIR="kaiserkn/work/ram/seg_"', "-DFN1_SEG", "-DCMP_STACK",
                        '-DGAME_ROM="kaiserkn/work/maincpu.bin"', "-o", exe, "tests/test_fn.c", src, *others,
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
    caps = sorted(r for r, f in segmap().items() if f == func and glob.glob(f"kaiserkn/work/ram/seg_{r}_pairs.bin"))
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
    for body in ("push_long(m, r, 0u); r->pc = 0x000A86u;", "r->a[7] += 4u;"):
        stub = f"build/kk_segnull_{func}.c"
        open(stub, "w").write(f'/* ROM 0x{func}: stub */\n#include "kk_auto.h"\nint Kk_{func}(const f3mem_t *m, f3regs_t *r) {{ (void)m; {body} return 0; }}\n')
        caps = sorted(r for r, f in segmap().items() if f == func and glob.glob(f"kaiserkn/work/ram/seg_{r}_pairs.bin"))
        res = [run_seg(func, cp, stub)[0] for cp in caps]
        if all(x and x[1] > 0 and x[0] == x[1] for x in res):
            print("REFUSED: WEAK (a do-nothing stub passes every segment capture)"); return
    dst = f"kaiserkn/src/kk_{func}.c"
    if os.path.exists(dst):
        print("REFUSED: already in kaiserkn/src"); return
    open(dst, "w").write(open(src).read())
    hp = "kaiserkn/src/kk_auto.h"; h = open(hp).read()
    proto = f"int Kk_{func}(const f3mem_t *m, f3regs_t *r); /* ROM 0x{func} */\n"
    if proto not in h:
        open(hp, "w").write(h.replace("/* END generated */", proto + "/* END generated */"))
    ip = "kaiserkn/tests/fn_auto.inc"; inc = open(ip).read()
    for r, f in sorted(segmap().items()):
        if f == func and glob.glob(f"kaiserkn/work/ram/seg_{r}_pairs.bin"):
            line = f'    {{ "Kk 0x{func} seg {r}", "kaiserkn/work/ram/seg_{r}", Kk_{func}, SEGREGS }},\n'
            if line not in inc:
                inc += line
    open(ip, "w").write(inc)
    print(f"ACCEPTED {dst}")


def cap(func, rs, args):
    env = dict(os.environ, F3_GAME="kaiserkn", F3_FRAMEVAR="40810E", F3_GFX="1", F3_SPR="1", F3_DPRAM="1",
               F3_EXITPC="1")
    n, maxf, states, exits = "20", "1500", "P_play2500 P_play5000 V_vs3000 P_s11_10000 P_s12_12000 A_attract1000", "000A86"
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
    for st in states.split():
        for f in glob.glob(f"kaiserkn/work/ram/seg_{rs}_*"): os.remove(f)
        r = subprocess.run(["timeout", "-s", "KILL", "900", "scripts/capture_fn.sh", rs, exits, n,
                            f"kaiserkn/work/ram/seg_{rs}", st], env=env, capture_output=True, text=True)
        m = re.search(r"pairs=(\d+)", (r.stdout or "") + (r.stderr or ""))
        if m and int(m.group(1)) > 0:
            mp = segmap(); mp[rs] = func
            open(MAP, "w").write("".join(f"{a}\t{b}\n" for a, b in sorted(mp.items())))
            print(f"{rs} (segment of {func}) {st} pairs={m.group(1)} exits={exits}"); return
    for f in glob.glob(f"kaiserkn/work/ram/seg_{rs}_*"): os.remove(f)
    print(f"{rs} (segment of {func}) - pairs=0")


if __name__ == "__main__":
    if len(sys.argv) < 3: sys.exit(__doc__)
    cmd, func = sys.argv[1], sys.argv[2].upper()
    if cmd == "list":
        a = int(func, 16)
        mp = segmap()
        for x in resumes(a):
            X = f"{x:06X}"
            have = "captured" if glob.glob(f"kaiserkn/work/ram/seg_{X}_pairs.bin") and mp.get(X) == func else "-"
            print(f"{X} {'entry' if x == a else 'after jsr $A86'} {have}")
    elif cmd == "cap" and len(sys.argv) >= 4:
        cap(func, sys.argv[3].upper(), sys.argv[4:])
    elif cmd == "check" and len(sys.argv) == 4:
        sys.exit(0 if check(func, sys.argv[3]) else 1)
    elif cmd == "accept" and len(sys.argv) == 4:
        accept(func, sys.argv[3])
    else:
        sys.exit(__doc__)
