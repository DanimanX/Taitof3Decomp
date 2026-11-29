/* ROM 0x1711FE: push one 8-word record onto the ring stack whose top pointer
 * lives at A5+0x1D14, while the free-count word at A5+0x1CFA is non-zero.
 * The record is built downward: {0,0}, D0.w, D1.w, D2.w, {0,0} and finally
 * the long at (A1 + (int16)D4.w) (brief extension 0x4000: scale 1, disp 0).
 * Only A3 (the new top) and those A5 words change. */
#include "ea_auto.h"

int Ea_1711FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3;

    if ((int16_t)rd16(m, a5 + 0x1CFAu) == 0) {      /* 0x1711FE tst.w ; 0x171202 beq */
        r->a[7] += 4u;                              /* 0x171222 rts */
        return 0;
    }

    a3 = rd32(m, a5 + 0x1D14u);                     /* 0x171204 movea.l $1d14(a5),a3 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171208 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17120A clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x17120C move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x17120E move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x171210 move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171212 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171214 clr.w -(a3) */
    a3 -= 4u;                                       /* 0x171216 move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                  (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    r->a[3] = a3;

    wr16(m, a5 + 0x1CFAu,                           /* 0x17121A subq.w #1,$1cfa(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
    wr32(m, a5 + 0x1D14u, a3);                      /* 0x17121E move.l a3,$1d14(a5) */
    r->a[7] += 4u;                                  /* 0x171222 rts */
    return 0;
}
