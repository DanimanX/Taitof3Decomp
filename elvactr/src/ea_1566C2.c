/* ROM 0x1566C2: object-state entry (the tail of the object setup block that
 * starts with the `lea 0x34(A4),A0` at 0x1566BE). It stores that A0 pointer
 * into the object record's +0x20 field, clears the +0x44 frame countdown and
 * tail-jumps (jmp, not jsr) into the shared per-frame object body at 0x3AAC,
 * which does the actual work and returns through its own rts at 0x3A78.
 *
 * Captured at that jump (F3_EXIT=3AAC, F3_INJECT_ABORT=1): at the moment
 * 0x3AAC is entered only the two writes below are visible, no register has
 * changed and SP still holds the caller's return address -- the tail jmp
 * never pops it. */
#include "ea_auto.h"

int Ea_1566C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x20u, r->a[0]);              /* 0x1566C2 move.l A0,0x20(A4) */
    wr16(m, a4 + 0x44u, 0u);                   /* 0x1566C6 clr.w 0x44(A4) */
    /* 0x1566CA jmp 0x3AAC: registers and SP untouched */
    return 0;
}
