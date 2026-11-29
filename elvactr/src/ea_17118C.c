/* ROM 0x17118C: push one 18-byte record on the A5+0x1D08 queue while the free
 * counter A5+0x1CF4 is non-zero: two zero words, D2, D1, D0, two more zero
 * words and finally the long at (A1 + D4.W) (signed D4 word).
 *
 *   17118C  tst.w $1cf4(a5) ; beq.b 1711b0
 *   171192  movea.l $1d08(a5),a3
 *   171196..1711A2  seven predecrement word pushes (14 bytes)
 *   1711A4  move.l (a1,d4.w),-(a3)
 *   1711A8  subq.w #$1,$1cf4(a5) ; move.l a3,$1d08(a5) ; rts */
#include "ea_auto.h"

int Ea_17118C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a3;

    if (rd16(m, a5 + 0x1CF4u) == 0u)                /* 0x17118C tst.w/beq */
        goto L_1711B0;

    a3 = rd32(m, a5 + 0x1D08u);                     /* 0x171192 movea.l $1d08(a5),a3 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171196 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171198 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x17119A move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x17119C move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x17119E move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711A0 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711A2 clr.w -(a3) */
    a3 -= 4u;                                       /* 0x1711A4 move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                     (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a5 + 0x1CF4u,                           /* 0x1711A8 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
    wr32(m, a5 + 0x1D08u, a3);                      /* 0x1711AC move.l a3,$1d08(a5) */
    r->a[3] = a3;

L_1711B0:
    r->a[7] += 4u;                                  /* 0x1711B0 rts */
    return 0;
}
