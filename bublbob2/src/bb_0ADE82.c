/* ROM 0x0ADE82: increment timer A4+0x26, toggle visibility bit 2 of (A4) while
 * < 0x3C and bit 0 of A4+0x27 is set; if A5+0x6CE8 is nonzero advance state
 * A4+0x24 = 0x43, otherwise run the shared orbit step at 0x0ADEC2.
 *
 * Fixed (stack check): 0x0ADECE-0x0ADED2 move.w $28(a4),d0 ; andi.w #$ff,d0 leaves
 * D0 = the angle, which the 0x0BDD3E movem frame saves at SP-16. */
#include "bb_auto.h"

int Bb_0ADE82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int16_t t = (int16_t)(rd16(m, a4 + 0x26u) + 1u); /* 0x0ADE82 addq.w #1,$26(a4) */

    wr16(m, a4 + 0x26u, (uint16_t)t);
    if (t < 0x3C && (rd8(m, a4 + 0x27u) & 1u)) /* 0x0ADE86-0x0ADE94 */
        wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x0ADE96 bclr #2,(a4) */
    else
        wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u));  /* 0x0ADE9C bset #2,(a4) */
    if (rd8(m, a5 + 0x6CE8u) != 0u) {           /* 0x0ADEA0 tst.b $6ce8(a5) */
        wr8(m, a4 + 0x24u, 0x43u);              /* 0x0ADEA6 move.b #$43,$24(a4) */
        r->a[7] += 4u;                          /* 0x0ADEAC rts */
        return 0;
    }
    /* 0x0ADEC2: shared orbit step (animate + position relative to *A5+0x6B98) */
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
