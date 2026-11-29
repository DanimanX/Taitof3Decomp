/* ROM 0x1711B2: push a 0x12-byte sprite record onto the queue at A5+0x1D0C
 * (counter A5+0x1CF6); the colour long is fetched indirectly through A1 with a
 * signed word index in D4:
 *
 *   1711B2  tst.w $1cf6(a5) ; beq exit
 *   1711B8  a3 = long[A5+0x1D0C]
 *   1711BC  clr.w -(a3) ; clr.w -(a3) ; d2.w, d1.w, d0.w ; clr.w -(a3) x2
 *   1711CA  move.l (a1,d4.w),-(a3)        scale 1, word index sign-extended
 *   1711CE  subq.w #1,$1cf6(a5) ; long[A5+0x1D0C] = a3 ; rts
 */
#include "ea_auto.h"

int Ea_1711B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = (uint16_t)r->d[0];
    int32_t idx = (int16_t)(uint16_t)r->d[4];   /* (a1,d4.w): sign-extended */
    uint32_t a3;

    if (rd16(m, a5 + 0x1CF6u) != 0u) {          /* 0x1711B2 tst.w ; 0x1711B6 beq */
        a3 = rd32(m, a5 + 0x1D0Cu);             /* 0x1711B8 movea.l */
        a3 -= 2u; wr16(m, a3, 0u);              /* 0x1711BC clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, 0u);              /* 0x1711BE clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, d2);              /* 0x1711C0 move.w d2,-(a3) */
        a3 -= 2u; wr16(m, a3, d1);              /* 0x1711C2 move.w d1,-(a3) */
        a3 -= 2u; wr16(m, a3, d0);              /* 0x1711C4 move.w d0,-(a3) */
        a3 -= 2u; wr16(m, a3, 0u);              /* 0x1711C6 clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, 0u);              /* 0x1711C8 clr.w -(a3) */
        a3 -= 4u;                               /* 0x1711CA move.l (a1,d4.w),-(a3) */
        wr32(m, a3, rd32(m, r->a[1] + (uint32_t)idx));
        wr16(m, a5 + 0x1CF6u,                  /* 0x1711CE subq.w #1,$1cf6(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF6u) - 1u));
        wr32(m, a5 + 0x1D0Cu, a3);              /* 0x1711D2 move.l a3,$1d0c(a5) */
        r->a[3] = a3;
    }
    r->a[7] = sp + 4u;                          /* 0x1711D6 rts */
    return 0;
}
