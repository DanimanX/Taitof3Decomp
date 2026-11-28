/* ROM 0x138176: post an explosion sprite for object A4 while the A5+0x34FE
 * gate is clear. The word at A4+0x28 indexes the ROM pointer table at
 * 0x1381C2 (scale 4) for the sprite descriptor; its screen position is
 * (0x48 - A4+8, -0x1B8 - A4+0xC). The descriptor goes on the ring buffer at
 * A5+0x1D10 while the A5+0x1CF8 count is non-zero. */
#include "ea_auto.h"

int Ea_138176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0, a1, d0, d1;

    if (rd16(m, a5 + 0x34FEu) != 0u) {              /* 0x138176 tst.w $34fe(a5) */
        r->a[7] += 4u;                              /* 0x13817E rts */
        return 0;
    }

    d0 = set_word(r->d[0], rd16(m, a4 + 0x28u));    /* 0x138180 move.w $28(a4),d0 */
    a0 = rd32(m, 0x001381C2u + ((uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x138184 */

    d0 = set_word(d0, 0x0048u);                     /* 0x13818C move.w #$48,d0 */
    d1 = set_word(r->d[1], 0xFE48u);                /* 0x138190 move.w #$fe48,d1 */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a4 + 0x08u))); /* 0x138194 sub.w $8(a4),d0 */
    d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a4 + 0x0Cu))); /* 0x138198 sub.w $c(a4),d1 */

    if (rd16(m, a5 + 0x1CF8u) != 0u) {              /* 0x13819C tst.w $1cf8(a5) */
        a1 = rd32(m, a5 + 0x1D10u);                 /* 0x1381A2 movea.l $1d10(a5),a1 */
        a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1381A6 clr.w -(a1) */
        a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1381A8 */
        a1 -= 2u; wr16(m, a1, 0x007Cu);             /* 0x1381AA move.w #$7c,-(a1) */
        a1 -= 2u; wr16(m, a1, (uint16_t)d1);        /* 0x1381AE move.w d1,-(a1) */
        a1 -= 2u; wr16(m, a1, (uint16_t)d0);        /* 0x1381B0 move.w d0,-(a1) */
        a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1381B2 */
        a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1381B4 */
        a1 -= 4u; wr32(m, a1, a0);                  /* 0x1381B6 move.l a0,-(a1) */
        wr16(m, a5 + 0x1CF8u,                       /* 0x1381B8 subq.w #$1,$1cf8(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
        wr32(m, a5 + 0x1D10u, a1);                  /* 0x1381BC move.l a1,$1d10(a5) */
        r->a[1] = a1;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x1381C0 rts */
    return 0;
}
