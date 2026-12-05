#!/usr/bin/env python3
"""trivial.py ADDR... : write bublbob2/work/drafts/trivial/bb_ADDR.c for routines
that are only `rts`, or a stack drop (addq.l #2/#8,a7 / adda.w #n,a7 /
lea (n,a7),a7) followed by `rts`, read straight from the ROM bytes. These have
weak captures by nature, so they go through `check_ea.py accept-reviewed`.
Prints the addresses written."""
import os, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
rom = open("bublbob2/work/maincpu.bin", "rb").read()
w = lambda a: int.from_bytes(rom[a:a + 2], "big")
os.makedirs("bublbob2/work/drafts/trivial", exist_ok=True)
for A in sys.argv[1:]:
    a = int(A, 16)
    op = w(a)
    if op == 0x4E75:
        n, ins, k = 0, "", 2
    elif op in (0x548F, 0x508F, 0x588F):
        n = {0x548F: 2, 0x508F: 8, 0x588F: 4}[op]; ins = f"addq.l #{n},a7"; k = 2
    elif op in (0xDEFC, 0x4FEF):
        n = w(a + 2); k = 4
        ins = f"adda.w #${n:X},a7" if op == 0xDEFC else f"lea (${n:X},a7),a7"
        if n & 0x8000: continue
    else:
        continue
    if n and w(a + k) != 0x4E75:
        continue
    what = (f"shared epilogue: drop {n} bytes of stack arguments and return" if n
            else "empty routine: return at once")
    body = (f"    r->a[7] += {n}u;   /* 0x{a:06X} {ins} */\n" if n else "")
    body += f"    r->a[7] += 4u;   /* 0x{a + (k if n else 0):06X} rts */\n"
    open(f"bublbob2/work/drafts/trivial/bb_{a:06X}.c", "w").write(
        f"/* ROM 0x{a:06X}: {what} */\n#include \"bb_auto.h\"\n\n"
        f"int Bb_{a:06X}(const f3mem_t *m, f3regs_t *r)\n{{\n    (void)m;\n{body}    return 0;\n}}\n")
    print(f"{a:06X}")
