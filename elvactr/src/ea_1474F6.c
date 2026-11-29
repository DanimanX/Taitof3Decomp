/* ROM 0x1474F6: push one 18-byte record on the A5+0x1D04 queue, when the free
 * counter A5+0x1CF2 is non-zero: two zero words, the depth word 0x80, D1, D0,
 * D4, D4 and finally the long in D6 (same layout as 0x14758E/0x1475DA).
 *
 *   1474F6  tst.w $1cf2(a5) ; beq 14751A
 *   1474FC  movea.l $1d04(a5),a0
 *   147500..147510  eight predecrement pushes (16 bytes + long)
 *   147512  subq.w #$1,$1cf2(a5) ; move.l a0,$1d04(a5) ; rts */
#include "ea_auto.h"

int Ea_1474F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x1474F6 tst/beq */
        goto L_14751A;

    a0 = rd32(m, a5 + 0x1D04u);                     /* 0x1474FC movea.l $1d04(a5),a0 */
    wr16(m, a0 - 2u, 0u);                           /* 0x147500 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x147502 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0080u);                      /* 0x147504 move.w #$80,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);            /* 0x147508 move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[0]);            /* 0x14750A move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x14750C move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x14750E move.w d4,-(a0) */
    a0 -= 2u;
    wr32(m, a0 - 4u, r->d[6]);                      /* 0x147510 move.l d6,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CF2u,                           /* 0x147512 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a0);                      /* 0x147516 move.l a0,$1d04(a5) */
    r->a[0] = a0;

L_14751A:
    r->a[7] += 4u;                                  /* 0x14751A rts */
    return 0;
}
