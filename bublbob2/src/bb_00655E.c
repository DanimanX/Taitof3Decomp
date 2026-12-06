/* ROM 0x00655E: line-RAM scroll/blend word setup: read the boot flag word at
 * 0x400000 (A5-0x8000); if it is non-zero write 0x0800 to 0x6261C2, else write
 * 0x0800 to 0x626000. Entered with one long argument on the stack, dropped
 * unused.
 * Fix: the capture stops at the rts (SP = entry+4), so the trailing rts +4
 * must not be applied. */
#include "bb_auto.h"

int Bb_00655E(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                            /* 0x00655E addq.l #4,a7 (drop the argument) */
    if (rd16(m, r->a[5] - 0x8000u) != 0u)     /* 0x006560 tst.w -0x8000(a5) ; 0x006564 bne.b 0x6570 */
        wr16(m, 0x6261C2u, 0x0800u);          /* 0x006570 move.w #$800,$6261c2.l */
    else
        wr16(m, 0x626000u, 0x0800u);          /* 0x006566 move.w #$800,$626000.l */
    /* 0x00656E / 0x006578 rts: capture exit PC, SP unchanged */
    return 0;
}
