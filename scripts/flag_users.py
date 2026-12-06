#!/usr/bin/env python3
"""flag_users.py GAME : which routines return condition codes that a caller
reads. For every direct call (bsr/jsr abs/jsr pc-rel) in the Ghidra function
ranges of <game>/work/functions.tsv, scan the caller from the return address
until each flag is overwritten: a flag read first (Bcc, Scc, DBcc with a
condition, addx/subx/negx/roxl/roxr for X, move from SR/CCR) is "used". A
return (rts) with flags still live passes them on to the caller's own
callers; a tail jump (jmp/bra to another routine) passes the caller's needs
to the target. Fixed point over the call graph.
Output <game>/work/flag_users.tsv: ADDR <tab> CCR mask (hex, X=10 N=8 Z=4
V=2 C=1) <tab> first call site that reads them."""
import re, sys, capstone

G = sys.argv[1] if len(sys.argv) > 1 else "bublbob2"
rom = open(f"{G}/work/maincpu.bin", "rb").read()
md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_020)
md.detail = True
X, N, Z, V, C = 16, 8, 4, 2, 1
ALL = X | N | Z | V | C
COND = {"t": 0, "f": 0, "ra": 0, "hi": C | Z, "ls": C | Z, "cc": C, "hs": C, "cs": C, "lo": C,
        "ne": Z, "eq": Z, "vc": V, "vs": V, "pl": N, "mi": N, "ge": N | V, "lt": N | V,
        "gt": N | V | Z, "le": N | V | Z}
SETS_NZVC = {"move", "moveq", "tst", "cmp", "cmpa", "cmpi", "cmpm", "and", "andi", "or", "ori", "eor",
             "eori", "not", "clr", "ext", "extb", "swap", "mulu", "muls", "divu", "divs", "divul", "divsl",
             "tas", "rol", "ror", "bfextu", "bfexts", "bftst", "bfset", "bfclr", "bfchg", "bfins", "bfffo",
             "chk", "chk2", "cmp2"}
SETS_ALL = {"add", "addi", "addq", "sub", "subi", "subq", "neg", "negx", "addx", "subx", "asl", "asr",
            "lsl", "lsr", "roxl", "roxr", "abcd", "sbcd", "nbcd", "rtr", "rte"}
SETS_Z = {"btst", "bset", "bclr", "bchg"}
READS_X = {"addx", "subx", "negx", "roxl", "roxr", "abcd", "sbcd", "nbcd"}
KEEP = {"movea", "lea", "pea", "adda", "suba", "movem", "nop", "exg", "link", "unlk", "bra", "dbf", "dbra"}

funcs = []
for l in open(f"{G}/work/functions.tsv"):
    p = l.split("\t")
    if len(p) >= 2 and p[0][:1] in "0123456789ABCDEF":
        funcs.append((int(p[0], 16), int(p[1])))
starts = {a for a, _ in funcs}
owner = {}
code = {}
class Word:                     # a word capstone cannot decode (Line-A $Axxx, data)
    def __init__(self, a):
        self.address, self.size, self.mnemonic, self.op_str, self.operands = a, 2, "dc.w", "", []


for a, n in funcs:
    pc, end = a, a + max(n, 2)
    while pc < end:
        last = None
        for ins in md.disasm(rom[pc:end], pc):
            code[ins.address] = ins
            owner.setdefault(ins.address, a)
            last = ins
        pc = last.address + last.size if last else pc
        if pc < end:
            code[pc] = Word(pc)
            owner.setdefault(pc, a)
            pc += 2


def base(m):
    return m.split(".")[0]


def target(ins):
    """direct branch/call target: $hex (absolute or already-resolved
    displacement, as capstone prints it) or (d16,pc)"""
    o = ins.op_str.strip()
    mm = re.match(r"\$([0-9a-f]+)(\.[wl])?$", o)
    if mm:
        return int(mm.group(1), 16) & 0xFFFFFF
    mm = re.match(r"\$([0-9a-f]+)\(pc\)$", o)
    if mm:
        d = int(mm.group(1), 16)
        if d >= 0x8000:
            d -= 0x10000
        return (ins.address + 2 + d) & 0xFFFFFF
    return None


def ea_is_areg(ins):
    ops = ins.operands
    return len(ops) >= 2 and ops[-1].type == capstone.m68k.M68K_OP_REG and \
        capstone.m68k.M68K_REG_A0 <= ops[-1].reg <= capstone.m68k.M68K_REG_A7


def scan(pc, live):
    """from pc with `live` flags coming from a callee: (used mask, rts-live mask, tail targets)"""
    used, passed, tails = 0, 0, []
    seen = set()
    for _ in range(64):
        if not live or pc in seen or pc not in code:
            break
        seen.add(pc)
        ins = code[pc]
        m = base(ins.mnemonic)
        nxt = pc + ins.size
        if m.startswith("b") and m[1:] in COND and m not in ("bra", "bsr"):
            used |= live & COND[m[1:]]
            pc = nxt
            continue
        if m.startswith("s") and m[1:] in COND and m != "st":
            used |= live & COND[m[1:]]
        elif m.startswith("db") and m[2:] in COND:
            used |= live & COND[m[2:]]
            pc = nxt
            continue
        if m in READS_X:
            used |= live & X
        src0 = ins.op_str.split(",")[0].strip()
        if m == "move" and src0 in ("sr", "ccr"):
            used |= live
            break
        if m in ("rts",):
            passed |= live
            break
        if m in ("bra", "jmp"):
            t = target(ins)
            if t is None:
                break
            if t in starts and owner.get(pc) != t:
                tails.append((t, live))
                break
            pc = t
            continue
        if m in ("bsr", "jsr", "trap", "illegal") or m.startswith("dc") or m.startswith("invalid"):
            break                                   # callee / trap rewrites the flags
        if m in SETS_ALL:
            if m in ("addq", "subq") and ea_is_areg(ins):
                pass
            else:
                live &= ~ALL if m not in ("rte", "rtr") else 0
                live = 0 if m in ("rte", "rtr") else live
        elif m in SETS_NZVC:
            if m == "move" and ea_is_areg(ins):
                pass
            else:
                live &= ~(N | Z | V | C)
        elif m in SETS_Z:
            live &= ~Z
        elif m in KEEP or m in ("bsr",):
            pass
        elif m in ("andi", "ori", "eori") and ("ccr" in ins.op_str or "sr" in ins.op_str):
            used |= live
            live = 0
        pc = nxt
    return used, passed, tails


need = {}          # routine -> flags its callers read
site = {}
passes = []        # (callee, caller_func, mask): needs of caller_func & mask flow to callee
tailp = []         # (target, func, mask)
for pc, ins in code.items():
    m = base(ins.mnemonic)
    if m not in ("bsr", "jsr"):
        continue
    t = target(ins)
    if t is None:
        continue
    used, passed, tails = scan(pc + ins.size, ALL)
    if used:
        need[t] = need.get(t, 0) | used
        site.setdefault(t, pc)
    if passed:
        passes.append((t, owner[pc], passed))
    for tt, lv in tails:
        passes.append((t, tt, 0))    # callee flags reach a tail-called routine: not a read
# tail jumps out of a routine: the routine's callers' needs flow to the target
for pc, ins in code.items():
    m = base(ins.mnemonic)
    if m in ("bra", "jmp"):
        t = target(ins)
        if t is not None and t in starts and owner.get(pc) != t:
            tailp.append((t, owner[pc]))
# indirect calls whose return flags are read (found by scanning them too):
# 0x0A9A9A jsr ([$a9b84,pc,d0.w*4]) after andi.w #7,d0 -> entries 0-7 all
# 0x0A9DA0, then bcs.b
if G == "bublbob2":
    need[0x0A9DA0] = need.get(0x0A9DA0, 0) | C
    site.setdefault(0x0A9DA0, 0x0A9A9A)
changed = True
while changed:
    changed = False
    for callee, f, mask in passes:
        v = need.get(f, 0) & mask
        if v & ~need.get(callee, 0):
            need[callee] = need.get(callee, 0) | v
            site.setdefault(callee, f)
            changed = True
    for t, f in tailp:
        v = need.get(f, 0)
        if v & ~need.get(t, 0):
            need[t] = need.get(t, 0) | v
            site.setdefault(t, f)
            changed = True
with open(f"{G}/work/flag_users.tsv", "w") as fo:
    for a in sorted(need):
        fo.write(f"{a:06X}\t{need[a]:02X}\t{site[a]:06X}\n")
print(len(need), "routines have callers that read their flags")
