/* ROM 0x171224: push one 18-byte record on the A5+0x1D18 queue, when the free
 * counter A5+0x1CFC is non-zero: two zero words, D2, D1, D0, two more zero
 * words and finally the long at (A1 + D4.W) (signed D4 word).
 *
 *   171224  tst.w $1cfc(a5) ; beq 171248
 *   17122A  movea.l $1d18(a5),a3
 *   17122E..17123C  eight predecrement pushes (16 bytes + long)
 *   171240  subq.w #$1,$1cfc(a5) ; move.l a3,$1d18(a5) ; rts */
#include "ea_auto.h"

int Ea_171224(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a3;

    if (rd16(m, a5 + 0x1CFCu) == 0u)                /* 0x171224 tst/beq */
        goto L_171248;

    a3 = rd32(m, a5 + 0x1D18u);                     /* 0x17122A movea.l $1d18(a5),a3 */
    wr16(m, a3 - 2u, 0u);                           /* 0x17122E clr.w -(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, 0u);                           /* 0x171230 clr.w -(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, (uint16_t)r->d[2]);            /* 0x171232 move.w d2,-(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, (uint16_t)r->d[1]);            /* 0x171234 move.w d1,-(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, (uint16_t)r->d[0]);            /* 0x171236 move.w d0,-(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, 0u);                           /* 0x171238 clr.w -(a3) */
    a3 -= 2u;
    wr16(m, a3 - 2u, 0u);                           /* 0x17123A clr.w -(a3) */
    a3 -= 2u;
    wr32(m, a3 - 4u,                                /* 0x17123C move.l (a1,d4.w),-(a3) */
         rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    a3 -= 4u;
    wr16(m, a5 + 0x1CFCu,                           /* 0x171240 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CFCu) - 1u));
    wr32(m, a5 + 0x1D18u, a3);                      /* 0x171244 move.l a3,$1d18(a5) */
    r->a[3] = a3;

L_171248:
    r->a[7] += 4u;                                  /* 0x171248 rts */
    return 0;
}
