/* ROM 0x0ADEB8: orbit inward around *A5+0x6B98 by advancing angle byte A4+0x29
 * by 4 and shrinking radius A4+0x2A by 8 until underflow; on underflow set
 * A5+0x6CE9 = 1 and either launch into state 0x44 (if A5+0x6A4C < 0x01010101)
 * or clear (A4).
 *
 * Fixed (stack check): D0 keeps the angle from 0x0ADECE (move.w/andi.w), which
 * the 0x0BDD3E movem frame saves at SP-16. */
#include "bb_auto.h"

int Bb_0ADEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t rad;

    wr8(m, a4 + 0x29u, (uint8_t)(rd8(m, a4 + 0x29u) + 4u)); /* 0x0ADEB8 addq.b #4,$29(a4) */
    rad = rd16(m, a4 + 0x2Au);
    wr16(m, a4 + 0x2Au, (uint16_t)(rad - 8u));  /* 0x0ADEBC subq.w #8,$2a(a4) */
    if (rad < 8u) {                             /* 0x0ADEC0 bcs.b $adf14 */
        wr8(m, a5 + 0x6CE9u, 1u);               /* 0x0ADF14 move.b #1,$6ce9(a5) */
        if ((int32_t)rd32(m, a5 + 0x6A4Cu) >= 0x01010101) { /* 0x0ADF1A cmpi.l ; bge */
            wr32(m, a4, 0u);                    /* 0x0ADF44 clr.l (a4) */
        } else {
            uint16_t idx = (uint16_t)(rd16(m, a4 + 0x2Cu) & 3u); /* 0x0ADF24-0x0ADF28 */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
            wr32(m, a4 + 0x2Cu, rd32(m, 0x000ADF48u + (uint32_t)idx * 4u)); /* 0x0ADF2C */
            wr32(m, a4 + 0x28u, rd32(m, 0x000ADF58u + (uint32_t)idx * 4u)); /* 0x0ADF34 */
            wr8(m, a4 + 0x24u, 0x44u);          /* 0x0ADF3C move.b #$44,$24(a4) */
        }
        r->a[7] += 4u;                          /* 0x0ADF42 / 0x0ADF46 rts */
        return 0;
    }
    r->a[7] -= 4u; wr32(m, r->a[7], a4);        /* 0x0ADEC2 pea (a4) */
    push_long(m, r, 0x000ADECAu);               /* 0x0ADEC4 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0ADECA lea $4(a7),a7 */
    {
        uint16_t ang = rd16(m, a4 + 0x28u) & 0xFFu; /* 0x0ADECE-0x0ADED2 */
        uint32_t d0, d1, a1;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | ang; /* 0x0ADECE move.w $28(a4),d0 */
        push_word(m, r, ang);                   /* 0x0ADED6 move.w d0,-(a7) */
        push_word(m, r, rd16(m, a4 + 0x2Au));   /* 0x0ADED8 */
        push_long(m, r, 0u);                    /* 0x0ADEDC */
        push_long(m, r, 0u);                    /* 0x0ADEE2 */
        push_long(m, r, 0x000ADEEEu);           /* 0x0ADEE8 jsr $bdd3e */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        d0 = rd32(m, r->a[7] + 4u);             /* 0x0ADEEE move.l 4(a7),d0 */
        d1 = rd32(m, r->a[7]);                  /* 0x0ADEF2 move.l (a7),d1 */
        r->a[7] += 0x0Cu;                       /* 0x0ADEF4 adda.w #$c,a7 */
        a1 = rd32(m, a5 + 0x6B98u);             /* 0x0ADEF8 */
        r->a[1] = a1;
        d0 += rd32(m, a1 + 6u);                 /* 0x0ADEFC */
        wr32(m, a4 + 6u, d0);                   /* 0x0ADF00 */
        r->d[0] = d0;
        d1 += rd32(m, a1 + 0x0Au);              /* 0x0ADF04 */
        wr32(m, a4 + 0x0Au, d1);                /* 0x0ADF08 */
        r->d[1] = d1;
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x10u)); /* 0x0ADF0C */
    }
    r->a[7] += 4u;                              /* 0x0ADF12 rts */
    return 0;
}
