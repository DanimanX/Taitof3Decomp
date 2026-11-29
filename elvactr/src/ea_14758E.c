/* ROM 0x14758E: push one 18-byte record on the A5+0x1D14 queue, when the free
 * counter A5+0x1CFA is non-zero: two zero words, the depth word 0x80, D1, D0,
 * D4, D4 and finally the long in D6 (the 0x1475DA layout for the other queue).
 *
 *   14758E  tst.w $1cfa(a5) ; beq 1475B2
 *   147594  movea.l $1d14(a5),a0
 *   147598..1475A8  eight predecrement pushes (16 bytes + long)
 *   1475AA  subq.w #$1,$1cfa(a5) ; move.l a0,$1d14(a5) ; rts */
#include "ea_auto.h"

int Ea_14758E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CFAu) == 0u)                /* 0x14758E tst/beq */
        goto L_1475B2;

    a0 = rd32(m, a5 + 0x1D14u);                     /* 0x147594 movea.l $1d14(a5),a0 */
    wr16(m, a0 - 2u, 0u);                           /* 0x147598 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x14759A clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0080u);                      /* 0x14759C move.w #$80,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);            /* 0x1475A0 move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[0]);            /* 0x1475A2 move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475A4 move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475A6 move.w d4,-(a0) */
    a0 -= 2u;
    wr32(m, a0 - 4u, r->d[6]);                      /* 0x1475A8 move.l d6,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CFAu,                           /* 0x1475AA subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
    wr32(m, a5 + 0x1D14u, a0);                      /* 0x1475AE move.l a0,$1d14(a5) */
    r->a[0] = a0;

L_1475B2:
    r->a[7] += 4u;                                  /* 0x1475B2 rts */
    return 0;
}
