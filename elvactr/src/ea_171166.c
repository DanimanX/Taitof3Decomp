/* ROM 0x171166: push one 18-byte record on the A5+0x1D04 queue while the free
 * counter A5+0x1CF2 is non-zero: two zero words, D2, D1, D0, two more zero
 * words and finally the long at (A1 + D4.W) (signed D4 word).
 *
 *   171166  tst.w $1cf2(a5) ; beq.b 17118a
 *   17116C  movea.l $1d04(a5),a3
 *   171170..17117C  seven predecrement word pushes (14 bytes)
 *   17117E  move.l (a1,d4.w),-(a3)
 *   171182  subq.w #$1,$1cf2(a5) ; move.l a3,$1d04(a5) ; rts */
#include "ea_auto.h"

int Ea_171166(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a3;

    if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x171166 tst.w/beq */
        goto L_17118A;

    a3 = rd32(m, a5 + 0x1D04u);                     /* 0x17116C movea.l $1d04(a5),a3 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171170 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171172 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x171174 move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x171176 move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x171178 move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17117A clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17117C clr.w -(a3) */
    a3 -= 4u;                                       /* 0x17117E move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                     (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a5 + 0x1CF2u,                           /* 0x171182 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a3);                      /* 0x171186 move.l a3,$1d04(a5) */
    r->a[3] = a3;

L_17118A:
    r->a[7] += 4u;                                  /* 0x17118A rts */
    return 0;
}
