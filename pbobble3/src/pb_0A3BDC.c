/* ROM 0x0A3BDC: interpolate ending portrait position and attribute into 0x41CE00..0x41CE0E, advancing on byte wrap, then draw sprites. */
#include "pb_auto.h"

/* ROM 0x0A4554: draw null-terminated string A1 at (D1.w, D2.w) using font style 4. */
static int sub_0A4554(const f3mem_t *m, f3regs_t *r)
{
    uint8_t ch;

    r->d[0] = set_word(r->d[0], 0u);                    /* 0x0A4554 clr.w d0 */

    for (;;) {
        push_long(m, r, r->a[1]);                       /* 0x0A4556 movem.l a1,-(a7) */
        r->a[7] -= 12u;                                 /* 0x0A455A movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A455E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                 /* 0x0A4562 beq.b $a45c2 */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A45C2 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);                 /* 0x0A45C6 movem.l (a7)+,a1 */
            r->a[7] += 4u;
            r->a[7] += 4u;                              /* 0x0A45CA rts */
            return 0;
        }

        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;         /* 0x0A4564 move.b d0,d3 */
        if (ch == 0x20u) {                              /* 0x0A4566..0x0A456A */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A456C movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            push_long(m, r, r->d[3]);                   /* 0x0A4572 movem.l d3,-(a7) */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x04u;  /* 0x0A4576 move.b #$4,d1 */
            push_long(m, r, 0x000A457Eu);               /* 0x0A457A bsr.w $a9326 */
            if (Pb_0A9326(m, r) < 0)
                return -1;

            r->d[3] = rd32(m, r->a[7]);                 /* 0x0A457E movem.l (a7)+,d3 */
            r->a[7] += 4u;
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A4582 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            push_long(m, r, r->d[2]);                   /* 0x0A4586 movem.l d2,-(a7) */
            if ((uint8_t)r->d[3] == 0x22u) {            /* 0x0A458A..0x0A458E */
                r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x000Au)); /* 0x0A4590 */
            }
            push_word(m, r, 0x0000u);                   /* 0x0A4594 */
            push_word(m, r, 0x01A2u);                   /* 0x0A4598 */
            push_word(m, r, (uint16_t)r->d[2]);         /* 0x0A459C */
            push_word(m, r, (uint16_t)r->d[1]);         /* 0x0A459E */
            push_word(m, r, 0x0000u);                   /* 0x0A45A0 */
            push_long(m, r, r->a[1]);                   /* 0x0A45A4 */
            push_long(m, r, 0x000A45ACu);               /* 0x0A45A6 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0)
                return -1;
            r->a[7] += 0x0Eu;                           /* 0x0A45AC lea $e(a7),a7 */
            r->d[2] = rd32(m, r->a[7]);                 /* 0x0A45B0 movem.l (a7)+,d2 */
            r->a[7] += 4u;
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A45B4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A45B8 */
        r->a[1] = rd32(m, r->a[7]);                     /* 0x0A45BC movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0A4396: draw ending text lines for character index 0x41F80C (1..7). */
static int sub_0A4396(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1;
    uint32_t a1, a2;

    r->a[7] -= 12u;                                     /* 0x0A4396 movem.l d1/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    d1 = rd16(m, 0x0041F80Cu);                          /* 0x0A439A move.w $41f80c.l,d1 */
    r->d[1] = set_word(r->d[1], d1);
    if (d1 != 0u && d1 < 8u) {                          /* 0x0A43A0..0x0A43A6 */
        d1 = (uint16_t)(d1 - 1u);                       /* 0x0A43AE subi.w #$1,d1 */
        a2 = rd32(m, 0x000A43D8u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0A43B2..0x0A43B8 */
        d1 = rd16(m, a2);                               /* 0x0A43BC move.w (a2)+,d1 */
        a2 += 2u;
        do {
            a1 = rd32(m, a2);                           /* 0x0A43BE movea.l (a2)+,a1 */
            a2 += 4u;
            r->a[7] -= 8u;                              /* 0x0A43C0 movem.l d1/a2,-(a7) */
            wr32(m, r->a[7] + 0u, set_word(r->d[1], d1));
            wr32(m, r->a[7] + 4u, a2);

            r->d[1] = set_word(r->d[1], rd16(m, a1));   /* 0x0A43C4 move.w (a1)+,d1 */
            a1 += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, a1));   /* 0x0A43C6 move.w (a1)+,d2 */
            a1 += 2u;
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x000A43CEu);               /* 0x0A43C8 jsr $a4554.l */
            if (sub_0A4554(m, r) < 0)
                return -1;

            r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x0A43CE movem.l (a7)+,d1/a2 */
            a2 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d1 = (uint16_t)((uint16_t)r->d[1] - 1u);    /* 0x0A43D2 dbra d1,$a43be */
            r->d[1] = set_word(r->d[1], d1);
        } while (d1 != 0xFFFFu);
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0A43A8 movem.l (a7)+,d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0A43AC rts */
    return 0;
}

/* partial 0x0A37F4: shared tail 0x0A37FC..0x0A3856 drawing two ending sprites and text */
static int sub_0A37FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041CDF0u;                          /* 0x0A37FC lea $41cdf0.l,a2 */

    push_word(m, r, 0x0000u);                           /* 0x0A3802 */
    push_word(m, r, 0x01A0u);                           /* 0x0A3806 */
    push_word(m, r, rd16(m, a2 + 0x0Eu));               /* 0x0A380A */
    push_word(m, r, rd16(m, a2 + 0x0Cu));               /* 0x0A380E */
    push_word(m, r, 0x0000u);                           /* 0x0A3812 */
    push_long(m, r, rd32(m, a2));                       /* 0x0A3816 */
    r->a[2] = a2;
    push_long(m, r, 0x000A381Eu);                       /* 0x0A3818 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 0x0Eu;                                   /* 0x0A381E lea $e(a7),a7 */

    a2 += 0x10u;                                        /* 0x0A3822 adda.l #$10,a2 */
    r->a[2] = a2;
    push_word(m, r, 0x0000u);                           /* 0x0A3828 */
    push_word(m, r, 0x01A1u);                           /* 0x0A382C */
    push_word(m, r, rd16(m, a2 + 0x0Eu));               /* 0x0A3830 */
    push_word(m, r, rd16(m, a2 + 0x0Cu));               /* 0x0A3834 */
    push_word(m, r, rd16(m, a2 + 0x0Au));               /* 0x0A3838 */
    push_long(m, r, rd32(m, a2));                       /* 0x0A383C */
    push_long(m, r, 0x000A3844u);                       /* 0x0A383E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 0x0Eu;                                   /* 0x0A3844 lea $e(a7),a7 */

    if (rd16(m, 0x0041F774u) >= 5u) {                   /* 0x0A3848..0x0A3850 */
        push_long(m, r, 0x000A3856u);                   /* 0x0A3852 bsr.w $a4396 */
        if (sub_0A4396(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                      /* 0x0A3856 rts */
    return 0;
}

int Pb_0A3BDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041CE00u;                          /* 0x0A3BDC lea.l $41ce00.l, a2 */
    uint16_t ch = rd16(m, 0x0041F80Eu);                 /* 0x0A3BE2 move.w $41f80e.l, d0 */
    uint32_t a1 = rd32(m, 0x000A3968u + (uint32_t)(int32_t)(int16_t)ch * 4u); /* 0x0A3BE8..0x0A3BEE */
    uint32_t d0 = set_word(r->d[0], ch);
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = set_word(r->d[4], 0u);                /* 0x0A3BF2 clr.w d4 */
    uint16_t diff, prod;
    uint8_t t8, next8;

    diff = (uint16_t)(rd16(m, a2 + 4u) + rd16(m, a1 + 0x1Cu) - rd16(m, a1 + 0x18u)); /* 0x0A3BF4..0x0A3BFC */
    if ((int16_t)diff < 0) {                            /* 0x0A3C00 bpl.b $a3c08 */
        d4 = set_word(d4, 1u);                          /* 0x0A3C02 move.w #$1, d4 */
        diff = (uint16_t)(-(int16_t)diff);              /* 0x0A3C06 neg.w d0 */
    }
    d1 = (d1 & 0xFFFF0000u) | (uint8_t)(-(int8_t)rd8(m, a2 + 8u)); /* 0x0A3C08..0x0A3C10 */
    d0 = (uint32_t)(uint16_t)d1 * (uint32_t)diff;       /* 0x0A3C12 mulu.w d1, d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));   /* 0x0A3C14 lsr.w #$8, d0 */
    d2 = set_word(d2, rd16(m, a1 + 0x18u));             /* 0x0A3C16 move.w $18(a1), d2 */
    if ((uint16_t)d4 != 0u) {                           /* 0x0A3C1A..0x0A3C1C */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x0A3C22 sub.w d0, d2 */
    } else {
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0)); /* 0x0A3C1E add.w d0, d2 */
    }
    d0 = (uint32_t)(uint16_t)d1 * (uint32_t)rd16(m, a1 + 0x1Cu); /* 0x0A3C24..0x0A3C28 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));   /* 0x0A3C2A lsr.w #$8, d0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x0A3C2C sub.w d0, d2 */
    wr16(m, a2 + 0x0Cu, (uint16_t)d2);                  /* 0x0A3C2E move.w d2, $c(a2) */

    d4 = set_word(d4, 0u);                              /* 0x0A3C32 clr.w d4 */
    diff = (uint16_t)(rd16(m, a2 + 6u) + rd16(m, a1 + 0x1Eu) - rd16(m, a1 + 0x1Au)); /* 0x0A3C34..0x0A3C3C */
    if ((int16_t)diff < 0) {                            /* 0x0A3C40 bpl.b $a3c48 */
        d4 = set_word(d4, 1u);                          /* 0x0A3C42 move.w #$1, d4 */
        diff = (uint16_t)(-(int16_t)diff);              /* 0x0A3C46 neg.w d0 */
    }
    d3 = (d3 & 0xFFFF0000u) | (uint8_t)(-(int8_t)rd8(m, a2 + 8u)); /* 0x0A3C48..0x0A3C50 */
    d0 = (uint32_t)(uint16_t)d3 * (uint32_t)diff;       /* 0x0A3C52 mulu.w d3, d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));   /* 0x0A3C54 lsr.w #$8, d0 */
    d2 = set_word(d2, rd16(m, a1 + 0x1Au));             /* 0x0A3C56 move.w $1a(a1), d2 */
    if ((uint16_t)d4 != 0u) {                           /* 0x0A3C5A..0x0A3C5C */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x0A3C62 sub.w d0, d2 */
    } else {
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0)); /* 0x0A3C5E add.w d0, d2 */
    }
    prod = (uint16_t)((uint32_t)(uint16_t)d3 * (uint32_t)rd16(m, a1 + 0x1Eu)); /* 0x0A3C64..0x0A3C68 */
    d0 = (uint32_t)(uint16_t)d3 * (uint32_t)rd16(m, a1 + 0x1Eu);
    d0 = set_word(d0, (uint16_t)(prod >> 8));           /* 0x0A3C6A lsr.w #$8, d0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x0A3C6C sub.w d0, d2 */
    wr16(m, a2 + 0x0Eu, (uint16_t)d2);                  /* 0x0A3C6E move.w d2, $e(a2) */

    t8 = rd8(m, a2 + 8u);                               /* 0x0A3C72 move.b $8(a2), d1 */
    d1 = (d1 & 0xFFFFFF00u) | t8;
    d0 = set_word(d0, (uint16_t)t8);                    /* 0x0A3C76..0x0A3C78 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 8));   /* 0x0A3C7C lsl.w #$8, d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | (uint16_t)d1)); /* 0x0A3C7E or.w d1, d0 */
    wr16(m, a2 + 0x0Au, (uint16_t)d0);                  /* 0x0A3C80 move.w d0, $a(a2) */

    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    next8 = (uint8_t)(t8 + 1u);                         /* 0x0A3C84 addi.b #$1, $8(a2) */
    wr8(m, a2 + 8u, next8);
    if (next8 == 0u) {                                  /* 0x0A3C8A bcs.w $a3858 */
        wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A3858 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A385E */
    }
    return sub_0A37FC(m, r);                            /* 0x0A3C8E / 0x0A3866 bra.b $a37fc */
}
