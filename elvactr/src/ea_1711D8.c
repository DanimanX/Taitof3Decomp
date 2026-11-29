/* ROM 0x1711D8: push one 18-byte record on the A5+0x1D10 queue while the free
 * counter A5+0x1CF8 is non-zero: two zero words, D2, D1, D0, two more zero
 * words and finally the long at (A1 + D4.W) (signed D4 word).
 *
 *   1711D8  tst.w $1cf8(a5) ; beq.b 1711fc
 *   1711DE  movea.l $1d10(a5),a3
 *   1711E2..1711EE  seven predecrement word pushes (14 bytes)
 *   1711F0  move.l (a1,d4.w),-(a3)
 *   1711F4  subq.w #$1,$1cf8(a5) ; move.l a3,$1d10(a5) ; rts */
#include "ea_auto.h"

int Ea_1711D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a3;

    if (rd16(m, a5 + 0x1CF8u) == 0u)                /* 0x1711D8 tst.w/beq */
        goto L_1711FC;

    a3 = rd32(m, a5 + 0x1D10u);                     /* 0x1711DE movea.l $1d10(a5),a3 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711E2 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711E4 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x1711E6 move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x1711E8 move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x1711EA move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711EC clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1711EE clr.w -(a3) */
    a3 -= 4u;                                       /* 0x1711F0 move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                     (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a5 + 0x1CF8u,                           /* 0x1711F4 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
    wr32(m, a5 + 0x1D10u, a3);                      /* 0x1711F8 move.l a3,$1d10(a5) */
    r->a[3] = a3;

L_1711FC:
    r->a[7] += 4u;                                  /* 0x1711FC rts */
    return 0;
}
