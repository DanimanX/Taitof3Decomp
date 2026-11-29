/* ROM 0x1475B4: push one 18-byte record on the A5+0x1D18 queue, when the free
 * counter A5+0x1CFC is non-zero: two zero words, the depth word 0x80, D1, D0,
 * D4, D4 and finally the long in D6 (the same layout as 0x1474F6/0x14758E).
 *
 *   1475B4  tst.w $1cfc(a5) ; beq 1475D8
 *   1475BA  movea.l $1d18(a5),a0
 *   1475BE..1475CE  eight predecrement pushes (16 bytes + long)
 *   1475D0  subq.w #$1,$1cfc(a5) ; move.l a0,$1d18(a5) ; rts */
#include "ea_auto.h"

int Ea_1475B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CFCu) == 0u)                /* 0x1475B4 tst/beq */
        goto L_1475D8;

    a0 = rd32(m, a5 + 0x1D18u);                     /* 0x1475BA movea.l $1d18(a5),a0 */
    wr16(m, a0 - 2u, 0u);                           /* 0x1475BE clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x1475C0 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0080u);                      /* 0x1475C2 move.w #$80,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);            /* 0x1475C6 move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[0]);            /* 0x1475C8 move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475CA move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475CC move.w d4,-(a0) */
    a0 -= 2u;
    wr32(m, a0 - 4u, r->d[6]);                      /* 0x1475CE move.l d6,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CFCu,                           /* 0x1475D0 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CFCu) - 1u));
    wr32(m, a5 + 0x1D18u, a0);                      /* 0x1475D4 move.l a0,$1d18(a5) */
    r->a[0] = a0;

L_1475D8:
    r->a[7] += 4u;                                  /* 0x1475D8 rts */
    return 0;
}
