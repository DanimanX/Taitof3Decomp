/* ROM 0x158042: lift-off state select - when the +0x56 timer has run out,
 * reload it with 0x12C and pick the "up" (+0xAC = 0, script 0x15810C) or the
 * "forward" (+0xAC = 1, script 0x158418) ladder step by the +0xBA flag; both
 * arms point +0x20 at the +0x34 box, clear +0x44 and jump to the 0x3AAC task
 * step. With the timer still running it jumps straight to 0x3AAC. */
#include "ea_auto.h"

int Ea_158042(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd16(m, a4 + 0x56u) != 0u)                  /* 0x158042 tst.w $56(a4) */
        return Ea_003AAC(m, r);                     /* 0x158046 bne.w $158092 */

    wr16(m, a4 + 0x56u, 0x012Cu);                   /* 0x15804A move.w #$12c */

    if (rd16(m, a4 + 0xBAu) != 0u) {                /* 0x158050 tst.w $ba(a4) */
        wr16(m, a4 + 0xACu, 0u);                    /* 0x158058 move.w #$0 */
        wr32(m, a4 + 0x1Cu, 0x0015810Cu);           /* 0x15805E move.l #$15810c */
        a0 = a4 + 0x34u;                            /* 0x158066 lea.l $34(a4),a0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x20u, a0);                    /* 0x15806A move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                    /* 0x15806E clr.w $44(a4) */
        return Ea_003AAC(m, r);                     /* 0x158072 jmp $3aac.l */
    }

    wr16(m, a4 + 0xACu, 1u);                        /* 0x158078 move.w #$1 */
    wr32(m, a4 + 0x1Cu, 0x00158418u);               /* 0x15807E move.l #$158418 */
    a0 = a4 + 0x34u;                                /* 0x158086 lea.l $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x20u, a0);                        /* 0x15808A move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x15808E clr.w $44(a4) */
    return Ea_003AAC(m, r);                         /* 0x158092 jmp $3aac.l */
}
