/* ROM 0x0CEA7A: keep the A4 object's +0x10 position moving along its +0x1A
 * speed towards the +0x16 target, probing the map cell at (+0xC, +0x10 +
 * 0x3A) going down or (+0xC, +0x10 + 7) going up; on a hit or on reaching the
 * target it clears +0x1E/+0x1A/+0x4, sets +0x6 = 0x80 and picks the +0xA
 * state from the distance between +0x10 and A5+0x1BCA: 1 when below 0, -1 when
 * above 0xA8, unchanged inside the {0,0xA8} dead band at 0xCEB14. */
#include "ea_auto.h"

/* CMP2.w: BCC means "inside" the SIGNED inclusive bounds {lo.w,hi.w}. */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}

int Ea_0CEA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x0CEA7A tst.w 4(a4) ; 0x0CEA7E beq.w 0x0CEADC */
    if (rd16(m, a4 + 0x04u) == 0u)
        goto lCEADC;

    /* 0x0CEA82 move.w 0x22(a4),d0 ; 0x0CEA86 add.w 0x1E(a4),d0
     * 0x0CEA8A clr.w 0x22(a4)   ; 0x0CEA8E move.w d0,0x1A(a4) */
    v = (uint16_t)(rd16(m, a4 + 0x22u) + rd16(m, a4 + 0x1Eu));
    wr16(m, a4 + 0x22u, 0u);
    wr16(m, a4 + 0x1Au, v);
    r->d[0] = set_word(r->d[0], v);

    /* 0x0CEA92 bmi.b 0x0CEAAE: negative speed moves up, probe 7 below it */
    if ((int16_t)v < 0) {
        r->d[1] = 0x00000007u;                            /* 0x0CEAAE moveq #7,d1 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu)); /* 0x0CEAB0 */
        r->d[1] = set_word(r->d[1],
                           (uint16_t)(0x0007u + rd16(m, a4 + 0x10u))); /* 0x0CEAB4 */
        push_long(m, r, 0x000CEABEu);                     /* 0x0CEAB8 jsr $BD516 */
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] == 0u)                      /* 0x0CEABE beq.b 0x0CEAC8 */
            goto lCEAC8;
        wr16(m, a4 + 0x0Au, 0x0001u);                     /* 0x0CEAC0 */
        goto lCEADC;                                      /* 0x0CEAC6 bra.b 0x0CEADC */
    }

    /* 0x0CEA94 moveq #0x3A,d1 ; 0x0CEA96/0x0CEA9A ; 0x0CEA9E jsr $BD516 */
    r->d[1] = 0x0000003Au;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1],
                       (uint16_t)(0x003Au + rd16(m, a4 + 0x10u)));
    push_long(m, r, 0x000CEAA4u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                          /* 0x0CEAA4 beq.b 0x0CEAC8 */
        goto lCEAC8;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                         /* 0x0CEAA6 move.w #$FFFF */
    goto lCEADC;                                          /* 0x0CEAAC bra.b 0x0CEADC */

lCEAC8:
    /* 0x0CEAC8 move.w 0x10(a4),d0 ; 0x0CEACC cmp.w 0x16(a4),d0
     * 0x0CEAD0 beq.b 0x0CEADC */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x10u));
    if ((uint16_t)r->d[0] == rd16(m, a4 + 0x16u))
        goto lCEADC;
    /* 0x0CEAD2 move.w 0x1A(a4),d0 ; 0x0CEAD6 add.w d0,0x10(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1Au));
    wr16(m, a4 + 0x10u,
         (uint16_t)(rd16(m, a4 + 0x10u) + (uint16_t)r->d[0]));
    r->a[7] = sp + 4u;                                    /* 0x0CEADA rts */
    return 0;

lCEADC:
    /* 0x0CEADC clr.w 0x1E(a4) ; 0x0CEAE0 clr.w 0x1A(a4)
     * 0x0CEAE4 clr.w 4(a4)   ; 0x0CEAE8 move.w #$80,6(a4) */
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x04u, 0u);
    wr16(m, a4 + 0x06u, 0x0080u);

    /* 0x0CEAEE move.w 0x10(a4),d0 ; 0x0CEAF2 sub.w 0x1BCA(a5),d0 */
    v = (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu));
    r->d[0] = set_word(r->d[0], v);

    /* 0x0CEAF6 cmp2.w 0xCEB14(pc),d0 (bounds {0,0xA8}; ext word at 0xCEAFA + 0x1A)
     * 0x0CEAFC bcc.b 0x0CEB10 */
    if (!cmp2_inside(v, rd16(m, 0x000CEB14u), rd16(m, 0x000CEB16u))) {
        /* 0x0CEAFE move.w #1,0xA(a4) ; 0x0CEB04 cmp.w 0xCEB14(pc),d0
         * 0x0CEB08 blt.b 0x0CEB10 */
        wr16(m, a4 + 0x0Au, 0x0001u);
        if ((int16_t)v >= (int16_t)rd16(m, 0x000CEB14u))
            wr16(m, a4 + 0x0Au, 0xFFFFu);                 /* 0x0CEB0A */
    }
    r->a[7] = sp + 4u;                                    /* 0x0CEB10 rts */
    return 0;
}
