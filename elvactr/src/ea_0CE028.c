/* ROM 0x0CE028: elevator-car dispatcher on the platform record at A4. The mode
 * word A4+4 picks the landing-arrival tick 0x0CEBD8 (0 = car at rest), the
 * guard + cell step pair 0x0CE834/0x0CEA7A (positive = car moving) or the cell
 * step 0x0CEA7A alone (negative = car falling). */
#include "ea_auto.h"

/* cmp2.w (addr),Dn: C set when Dn falls OUTSIDE the signed {lo,hi} pair read
 * from the two words at addr (the pair is reversed when lo > hi). */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);

    return (lo <= hi) ? !((int16_t)v >= lo && (int16_t)v <= hi)
                      : !((int16_t)v > hi || (int16_t)v < lo);
}

/* ROM 0x0BD516: solid-tile probe. D0.w = x, D1.w = y; the cell indices are
 * (x - A5+0x998) >> 2 and (y - A5+0x99A) >> 1, the row offset comes from the
 * A5+0x994 pointer table, and the probed bit is bit D0 of that row (bftst
 * (a0){D0:1}). D0.w becomes 0xFFFF when the bit is set, else 0; outside the
 * grid it is 0. Clobbers D1 and A0, pops its return address. */
static uint16_t s_bd516(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, bit;
    uint16_t t;
    int set;

    /* 0x0BD516 sub.w $998(a5),d0 ; 0x0BD51A asr.w #2,d0 ; 0x0BD51C cmp.w */
    t = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    t = (uint16_t)((int16_t)t >> 2);
    d0 = set_word(d0, t);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))      /* 0x0BD520 bcc.b $bd542 */
        goto miss;

    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #1,d1 ; 0x0BD528 cmp.w */
    t = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    t = (uint16_t)((int16_t)t >> 1);
    d1 = set_word(d1, t);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))      /* 0x0BD52C bcc.b $bd542 */
        goto miss;

    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){D0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    bit = d0;                                       /* memory: full offset */
    set = (rd8(m, a0 + (bit >> 3)) & (uint8_t)(0x80u >> (bit & 7u))) != 0u;
    d0 = set_word(d0, set ? 0xFFFFu : 0x0000u);
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0BD540 rts */
    return (uint16_t)d0;

miss:
    r->d[0] = 0u;                                   /* 0x0BD542 moveq #0,d0 */
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0BD544 rts */
    return 0u;
}

/* ROM 0x0CED60: one-sided gate for the elevator at A4 (the 0x0CECE0 body
 * without the 0x38 offset). D0 holds the jump-table record (kept in A1), A0
 * the platform record whose +4 word goes to D2. The flag word A4+0xA is
 * negative: re-arm it to -1 and flip to 1 when A4+0x10 - A5+0x1BCA does not
 * exceed (A1); otherwise arm 1 and flip to -1 when that value drops below
 * (A1+2). Both exits fall into the shared tail 0x0CEC4E. */
static int s_ced60(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a1 = r->d[0];                          /* 0x0CED60 movea.l d0,a1 */
    uint32_t d0, d2;

    r->a[1] = a1;
    d2 = set_word(r->d[2], rd16(m, r->a[0] + 0x0004u)); /* 0x0CED62 move.w $4(a0),d2 */

    if ((int16_t)rd16(m, a4 + 0x000Au) < 0) {       /* 0x0CED66 tst.w ; bpl $ced8a */
        wr16(m, a4 + 0x000Au, 0xFFFFu);             /* 0x0CED6C */
        /* 0x0CED72 move.w $10(a4),d0 ; 0x0CED76 sub.w $1bca(a5),d0 ;
         * 0x0CED7A cmp.w (a1),d0 ; 0x0CED7C bgt.w $cec4e */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0010u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
        r->d[0] = d0;
        if ((int16_t)(uint16_t)d0 <= (int16_t)rd16(m, a1))
            wr16(m, a4 + 0x000Au, 1u);              /* 0x0CED80 move.w #$1 */
        /* 0x0CED86 bra.w $cec4e */
    } else {
        wr16(m, a4 + 0x000Au, 1u);                  /* 0x0CED8A */
        /* 0x0CED90 move.w $10(a4),d0 ; 0x0CED94 sub.w $1bca(a5),d0 ;
         * 0x0CED98 cmp.w $2(a1),d0 ; 0x0CED9C blt.w $cec4e */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0010u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
        r->d[0] = d0;
        if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a1 + 0x0002u))
            wr16(m, a4 + 0x000Au, 0xFFFFu);         /* 0x0CEDA0 */
        /* 0x0CEDA6 bra.w $cec4e */
    }

    r->d[2] = d2;
    return Ea_0CEC4E(m, r);                         /* 0x0CEC4E shared tail */
}

/* ROM 0x0CEBD8: the landing-arrival tick of the car at A4 while A4+4 is clear.
 * A4+6 counts down first (still above zero = nothing to do). The car has to be
 * the platform of one of the two elevator records A5-0x842 / A5+0x9A (their
 * +0x42 owner pointer); otherwise 0x0CEDF6 gets (A4, -1, A4+0xA). For a car
 * record the flag word A4+0xA / A4+0x46 of both elevators and the ownership
 * comparisons select one of the 16 records at 0x0CEC5E (8 bytes each, handler
 * pointer at +4), which the ROM jumps to with D0 = the record address. */
static int s_cebd8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2;
    uint16_t t;

    /* 0x0CEBD8 subq.w #1,$6(a4) ; 0x0CEBDC bgt.b $cec02 */
    t = (uint16_t)(rd16(m, a4 + 0x0006u) - 1u);
    wr16(m, a4 + 0x0006u, t);
    if ((int16_t)t > 0) {
        r->a[7] += 4u;                              /* 0x0CEC02 rts */
        return 0;
    }

    a0 = a5 - 0x0842u;                              /* 0x0CEBDE lea -$842(a5),a0 */
    a1 = a5 + 0x009Au;                              /* 0x0CEBE2 lea $9a(a5),a1 */
    r->a[1] = a1;                                   /* kept on the 0x0CEBF2 path */
    if (rd32(m, a0 + 0x0042u) != a4 &&              /* 0x0CEBE6 cmpa.l ; beq $cec04 */
        rd32(m, a1 + 0x0042u) != a4) {              /* 0x0CEBEC cmpa.l ; beq $cec04 */
        /* 0x0CEBF2 move.w $a(a4),-(a7) ; 0x0CEBF6 move.w #$ffff,-(a7) ;
         * 0x0CEBFA movea.l a4,a0 ; 0x0CEBFC bsr.w $cedf6 */
        push_word(m, r, rd16(m, a4 + 0x000Au));
        push_word(m, r, 0xFFFFu);
        r->a[0] = a4;
        push_long(m, r, 0x000CEC00u);
        Ea_0CEDF6(m, r);
        r->a[7] += 4u;                              /* 0x0CEC00 addq.w #$4,a7 */
        r->a[7] += 4u;                              /* 0x0CEC02 rts */
        return 0;
    }

    /* 0x0CEC04 moveq #$ff,d2 ; 0x0CEC06 moveq #$0,d1 */
    d2 = 0xFFFFFFFFu;
    d1 = 0u;

    /* 0x0CEC08 tst.w $2(a1) ; 0x0CEC0C bpl.b $cec24 */
    if ((int16_t)rd16(m, a1 + 0x0002u) < 0) {
        /* 0x0CEC0E cmpa.l $42(a1),a4 ; 0x0CEC12 seq.b d0 ;
         * 0x0CEC14 andi.w #$40,d0 ; 0x0CEC18 or.w d0,d1 */
        if (rd32(m, a1 + 0x0042u) == a4)
            d1 |= 0x0040u;
        /* 0x0CEC1A move.w $46(a1),d0 ; 0x0CEC1E andi.w #$10,d0 ; 0x0CEC22 */
        d1 |= rd16(m, a1 + 0x0046u) & 0x0010u;
    }
    /* 0x0CEC24 tst.w $2(a0) ; 0x0CEC28 bpl.b $cec40 */
    if ((int16_t)rd16(m, a0 + 0x0002u) < 0) {
        /* 0x0CEC2A cmpa.l $42(a0),a4 ; 0x0CEC2E seq.b d0 ;
         * 0x0CEC30 andi.w #$20,d0 ; 0x0CEC34 or.w d0,d1 */
        if (rd32(m, a0 + 0x0042u) == a4)
            d1 |= 0x0020u;
        /* 0x0CEC36 move.w $46(a0),d0 ; 0x0CEC3A andi.w #$8,d0 ; 0x0CEC3E */
        d1 |= rd16(m, a0 + 0x0046u) & 0x0008u;
    }

    /* 0x0CEC40 move.l #$cec5e,d0 ; 0x0CEC46 add.l d1,d0 ;
     * 0x0CEC48 jmp ([$4,d0.l]) -- handler long at record+4 */
    d0 = 0x000CEC5Eu + d1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;

    switch (d1) {                                   /* 0x0CEC5E table, 8-byte records */
    case 0x0000u: case 0x0008u: case 0x0010u: case 0x0018u:
        return Ea_0CEC4E(m, r);                     /* 0x0CEC4E */
    case 0x0020u: case 0x0030u: case 0x0060u:
        return Ea_0CECE0(m, r);                     /* 0x0CECE0 */
    case 0x0028u: case 0x0038u: case 0x0078u:
        return Ea_0CEDAC(m, r);                     /* 0x0CEDAC */
    case 0x0040u: case 0x0048u:
        r->a[0] = a1;                               /* 0x0CECDE movea.l a1,a0 */
        return Ea_0CECE0(m, r);
    case 0x0050u: case 0x0058u:
        r->a[0] = a1;                               /* 0x0CEDAA movea.l a1,a0 */
        return Ea_0CEDAC(m, r);
    case 0x0068u:
        return s_ced60(m, r);                       /* 0x0CED60 */
    case 0x0070u:
        r->a[0] = a1;                               /* 0x0CED5E movea.l a1,a0 */
        return s_ced60(m, r);
    }
    return 0;
}

/* ROM 0x0CEA7A: the platform-cell step of the car at A4 while A4+4 is not
 * clear. The movement A4+0x22 is folded into the latched delta A4+0x1A; a
 * non-negative delta probes the pixel plane 0x0BD516 at (A4+0xC, A4+0x10+0x3A)
 * and sets the direction word A4+0xA to -1 (solid ahead) or reaches the
 * arrival test, a negative one probes at +7 and sets +1. Unless A4+0x10
 * already equals the target A4+0x16 the delta is added to A4+0x10 and the
 * routine returns; on arrival A4+0x1E/+0x1A/+4 are cleared, A4+6 reloads 0x80
 * and A4+0xA is re-armed to 1 / -1 from the cmp2 window at 0x0CEB14. */
static void s_cea7a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd16(m, a4 + 0x0004u) == 0u)                /* 0x0CEA7A tst.w ; beq.w $ceadc */
        goto L_CEADC;

    /* 0x0CEA82 move.w $22(a4),d0 ; 0x0CEA86 add.w $1e(a4),d0 ;
     * 0x0CEA8A clr.w $22(a4) ; 0x0CEA8E move.w d0,$1a(a4) */
    d0 = (uint16_t)(rd16(m, a4 + 0x0022u) + rd16(m, a4 + 0x001Eu));
    wr16(m, a4 + 0x0022u, 0u);
    wr16(m, a4 + 0x001Au, d0);
    r->d[0] = set_word(r->d[0], d0);

    if ((int16_t)d0 >= 0) {                         /* 0x0CEA92 bmi.b $ceaae */
        /* 0x0CEA94 moveq #$3a,d1 ; 0x0CEA96 move.w $c(a4),d0 ;
         * 0x0CEA9A add.w $10(a4),d1 ; 0x0CEA9E jsr $bd516 */
        r->d[1] = 0x0000003Au;
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));
        r->d[1] = set_word(r->d[1], (uint16_t)(0x003Au + rd16(m, a4 + 0x0010u)));
        push_long(m, r, 0x000CEAA4u);
        if (s_bd516(m, r) != 0u) {                  /* 0x0CEAA4 beq.b $ceac8 */
            wr16(m, a4 + 0x000Au, 0xFFFFu);         /* 0x0CEAA6 */
        } else {
            goto L_CEAC8;
        }
        goto L_CEADC;                               /* 0x0CEAAC bra.b $ceadc */
    }

    /* 0x0CEAAE moveq #$7,d1 ; 0x0CEAB0 move.w $c(a4),d0 ;
     * 0x0CEAB4 add.w $10(a4),d1 ; 0x0CEAB8 jsr $bd516 */
    r->d[1] = 0x00000007u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)(0x0007u + rd16(m, a4 + 0x0010u)));
    push_long(m, r, 0x000CEABEu);
    if (s_bd516(m, r) != 0u) {                      /* 0x0CEABE beq.b $ceac8 */
        wr16(m, a4 + 0x000Au, 0x0001u);             /* 0x0CEAC0 */
    } else {
        goto L_CEAC8;
    }
    goto L_CEADC;                                   /* 0x0CEAC6 bra.b $ceadc */

L_CEAC8:
    /* 0x0CEAC8 move.w $10(a4),d0 ; 0x0CEACC cmp.w $16(a4),d0 ;
     * 0x0CEAD0 beq.b $ceadc */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0010u));
    if ((uint16_t)r->d[0] == rd16(m, a4 + 0x0016u))
        goto L_CEADC;
    /* 0x0CEAD2 move.w $1a(a4),d0 ; 0x0CEAD6 add.w d0,$10(a4) ; 0x0CEADA rts */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x001Au));
    wr16(m, a4 + 0x0010u,
         (uint16_t)(rd16(m, a4 + 0x0010u) + (uint16_t)r->d[0]));
    r->a[7] += 4u;
    return;

L_CEADC:
    /* 0x0CEADC clr.w $1e(a4) ; 0x0CEAE0 clr.w $1a(a4) ; 0x0CEAE4 clr.w $4(a4) ;
     * 0x0CEAE8 move.w #$80,$6(a4) */
    wr16(m, a4 + 0x001Eu, 0u);
    wr16(m, a4 + 0x001Au, 0u);
    wr16(m, a4 + 0x0004u, 0u);
    wr16(m, a4 + 0x0006u, 0x0080u);
    /* 0x0CEAEE move.w $10(a4),d0 ; 0x0CEAF2 sub.w $1bca(a5),d0 ;
     * 0x0CEAF6 cmp2.w $ceb14(pc),d0 ; 0x0CEAFC bcc.b $ceb10 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0010u) - rd16(m, a5 + 0x1BCAu));
    r->d[0] = set_word(r->d[0], d0);
    if (!cmp2_out(m, 0x000CEB14u, d0))
        goto L_CEB10;
    wr16(m, a4 + 0x000Au, 0x0001u);                 /* 0x0CEAFE */
    /* 0x0CEB04 cmp.w $ceb14(pc),d0 ; 0x0CEB08 blt.b $ceb10 */
    if ((int16_t)d0 < (int16_t)rd16(m, 0x000CEB14u))
        goto L_CEB10;
    wr16(m, a4 + 0x000Au, 0xFFFFu);                 /* 0x0CEB0A */

L_CEB10:
    r->a[7] += 4u;                                  /* 0x0CEB10 rts */
}

int Ea_0CE028(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint16_t mode = rd16(m, a4 + 0x0004u);

    /* 0x0CE028 tst.w $4(a4) ; 0x0CE02C beq.w $cebd8 ; 0x0CE030 bmi.w $cea7a */
    if (mode == 0u)
        return s_cebd8(m, r);
    if ((int16_t)mode < 0) {
        s_cea7a(m, r);
        return 0;
    }

    /* 0x0CE034 bra.w $cea66: 0x0CEA66 bsr.w $ce834 ; 0x0CEA6A bsr.w $cea7a ;
     * 0x0CEA6E rts */
    push_long(m, r, 0x000CEA6Au);
    Ea_0CE834(m, r);
    push_long(m, r, 0x000CEA6Eu);
    s_cea7a(m, r);
    r->a[7] += 4u;                                  /* 0x0CEA6E rts */
    return 0;
}
