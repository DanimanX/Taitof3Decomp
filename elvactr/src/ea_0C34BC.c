/* ROM 0x0C34BC: one per-frame step of an Elevator Action Returns actor (A4). */
#include "ea_auto.h"

/* ---- 0x0BD516 / 0x0BD546: map-cell and object-box probes --------------- */

/* cmp2.w (ea),Dn against the signed bound pair at (ea, ea+2): 1 when the
 * value is outside the range (a reversed pair wraps, as the ROM allows). */
static int cmp2_out(uint16_t v, uint16_t lo, uint16_t hi)
{
    int16_t s = (int16_t)v, l = (int16_t)lo, h = (int16_t)hi;

    if (l <= h)
        return !(s >= l && s <= h);
    return !(s > h || s < l);
}

/* 0x0BD516: probe one tile: D0.b = 0xFFFF when bit 7 of the tile byte is set,
 * 0 otherwise; D0/D1 hold the scaled grid coordinates, A0 the tile byte. */
static int h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *pd0, uint32_t *pd1,
                   uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            int32_t off = (int32_t)(int16_t)x;
            uint32_t bits;
            uint32_t tile;

            a0 = rd32(m, a5 + 0x0994u);              /* 0x0BD530 movea.l $994(a5),a0 */
            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            tile = a0 + (uint32_t)(off >> 3);        /* 0x0BD538 bftst (a0){D0:1} */
            bits = (uint32_t)(rd8(m, tile) >> (7u - ((uint32_t)off & 7u))) & 1u;
            /* 0x0BD53E sne.b d0 ; 0x0BD540 ext.w d0 */
            d0 = set_word((uint32_t)off, bits ? 0xFFFFu : 0u);
            *pa0 = a0;
            z = (bits == 0u);
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    return z;
}

/* 0x0BD546: region lookup over the count at 0x41B818 and the record pointers
 * at 0x41B81C (box 1 at +0x34/+0x3C, optional box 2 at +0x24/+0x2C).
 * D0 = 1 first box, 2 second box, 0 none; the grid-hit path leaves 0xFFFF.
 * Returns 0 when the probe is free (D0.w = 0), nonzero otherwise. */
static int h_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                   uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint32_t d2 = r->d[2], a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);

    z = h_BD516(m, a5, &d0, &d1, &a0);               /* 0x0BD54A bsr 0x0BD516 */

    /* 0x0BD54C movem.w (a7)+,d0-d1: the saved words come back sign-extended;
     * the bne below then tests the flags 0x0BD516 left behind. */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        *pd0 = d0; *pd1 = d1; *pa0 = a0;
        r->a[7] += 4u;                               /* 0x0BD59C rts */
        return 2;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u; *pd1 = d1; *pa0 = a0;
        r->a[7] += 4u;                               /* 0x0BD59C rts */
        return 0;
    }
    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, a1);

    d2 = set_word(d2, rd16(m, 0x41B818u));           /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea.l $41B81C,a1 */
    d2w = (uint16_t)d2;
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD574 cmp2.w $3c(a0),d1 ; bcc */
        if (!cmp2_out((uint16_t)d0, rd16(m, a0 + 0x34u), rd16(m, a0 + 0x36u)) &&
            !cmp2_out((uint16_t)d1, rd16(m, a0 + 0x3Cu), rd16(m, a0 + 0x3Eu))) {
            res = 1;                                 /* 0x0BD5A6 moveq #1,d0 */
            break;
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD582/0x0BD58A cmp2.w $24/$2c(a0) ; bcc */
        if (rd32(m, a0 + 0x24u) != 0u &&
            !cmp2_out((uint16_t)d0, rd16(m, a0 + 0x24u), rd16(m, a0 + 0x26u)) &&
            !cmp2_out((uint16_t)d1, rd16(m, a0 + 0x2Cu), rd16(m, a0 + 0x2Eu))) {
            res = 2;                                 /* 0x0BD59E moveq #2,d0 */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2,0x0BD56A */
        if (d2w == 0xFFFFu)
            break;                                   /* 0x0BD596 movem.l (a7)+ */
    }
    d2 = rd32(m, r->a[7] + 0u);                      /* 0x0BD596 movem.l (a7)+,d2/a1 */
    a1 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pd1 = d1;
    *pa0 = a0;                                       /* the record just scanned */
    if (res == 0) {
        *pd0 = 0u;                                   /* 0x0BD59A moveq #0,d0 */
    } else {
        *pd0 = (uint32_t)res;                        /* 0x0BD5A2/0x0BD5AA moveq */
    }
    r->a[7] += 4u;                                   /* rts */
    return res;
}

/* 0x0C0196: fall through into the 0x0C019E easing only when A4+0x7E is clear. */
static void h_0C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x007Eu) != 0u) {          /* 0x0C019A bne.w 0x0C03CA */
        r->a[7] += 4u;                               /* 0x0C03CA rts */
        return;
    }
    (void)Ea_0C019E(m, r);                           /* 0x0C019E fall-through */
}

/* Push template/selector/mirror for 0x0BFA46 and read back the X/Y words it
 * leaves in the long argument slot, then drop all three arguments. */
static void call_BFA46(const f3mem_t *m, f3regs_t *r, uint32_t tpl, uint16_t sel,
                       uint16_t mirror, uint32_t ret, uint16_t *px, uint16_t *py)
{
    push_word(m, r, mirror);
    push_word(m, r, sel);
    push_long(m, r, tpl);
    push_long(m, r, ret);
    (void)Ea_0BFA46(m, r);
    *px = rd16(m, r->a[7] + 0u);
    *py = rd16(m, r->a[7] + 2u);
    r->a[7] += 8u;
}

/* 0x0C04A2: place the sprite anchor words A4+0x8E..0x94, either from the
 * record's byte pair at +0x1C (when ([A4+0x72],0x0C) is set) or from the two
 * 0x0BFA46 probe pairs (0x0C04F0 arm). */
static void h_0C04A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t rec = rd32(m, a4 + 0x009Cu);
    uint32_t d0, d1, d2, d3, d4;
    uint16_t x, y;

    if (rd16(m, rd32(m, a4 + 0x0072u) + 0x000Cu) != 0u) {  /* 0x0C04A2 beq 0x0C04F0 */
        uint32_t a0 = rec + 0x001Cu;                 /* 0x0C04AC lea.l ([$9c,a4],$1c),a0 */

        r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)rd8(m, a0));        /* 0x0C04B4 */
        r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u));   /* 0x0C04B6 */
        r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u));                             /* 0x0C04B8 */
        d0 = set_word(r->d[0], (uint16_t)(int16_t)(uint8_t)r->d[0]);   /* 0x0C04BA ext.w */
        d1 = set_word(r->d[1], (uint16_t)(int16_t)(uint8_t)r->d[1]);   /* 0x0C04BC ext.w */
        d2 = set_word(r->d[2], (uint16_t)(int16_t)(uint16_t)r->d[2]);  /* 0x0C04BE ext.w */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        d0 = (uint16_t)(d0 + d1);                    /* 0x0C04C0 add.w d1,d0 */
        d0 = (uint16_t)((int16_t)d0 >> 1);           /* 0x0C04C2 asr.w #1 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        if (rd16(m, a4 + 0x006Au) != 0u) {           /* 0x0C04C4 beq 0x0C04DE */
            uint32_t frame = rd32(m, rec);           /* 0x0C04CA movea.l ([$9c,a4]),a0 */
            uint16_t w = rd16(m, frame + 2u);        /* 0x0C04D0 move.w $2(a0),d1 */

            w = (uint16_t)(w + 1u);                  /* 0x0C04D4 addq.w #1 */
            w = (uint16_t)(w << 4);                  /* 0x0C04D6 lsl.w #4 */
            w = (uint16_t)(w - 1u);                  /* 0x0C04D8 subq.w #1 */
            d0 = (uint16_t)(0u - d0);                /* 0x0C04DA neg.w d0 */
            d0 = (uint16_t)(d0 + w);                 /* 0x0C04DC add.w d1,d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
        }
        wr16(m, a4 + 0x008Eu, (uint16_t)d0);         /* 0x0C04DE */
        wr16(m, a4 + 0x0090u, (uint16_t)d2);         /* 0x0C04E2 */
        wr16(m, a4 + 0x0092u, (uint16_t)d0);         /* 0x0C04E6 */
        wr16(m, a4 + 0x0094u, (uint16_t)d2);         /* 0x0C04EA */
        return;                                      /* 0x0C04EE rts */
    }

    /* 0x0C04F0: selector from the record long, mirrored by A4+0x6A. */
    d3 = set_word(r->d[3], rd16(m, rec + 0x0008u));  /* 0x0C04F0 move.w ([$9c,a4],$8),d3 */
    r->d[3] = d3;
    if ((uint16_t)d3 <= 3u && rd16(m, a4 + 0x006Au) != 0u)
        d3 = (uint16_t)(d3 ^ 1u);                    /* 0x0C0504 eori.w #1 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    call_BFA46(m, r, rec, (uint16_t)d3, rd16(m, a4 + 0x006Au), 0x0C0518u, &x, &y);
    d0 = x;                                          /* 0x0C0518 move.w (a7)+,d0 */
    d1 = y;                                          /* 0x0C051A move.w (a7)+,d1 */
    d2 = rd16(m, a4 + 0x00E6u);                      /* 0x0C051E */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu))    /* 0x0C0522 ble */
        d2 = rd16(m, a4 + 0x00EEu);                  /* 0x0C0528 */
    if ((int16_t)d0 < (int16_t)d2)                   /* 0x0C052C bge */
        d0 = d2;                                     /* 0x0C0530 */
    d2 = rd16(m, a4 + 0x00E8u);                      /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x00F0u))    /* 0x0C053A bge */
        d2 = rd16(m, a4 + 0x00F0u);                  /* 0x0C053C */
    if ((int16_t)d0 > (int16_t)d2)                   /* 0x0C0542 ble */
        d0 = d2;                                     /* 0x0C0544 */
    wr16(m, a4 + 0x008Eu, (uint16_t)d0);             /* 0x0C0546 */
    wr16(m, a4 + 0x0090u, (uint16_t)d1);             /* 0x0C054A */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    d4 = (uint16_t)r->d[4];                          /* 0x0C054E cmpi.w #$3,d4 */
    if ((uint16_t)d4 > 3u)                           /* 0x0C0552 bhi 0x0C0598 */
        goto l0598;
    d4 = (uint16_t)(d4 ^ 1u);                        /* 0x0C0556 eori.w #1 */
    r->d[4] = set_word(r->d[4], d4);
    call_BFA46(m, r, rec, (uint16_t)d4, rd16(m, a4 + 0x006Au), 0x0C056Au, &x, &y);
    d0 = x;                                          /* 0x0C056A move.w (a7)+,d0 */
    d1 = y;                                          /* 0x0C056C */
    d2 = rd16(m, a4 + 0x00E6u);                      /* 0x0C0570 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu))    /* 0x0C0574 ble */
        d2 = rd16(m, a4 + 0x00EEu);                  /* 0x0C057A */
    if ((int16_t)d0 < (int16_t)d2)                   /* 0x0C057E bge */
        d0 = d2;                                     /* 0x0C0582 */
    d2 = rd16(m, a4 + 0x00E8u);                      /* 0x0C0584 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x00F0u))    /* 0x0C058C bge */
        d2 = rd16(m, a4 + 0x00F0u);                  /* 0x0C058E */
    if ((int16_t)d0 > (int16_t)d2)                   /* 0x0C0594 ble */
        d0 = d2;                                     /* 0x0C0596 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
l0598:
    wr16(m, a4 + 0x0092u, (uint16_t)d0);             /* 0x0C0598 */
    wr16(m, a4 + 0x0094u, (uint16_t)d1);             /* 0x0C059C */
}

/* 0x0C20D6: contact probe in front of the object. Leaves D2.w = 0xFF (-1)
 * when the way is blocked by a live object, 0 otherwise. */
static void h_0C20D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint16_t w;

    if (rd32(m, a4 + 0x009Cu) == 0u)                 /* 0x0C20D6 beq.w 0x0C216A */
        goto l216a;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C20E2 bmi.w */
        goto l216a;
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)         /* 0x0C20EA ble */
        goto l216a;
    if (rd16(m, a4 + 0x0046u) != 0u)                 /* 0x0C20F0 bne */
        goto l216a;

    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x00E2u) + rd16(m, a4 + 0x00A0u))); /* 0x0C20F2 */
    d3 = set_word(d3, rd16(m, a4 + 0x0066u));        /* 0x0C20FA */
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);   /* 0x0C20FE */
    d0 &= 0x00002000u;                               /* 0x0C2106 andi.l #$2000 */
    if (d0 != 0u) {                                  /* 0x0C210C beq */
        if (rd16(m, a4 + 0x006Au) != 0u)             /* 0x0C2112 bne */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u));   /* 0x0C2118 */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u));   /* 0x0C2114 */
    }
    d1 = set_word(d3, (uint16_t)d3);                 /* 0x0C211A move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C211E addq.w #1,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C2126u);                      /* 0x0C2120 jsr $bd8ce */
    (void)Ea_0BD8CE(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00EAu) + rd16(m, a4 + 0x00A4u))); /* 0x0C2126 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C212E subq.w #1,d1 */
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0)   /* 0x0C2132 bgt */
        goto l216a;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0)); /* 0x0C2134 sub.w d0,d3 */
    d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C2136 move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C2138 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0C2140u);                      /* 0x0C213A jsr $bd546 */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)(uint16_t)d0 >= 0)                  /* 0x0C2140 bpl 0x0C216A */
        goto l216a;

    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00F4u) + rd16(m, a4 + 0x00A4u))); /* 0x0C2142 */
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C214A */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0C2152u);                      /* 0x0C214C jsr $bd546 */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)(uint16_t)d0 <= 0)                  /* 0x0C2152 ble 0x0C216A */
        goto l216a;
    w = (uint16_t)((uint16_t)d0 - 2u);               /* 0x0C2154 subq.w #2,d0 */
    d0 = set_word(d0, w);
    if (w != 0u)                                     /* 0x0C2156 bne */
        goto l216a;
    if (rd16(m, a0 + 0x0004u) == 0u)                 /* 0x0C2158 beq */
        goto l216a;
    if ((int16_t)rd16(m, a0 + 0x001Eu) >= 0)         /* 0x0C2162 bge */
        goto l216a;
    d3 = set_word(d3, (uint16_t)(0u - (uint16_t)d3)); /* 0x0C2164 neg.w d3 */
    d2 = set_word(d2, 0x00FFu);                      /* 0x0C2166 moveq #$ff,d2 */
    goto out;

l216a:
    d2 = set_word(d2, 0u);                           /* 0x0C216A moveq #$0,d2 */
out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                                   /* 0x0C216C rts */
}

/* 0x0C2416: HUD strip (0x0C25A6), the A4+0x70 frame timer and the sprite
 * emission for the current animation frame (0x0BDE8C, 0x2F3A, 0x34A0). */
static void h_0C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a1, rec;
    uint16_t w;

    push_long(m, r, 0x0C241Au);                      /* 0x0C2416 bsr.w $c25a6 */
    (void)Ea_0C25A6(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];

    wr16(m, a4 + 0x0846u, 0u);                       /* 0x0C241A clr.w */
    w = rd16(m, a4 + 0x0070u);                       /* 0x0C241E tst.w $70(a4) */
    if ((int16_t)w >= 0)                             /* 0x0C2422 bmi */
        wr16(m, a4 + 0x0070u, (uint16_t)(w - 1u));   /* 0x0C2424 subq.w #1 */

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0C2428 beq.w 0x0C24CC */
        goto l24cc;
    rec = rd32(m, a4 + 0x009Cu);
    if ((rd32(m, rec + 0x0020u) & 0x00400000u) == 0u) /* 0x0C2430 bftst {9:1} */
        goto l24cc;
    if ((int16_t)rd16(m, rec + 0x002Eu) < 0) {       /* 0x0C2446 bpl 0x0C2462 */
        if ((int16_t)rd16(m, a4 + 0x0070u) < 0)      /* 0x0C244C bmi.w */
            goto l24cc;
        wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));   /* 0x0C2450 */
        wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));   /* 0x0C2456 */
        wr16(m, a4 + 0x0070u, 0xFFFFu);                 /* 0x0C245C */
    }
    a1 = rd32(m, rec + 0x002Au);                     /* 0x0C2462 movea.l ([$9c,a4],$2a),a1 */
    d1 = set_word(d1, rd16(m, a1));                  /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    if ((uint16_t)d1 != 0u) {                        /* 0x0C246C beq 0x0C2484 */
        uint32_t t = (uint16_t)rd16(m, a5 - 0x785Eu);   /* 0x0C246E */

        t = (uint16_t)((t << 8) | (t >> 8));             /* 0x0C2472 rol.w #8 */
        t = (uint16_t)t * (uint16_t)d1;                  /* 0x0C2474 mulu.w d1,d0 */
        t = (t << 16) | (t >> 16);                       /* 0x0C2476 swap d0 */
        d0 = set_word(d0, (uint16_t)(t << 3));           /* 0x0C2478 lsl.w #3 */
        if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) <= 0)
            goto l24cc;                                  /* 0x0C247A ble.w */
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0C2482 adda.w d0,a1 */
    }
    d0 = set_word(d0, rd16(m, a4 + 0x0004u));            /* 0x0C2484 move.w $4(a4),d0 */
    a1 = rd32(m, a1 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0C2488 */
    r->a[1] = a1;
    d1 = set_word(d1, rd16(m, a4 + 0x082Eu));            /* 0x0C248C */
    d0 = set_word(d0, rd16(m, a4 + 0x082Cu));            /* 0x0C2490 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C249Au);                          /* 0x0C2494 jsr $bde8c */
    (void)Ea_0BDE8C(m, r);
    d0 = r->d[0];

    d3 = set_word(d3, rd16(m, a1 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0)); /* 0x0C249A */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x082Cu) - rd16(m, a5 + 0x1BC8u)));  /* 0x0C249E */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x00A0u));  /* 0x0C24A6 subi.w #$a0 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0C24AA asr.w #1 */
    push_word(m, r, (uint16_t)d3);                       /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x0C24B4u);                          /* 0x0C24AE jsr $2f3a */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                       /* 0x0C24B4 addq.l #2,a7 */
    if ((int16_t)rd16(m, rec + 0x0030u) < 0) {           /* 0x0C24B6 bpl 0x0C24CC */
        push_word(m, r, (uint16_t)d2);                   /* 0x0C24C0 */
        push_word(m, r, (uint16_t)d3);                   /* 0x0C24C2 */
        push_long(m, r, 0x0C24CAu);                      /* 0x0C24C4 jsr $34a0 */
        (void)Ea_0034A0(m, r);
        r->a[7] += 4u;                                   /* 0x0C24CA addq.l #4,a7 */
    }

l24cc:
    wr16(m, a4 + 0x0830u, rd16(m, a4 + 0x0080u));    /* 0x0C24CC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                   /* 0x0C24D2 rts */
}

/* 0x0C2226: the shared state-entry body of 0x0C2204 / 0x0C2216 for the
 * descriptor A0 selected from the table. */
static void h_0C2226(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a3 = r->a[3];
    uint32_t d0, d1, d3, d4;
    uint16_t x, y;

    wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x006Au));    /* 0x0C2226 */
    wr32(m, a4 + 0x00AAu, rd32(m, a4 + 0x009Cu));    /* 0x0C222C */
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C2232 */
    wr16(m, a4 + 0x0080u, 0xFFFFu);                  /* 0x0C2236 */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 8u));         /* 0x0C223C */
    a0 = rd32(m, rd32(m, a4 + 0x0072u));             /* 0x0C2242 movea.l ([$72,a4]),a0:
                                                      * memory indirect, double load */
    r->a[0] = a0;
    wr16(m, a4 + 0x007Eu, 0xFFFFu);                  /* 0x0C2248 */
    wr16(m, a4 + 0x0834u, 0u);                       /* 0x0C224E */
    wr16(m, a4 + 0x007Au, 0u);                       /* 0x0C2252 */
    d4 = 0u;                                         /* 0x0C2256 moveq #$0,d4 */
    d3 = (uint16_t)r->d[3];
    if ((int16_t)rd16(m, a3 + 2u) < 0) {             /* 0x0C2258 bpl 0x0C227E */
        /* 0x0C225E move.l $42(a4),d0 ; 0x0C2262 cmp.l $42(a4),d0 always equal */
        d0 = rd32(m, a3 + 0x00AEu);
        d0 = rd32(m, d0 + 0x000Cu);                  /* 0x0C2268 ([$ae,a3],$c) */
        if ((d0 & 0x4000u) != 0u) {                  /* 0x0C2276 beq */
            d4 = 0x00FFu;                            /* 0x0C2278 moveq #$ff,d4 */
            d3 = rd16(m, a3 + 0x0082u);              /* 0x0C227A */
        }
    }
    wr16(m, a4 + 0x0082u, (uint16_t)d3);             /* 0x0C227E */
    d3 = (uint16_t)((int32_t)(int16_t)d3 * 0x10);    /* 0x0C2282 muls.w #$10,d3 */
    a0 += (uint32_t)(int32_t)(int16_t)d3;            /* 0x0C2286 adda.w d3,a0 */
    wr32(m, a4 + 0x00AEu, a0);                       /* 0x0C2288 */
    a0 = rd32(m, a0);                                /* 0x0C228C movea.l (a0),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x009Cu, a0);                       /* 0x0C228E */
    wr16(m, a4 + 0x0084u, rd16(m, a0 + 4u));         /* 0x0C2292 */
    if ((uint16_t)d4 != 0u) {                        /* 0x0C2298 beq 0x0C22B0 */
        wr16(m, a4 + 0x0084u, rd16(m, a3 + 0x0084u));   /* 0x0C229C */
        if (rd16(m, a4 + 4u) != rd16(m, r->a[5] + 0x097Eu))  /* 0x0C22A6 beq */
            wr16(m, a4 + 0x0084u,
                 (uint16_t)(rd16(m, a4 + 0x0084u) + 1u));   /* 0x0C22AC */
    }
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C22B0 */
    d4 = 4u;                                         /* 0x0C22B4 moveq #$4,d4 */
    call_BFA46(m, r, rd32(m, a4 + 0x00AAu), 4u, rd16(m, a4 + 0x00A8u),
               0x0C22C6u, &x, &y);                   /* 0x0C22B6..0x0C22C0 */
    d0 = x;                                          /* 0x0C22C6 move.w (a7)+,d0 */
    d1 = y;                                          /* 0x0C22C8 move.w (a7)+,d1 */
    call_BFA46(m, r, rd32(m, a4 + 0x009Cu), 4u, rd16(m, a4 + 0x006Au),
               0x0C22DCu, &x, &y);                   /* 0x0C22CC..0x0C22D6 */
    d0 = (uint16_t)((uint16_t)d0 - x);               /* 0x0C22E2 sub.w d2,d0 */
    wr16(m, a4 + 0x00A0u,
         (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0));   /* 0x0C22E4 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    d1 = rd16(m, a4 + 0x00F4u);                      /* 0x0C22EA move.w $f4(a4),d1 */
    call_BFA46(m, r, rd32(m, a4 + 0x009Cu), 2u, rd16(m, a4 + 0x006Au),
               0x0C22FEu, &x, &y);                   /* 0x0C22EE..0x0C22F8 */
    d1 = (uint16_t)((uint16_t)d1 - y);               /* 0x0C2304 sub.w d3,d1 */
    wr16(m, a4 + 0x00A4u,
         (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d1));   /* 0x0C2306 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    push_long(m, r, 0x0C230Eu);                      /* 0x0C230A bsr.w $bfa96 */
    (void)Ea_0BFA96(m, r);
    push_long(m, r, 0x0C2312u);                      /* 0x0C230E bsr.w $c019e */
    (void)Ea_0C019E(m, r);
    push_long(m, r, 0x0C2316u);                      /* 0x0C2312 bsr.w $c04a2 */
    h_0C04A2(m, r);
    r->d[0] = 0xFFFFFFFFu;                           /* 0x0C2316 moveq #$ff,d0 */
}

/* 0x0C2204: enter the state whose descriptor table entry A4+0x4E selects
 * (table 0x0C21F8), then run the shared 0x0C2226 body. */
static int h_0C2204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, d0;

    /* 0x0C2204 movem.l d0-d5/a0/a3,-(a7) */
    r->a[7] -= 32u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[3]);

    d0 = set_word(r->d[0], rd16(m, r->a[4] + 0x004Eu));        /* 0x0C2208 */
    r->d[0] = d0;
    /* 0x0C220C movea.l $c21f8(pc, d0.w),a0 : word index scaled by 4 */
    a0 = rd32(m, 0x0C21F8u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    wr32(m, r->a[4] + 0x0072u, a0);                            /* 0x0C2210 */
    r->a[0] = a0;
    h_0C2226(m, r, a0);                                        /* 0x0C2214 bra 0x0C2226 */

    /* 0x0C2316 moveq #$ff,d0 is discarded by the movem restore below. */
    r->d[0] = rd32(m, r->a[7] + 0u);                           /* 0x0C2318 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                             /* 0x0C231C rts */
    return 0;
}

/* ---- entry point ------------------------------------------------------ */

int Ea_0C34BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    /* 0x0C34BC tst.w $1bee(a5) ; bne.b 0x0C34EA */
    if (rd16(m, a5 + 0x1BEEu) != 0u) {
        wr16(m, a4 + 0x082Au, 0x00B4u);              /* 0x0C34EA move.w #$b4 */
    } else {
        if ((int32_t)rd32(m, a4 + 0x009Cu) <= 0)     /* 0x0C34C6 ble.b */
            goto update;
        if (rd16(m, a4 + 0x0828u) != 0u)             /* 0x0C34CC bne.w 0x0C2AD8 */
            return Ea_0C2AD8(m, r);
        if ((int16_t)rd16(m, a4 + 0x082Au) >= 0)     /* 0x0C34D4 bpl.b */
            goto update;
        if (rd16(m, a4 + 0x0826u) == 0u)             /* 0x0C34DA beq.w */
            goto update;
        r->d[0] = rd32(m, a4 + 0x005Au);             /* 0x0C34DE move.l $5a(a4),d0 */
        wr32(m, a4 + 0x0052u,
             rd32(m, a4 + 0x0052u) - r->d[0]);       /* 0x0C34E2 sub.l d0,$52(a4) */
        return Ea_0C2AD8(m, r);                      /* 0x0C34E6 bra.w 0x0C2AD8 */
    }

update:
    push_long(m, r, 0x0C34F6u); (void)Ea_0BFA38(m, r);   /* 0x0C34F0 */
    push_long(m, r, 0x0C34FCu); (void)Ea_0C1A56(m, r);   /* 0x0C34F6 */
    push_long(m, r, 0x0C3502u); (void)Ea_0C18F2(m, r);   /* 0x0C34FC */
    push_long(m, r, 0x0C3508u); (void)Ea_0C00A2(m, r);   /* 0x0C3502 */
    push_long(m, r, 0x0C350Eu); (void)Ea_0C1A8C(m, r);   /* 0x0C3508 */
    push_long(m, r, 0x0C3514u); (void)Ea_0C05A2(m, r);   /* 0x0C350E */
    push_long(m, r, 0x0C351Au); (void)Ea_0C03CC(m, r);   /* 0x0C3514 */
    push_long(m, r, 0x0C3520u); (void)Ea_0BFB20(m, r);   /* 0x0C351A */
    push_long(m, r, 0x0C3526u); (void)Ea_0BFA96(m, r);   /* 0x0C3520 */
    push_long(m, r, 0x0C352Cu); h_0C0196(m, r);          /* 0x0C3526 */

    if (rd16(m, a4 + 0x0848u) == 0u) {                   /* 0x0C3530 bne.b 0x0C3544 */
        push_long(m, r, 0x0C3538u); (void)Ea_0C07D6(m, r);   /* 0x0C3532 */
        push_long(m, r, 0x0C353Eu); (void)Ea_0C177A(m, r);   /* 0x0C3538 */
        push_long(m, r, 0x0C3544u); (void)Ea_0C0E92(m, r);   /* 0x0C353E */
    }
    push_long(m, r, 0x0C354Au); (void)Ea_0C1B68(m, r);   /* 0x0C3544 */
    push_long(m, r, 0x0C3550u); (void)Ea_0C2062(m, r);   /* 0x0C354A */

    wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));        /* 0x0C3550 */
    wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));        /* 0x0C3556 */

    if (rd16(m, a5 + 0x1BEEu) != 0u)                     /* 0x0C3560 bne.b 0x0C35A4 */
        goto common;

    push_long(m, r, 0x0C3568u); (void)Ea_0C216E(m, r);   /* 0x0C3562 jsr $c216e */
    if ((uint16_t)r->d[2] != 0u) {                       /* 0x0C3568 beq.b 0x0C3584 */
        push_long(m, r, 0x0C3570u); (void)Ea_0C2216(m, r);   /* 0x0C356A */
        wr32(m, a4 + 0x0052u, 0u);                       /* 0x0C3570 clr.l $52(a4) */
        push_long(m, r, 0x0C3578u); (void)Ea_0C38F0(m, r);   /* 0x0C3574 bsr.w $c38f0 */
        a0 = rd32(m, rd32(m, a4 + 0x0072u) + 4u);        /* 0x0C3578 */
        r->a[0] = a0;
        if (a0 == 0x0C3880u)                             /* 0x0C3580 jmp (a0) */
            return Ea_0C3880(m, r);
        if (a0 == 0x0C382Au)
            return Ea_0C382A(m, r);
        r->a[7] += 4u;
        return -1;
    }

    push_long(m, r, 0x0C358Au); h_0C20D6(m, r);          /* 0x0C3584 jsr $c20d6 */
    if ((uint16_t)r->d[2] == 0u)                         /* 0x0C358A beq.b 0x0C35A4 */
        goto common;

    push_long(m, r, 0x0C3592u); (void)h_0C2204(m, r);    /* 0x0C358C jsr $c2204 */
    wr32(m, a4 + 0x0052u, 0u);                           /* 0x0C3592 clr.l $52(a4) */
    push_long(m, r, 0x0C359Au); (void)Ea_0C38F0(m, r);   /* 0x0C3596 bsr.w $c38f0 */
    a0 = rd32(m, rd32(m, a4 + 0x0072u) + 4u);            /* 0x0C359A */
    r->a[0] = a0;
    if (a0 == 0x0C3880u)                                 /* 0x0C35A2 jmp (a0) */
        return Ea_0C3880(m, r);
    if (a0 == 0x0C382Au)
        return Ea_0C382A(m, r);
    r->a[7] += 4u;
    return -1;

common:
    push_long(m, r, 0x0C35AAu); h_0C2416(m, r);          /* 0x0C35A4 jsr $c2416 */
    push_long(m, r, 0x0C35B0u); (void)Ea_0C2706(m, r);   /* 0x0C35AA jsr $c2706 */
    return Ea_0C24D4(m, r);                              /* 0x0C35B0 jmp $c24d4 */
}
