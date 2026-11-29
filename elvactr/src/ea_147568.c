/* ROM 0x147568: push one 18-byte record on the A5+0x1D10 queue while the free
 * counter A5+0x1CF8 is non-zero: two zero words, the constant $80, D1, D0, D4,
 * D4 again, and finally the long in D6.
 *
 *   147568  tst.w $1cf8(a5) ; beq.b 14758c
 *   14756E  movea.l $1d10(a5),a0
 *   147572..147580  seven predecrement word pushes (14 bytes)
 *   147582  move.l d6,-(a0)
 *   147584  subq.w #$1,$1cf8(a5) ; move.l a0,$1d10(a5) ; rts */
#include "ea_auto.h"

int Ea_147568(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF8u) == 0u)                /* 0x147568 tst.w/beq */
        goto L_14758C;

    a0 = rd32(m, a5 + 0x1D10u);                     /* 0x14756E movea.l $1d10(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x147572 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x147574 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0080u);                 /* 0x147576 move.w #$80,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);       /* 0x14757A move.w d1,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);       /* 0x14757C move.w d0,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[4]);       /* 0x14757E move.w d4,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[4]);       /* 0x147580 move.w d4,-(a0) */
    a0 -= 4u; wr32(m, a0, r->d[6]);                 /* 0x147582 move.l d6,-(a0) */
    wr16(m, a5 + 0x1CF8u,                           /* 0x147584 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
    wr32(m, a5 + 0x1D10u, a0);                      /* 0x147588 move.l a0,$1d10(a5) */
    r->a[0] = a0;

L_14758C:
    r->a[7] += 4u;                                  /* 0x14758C rts */
    return 0;
}
