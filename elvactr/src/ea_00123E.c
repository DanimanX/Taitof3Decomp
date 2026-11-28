/* ROM 0x00123E: build the four tilemap layer scroll/zoom register pairs at
 * 0x660000..0x66000E (each layer's x from the not'ed and >>10 scaled long at
 * A5-0x7EEA.., its y from the >>9 scaled one) plus the two global values at
 * 0x660018/0x66001A and the 0x66001E word, adding the per-layer offsets taken
 * from the ten words at 0x4000D8.  When A5-0x7EC2 (the screen-flip flag) is
 * set the eight longs are negated for the arithmetic and negated back
 * afterwards, so they end up unchanged.  The tail 0x005018 publishes the
 * sprite scroll registers at 0x600024/0x600026 and their 0x8000 twins from
 * A5+0x1CD6/A5+0x1CDA. */
#include "ea_auto.h"

/* One bfins D0,<ea>{4:12}: bits 4..15 of the word (the low 12 bits) take the
 * low 12 bits of D0, bits 0..3 stay. */
static uint16_t bfins_4_12(uint16_t d0, uint16_t old)
{
    return (uint16_t)((old & 0xF000u) | ((uint16_t)d0 & 0x0FFFu));
}

/* ROM 0x005018: the sprite scroll half.  D0 and A0 survive; the write to
 * +0x8004/+0x8006 is the second half of the 64 KiB sprite window. */
static void h_5018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600020u;                     /* 0x005018 lea.l $600020.l,a0 */

    /* 0x00501E move.w $1cd6(a5),d0 ; 0x005022 bfins d0,$4(a0){4:12} ;
     * 0x005028 bfins d0,+$8004(a0){4:12} */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1CD6u));
    wr16(m, a0 + 0x0004u, bfins_4_12((uint16_t)r->d[0], rd16(m, a0 + 0x0004u)));
    wr16(m, a0 + 0x8004u, bfins_4_12((uint16_t)r->d[0], rd16(m, a0 + 0x8004u)));
    /* 0x005032 move.w $1cda(a5),d0 ; 0x005036 bfins d0,$6(a0){4:12} ;
     * 0x00503C bfins d0,+$8006(a0){4:12} */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1CDAu));
    wr16(m, a0 + 0x0006u, bfins_4_12((uint16_t)r->d[0], rd16(m, a0 + 0x0006u)));
    wr16(m, a0 + 0x8006u, bfins_4_12((uint16_t)r->d[0], rd16(m, a0 + 0x8006u)));

    r->a[0] = a0;                                  /* left behind by 0x005018 */
    r->a[7] += 4u;                                 /* 0x005046 rts */
}

/* The eight scroll sources: A5-relative long, shift, not'ed first, and the
 * 0x660000-based destination word. */
static const struct {
    uint16_t off;
    unsigned shift;
    int invert;
    uint16_t dst;
} scroll[8] = {
    { 0x7EEAu, 10u, 1, 0x0000u },   /* 0x001278 -> 0x660000 */
    { 0x7EE6u,  9u, 0, 0x0008u },   /* 0x001288 -> 0x660008 */
    { 0x7EE2u, 10u, 1, 0x0002u },   /* 0x001296 -> 0x660002 */
    { 0x7EDEu,  9u, 0, 0x000Au },   /* 0x0012A6 -> 0x66000a */
    { 0x7EDAu, 10u, 1, 0x0004u },   /* 0x0012B4 -> 0x660004 */
    { 0x7ED6u,  9u, 0, 0x000Cu },   /* 0x0012C4 -> 0x66000c */
    { 0x7ED2u, 10u, 1, 0x0006u },   /* 0x0012D2 -> 0x660006 */
    { 0x7ECEu,  9u, 0, 0x000Eu },   /* 0x0012E2 -> 0x66000e */
};

int Ea_00123E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    unsigned i;

    /* 0x00123E move.w -$7f14(a5),$66001e.l */
    wr16(m, 0x0066001Eu, rd16(m, a5 - 0x7F14u));

    /* 0x001246 lea.l $4000d8.l,a0 ; 0x00124C moveq #$a,d1 ;
     * 0x00124E moveq #$9,d2 */
    a0 = 0x004000D8u;
    r->d[1] = 0x0000000Au;
    r->d[2] = 0x00000009u;

    /* 0x001250 tst.w -$7ec2(a5) ; 0x001254 beq.w $1278 :
     * 0x001258..0x001274 neg.l on the eight source longs */
    if (rd16(m, a5 - 0x7EC2u) != 0u) {
        for (i = 0; i < 8u; ++i) {
            uint32_t p = a5 - scroll[i].off;

            wr32(m, p, 0u - rd32(m, p));
        }
    }

    /* 0x001278..0x0012EA: the eight 0x660000 register words */
    for (i = 0; i < 8u; ++i) {
        r->d[0] = rd32(m, a5 - scroll[i].off);          /* move.l -$7e__ (a5),d0 */
        if (scroll[i].invert)                            /* 0x00127C not.w d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)~r->d[0]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> scroll[i].shift); /* asr.l d1/d2,d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a0)));
        a0 += 2u;                                        /* add.w (a0)+,d0 */
        wr16(m, 0x00660000u + scroll[i].dst, (uint16_t)r->d[0]);
    }

    /* 0x0012F0 tst.w -$7ec2(a5) ; 0x0012F4 beq.w $1318 :
     * 0x0012F8..0x001314 neg.l back, so the longs end as they started */
    if (rd16(m, a5 - 0x7EC2u) != 0u) {
        for (i = 0; i < 8u; ++i) {
            uint32_t p = a5 - scroll[i].off;

            wr32(m, p, 0u - rd32(m, p));
        }
    }

    /* 0x001318 move.w -$7eca(a5),d0 ; 0x00131C add.w (a0)+,d0 ;
     * 0x00131E move.w d0,$660018.l */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7ECAu));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a0)));
    a0 += 2u;
    wr16(m, 0x00660018u, (uint16_t)r->d[0]);

    /* 0x001324 move.w -$7ec6(a5),d0 ; 0x001328 add.w (a0)+,d0 ;
     * 0x00132A move.w d0,$66001a.l */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7EC6u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a0)));
    a0 += 2u;
    wr16(m, 0x0066001Au, (uint16_t)r->d[0]);

    /* 0x001330 jsr $5018.l ; 0x001336 rts */
    push_long(m, r, 0x001336u);
    h_5018(m, r);
    r->a[7] += 4u;
    return 0;
}
