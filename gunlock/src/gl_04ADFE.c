/* ROM 0x04ADFE: per-frame body of the "chasing enemy" state.  Steers toward
 * the aim point (0x4B4F6) while the re-aim timers run, fires the spark object
 * (0x48B8A) once aligned and inside the screen box, then converts the position
 * for the shadow (0x2A0D4), applies the hit count from the two collision-flag
 * bytes (0x30798) to the HP word, queues both sprite parts (0x2A4D4/0x2A514)
 * and either dies (0x308B8 + explosion objects) or re-arms (0x3058A). */
#include "gl_auto.h"

/* ROM 0x04B69A: blend the wanted angle D0.b towards D1.b; returns the new
 * angle in D0.b and the new "current" angle in D1.b. */
static void rom_4b69a(f3regs_t *r)
{
    uint8_t d0b = (uint8_t)((uint8_t)(r->d[0] + 4u) & 0xF8u);
    uint8_t was = (uint8_t)(d0b & 0x08u);
    uint8_t d2b;
    uint8_t d1b = (uint8_t)r->d[1];

    d0b = (uint8_t)(d0b & 0xF7u);                   /* bclr.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (was != 0u) {                                /* 0x04B6A4 beq.b $4b6b8 */
        d2b = (uint8_t)(d0b - d1b);                 /* 0x04B6A6 move.b d0, d2 ; sub.b d1, d2 */
        if ((int8_t)d2b < 0) {
            d2b = (uint8_t)(-d2b);                  /* 0x04B6AC neg.b d2 */
        }
        if (d2b <= 0x10u) {                         /* 0x04B6AE cmpi.b #$10 ; bhi */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b; /* 0x04B6B4 move.b d1, d0 */
            return;
        }
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d0b;        /* 0x04B6B8 move.b d0, d1 */
}

/* ROM 0x02A0D4: screen-project D0 (x) and D1 (y) with the scroll word A5-0x40FC */
static void rom_2a0d4(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    int16_t d2;

    push_long(m, r, rts_addr);                      /* jsr $2a0d4 */
    d2 = (int16_t)rd16(m, r->a[5] - 0x40FCu);       /* 0x02A0D4 move.w -$40fc(a5), d2 */
    if (d2 != 0) {                                  /* 0x02A0D8 divs.w d2, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int32_t)r->d[0] / (int32_t)d2);
    }
    r->d[1] -= rd32(m, r->a[5] - 0x4100u);          /* 0x02A0DA sub.l -$4100(a5), d1 */
    if (d2 != 0) {                                  /* 0x02A0DE divs.w d2, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((int32_t)r->d[1] / (int32_t)d2);
    }
    r->a[7] += 4u;                                  /* 0x02A0E0 rts */
}

/* ROM 0x030798 (+0x03079C body): count the active collision slots flagged by
 * the two bytes at A4+$3C; D1 = 0x10 per active slot, A0 = A4+$3C. */
static void rom_30798(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint32_t a1 = a5 + 0x4648u;
    uint16_t d1 = 0u;
    uint8_t d3;
    uint16_t i = 0u;

    push_long(m, r, rts_addr);                      /* jsr $30798 */
    r->a[0] = a0;                                   /* 0x030798 lea.l $3c(a4), a0 */
    d3 = rd8(m, a0);

    if (d3 != 0u) {                                 /* 0x03079E move.b (a0), d3 ; beq */
        a1 = a5 + 0x4648u;                          /* 0x0307A2 lea.l $4648(a5), a1 */
        for (i = 0u; i < 8u; i++) {                 /* 0x0307A8 moveq #$8, d2 */
            if ((d3 >> (i & 0x1Fu)) & 1u) {         /* 0x0307AA btst.l d0, d3 */
                if (rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                    d1 = (uint16_t)(d1 + 0x10u);    /* 0x0307B8 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                           /* 0x0307BC lea.l $1c0(a1), a1 */
        }
    }
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], i);

    d3 = rd8(m, a0 + 2u);
    if (d3 != 0u) {                                 /* 0x0307C6 move.b $2(a0), d3 ; beq */
        a1 = a5 + 0x5448u;                          /* 0x0307CC lea.l $5448(a5), a1 */
        for (i = 0u; i < 8u; i++) {
            if ((d3 >> (i & 0x1Fu)) & 1u) {
                if (rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                    d1 = (uint16_t)(d1 + 0x10u);
                }
            }
            a1 += 0x1C0u;
        }
    }
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], i);
    r->d[1] = set_word(r->d[1], d1);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    r->a[7] += 4u;                                  /* 0x0307F2 rts */
}

/* ROM 0x0308A4: set the collision flags A5+0x464A / A5+0x544A for the slots
 * selected by the byte D0. */
static void rom_308a4(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr, uint32_t a1, uint16_t d2)
{
    uint16_t d1;

    push_long(m, r, rts_addr);                      /* jsr $308a4 */
    for (d1 = 0u; d1 < d2; d1++) {
        r->d[1] = set_word(r->d[1], d1);
        if ((r->d[0] >> (d1 & 0x1Fu)) & 1u) {       /* 0x0308A6 btst.l d1, d0 */
            wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0308B6 rts */
}

/* ROM 0x030880 (+0x030884 body): release the collision flags at A4+$3C/$3E */
static void rom_30880(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t b;

    push_long(m, r, rts_addr);                      /* jsr $30880 */
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], 8u);                /* 0x030884 moveq #$8, d2 */
    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030888 beq.b $30892 */
        rom_308a4(m, r, 0x00030892u, a5 + 0x464Au, 8u);
    }
    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030896 beq.b $308a0 */
        rom_308a4(m, r, 0x000308A0u, a5 + 0x544Au, 8u);
    }
    wr32(m, a0, 0u);                                /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                  /* 0x0308A2 rts */
}

/* ROM 0x03A606: spawn into the second object pool (0x41C608 / 0x41DE08, 0x30
 * slots of 0x80 bytes), type D3, payload D0-D2, tag D4; slot returned in A1. */
static void rom_3a606(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t b;
    int found = 0;

    push_long(m, r, rts_addr);                      /* jsr $3a606 */
    push_long(m, r, r->d[7]);                       /* 0x03A606 move.l d7, -(a7) */
    b = (uint8_t)(~rd8(m, a5 + 0x620Du));           /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, b);
    if ((int8_t)b >= 0) {
        a1 = 0x0041C608u;                           /* 0x03A60E lea.l $41c608.l, a1 */
        d7 = 0x002Fu;
        for (;;) {
            if (rd16(m, a1) == 0u) {                /* 0x03A618 tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x80u;                            /* 0x03A61C lea.l $80(a1), a1 */
            d7--;
            if ((int16_t)d7 < 0) {
                break;
            }
        }
    } else {
        a1 = 0x0041DE08u;                           /* 0x03A62C lea.l $41de08.l, a1 */
        d7 = 0x002Fu;
        for (;;) {
            a1 -= 0x80u;                            /* 0x03A636 lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            d7--;
            if ((int16_t)d7 < 0) {
                break;
            }
        }
    }
    r->d[7] = set_word(r->d[7], d7);

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                 /* 0x03A624 move.l (a7)+, d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                               /* suba.l a1, a1 */
        r->a[7] += 4u;                              /* 0x03A62A rts */
        return;
    }

    wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A64A move.w d3, (a1) */
    /* 0x03A64C move.l $ee66(a16,d3.w*4), $4(a1) (long table at 0x394B4) */
    wr32(m, a1 + 4u, rd32(m, 0x000394B4u
                             + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) ; 0x03A65A move.l d4, $40(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A65E clr.l $3c(a1) ; clr.w $34(a1) ; clr.w $3a(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff, $24(a1) ; 0x03A670 move.w #$7ff, $26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);                     /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x03A67A rts */
}

/* ROM 0x04B4F6: aim at the nearest of the two target slots; D0.b angle,
 * D1.w distance, A1 = slot. */
static void rom_4b4f6(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint8_t d2b;
    uint32_t a1;

    push_long(m, r, rts_addr);                      /* jsr $4b4f6 */
    d2b = rd8(m, a5 - 0x34EFu);                     /* 0x04B4F6 move.b -$34ef(a5), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if ((d2b & 0x02u) == 0u) {                      /* 0x04B4FA btst.b #$1 ; beq */
        a1 = a5 - 0x34ECu;
        r->d[2] = rd32(m, a1 + 0x18u);
        r->d[3] = rd32(m, a1 + 0x1Cu);
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
        r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a1 + 0x24u)));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a1 + 0x26u)));
        r->a[1] = a1;
        Gl_00A6EA(m, r);                            /* 0x04B568 jmp $a6ea.l */
        return;
    }
    if ((d2b & 0x01u) == 0u) {                      /* 0x04B500 btst.b #$0 ; beq */
        a1 = a5 - 0x33ECu;
        r->d[2] = rd32(m, a1 + 0x18u);
        r->d[3] = rd32(m, a1 + 0x1Cu);
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
        r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a1 + 0x24u)));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a1 + 0x26u)));
        r->a[1] = a1;
        Gl_00A6EA(m, r);                            /* 0x04B584 jmp $a6ea.l */
        return;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x04B506 move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[1]); /* 0x04B508 move.w d1, d5 */
    r->d[2] = rd32(m, a5 - 0x34D4u);                /* 0x04B50A movem.l -$34d4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34D0u);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 - 0x34C8u)));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 - 0x34C6u)));
    push_long(m, r, 0x0004B522u);                   /* 0x04B51C jsr $a6ea.l */
    Gl_00A6EA(m, r);
    {
        uint32_t t = r->d[0];                       /* 0x04B522 exg.l d0, d4 */
        r->d[0] = r->d[4];
        r->d[4] = t;
        t = r->d[1];                                /* 0x04B524 exg.l d1, d5 */
        r->d[1] = r->d[5];
        r->d[5] = t;
    }
    r->d[2] = rd32(m, a5 - 0x33D4u);                /* 0x04B526 movem.l -$33d4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33D0u);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 - 0x33C8u)));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 - 0x33C6u)));
    push_long(m, r, 0x0004B53Eu);                   /* 0x04B538 jsr $a6ea.l */
    Gl_00A6EA(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[5]) {   /* 0x04B53E cmp.w d5,d1 ; bls */
        r->a[1] = a5 - 0x33ECu;                     /* 0x04B54C lea.l -$33ec(a5), a1 */
        r->a[7] += 4u;                              /* 0x04B550 rts */
        return;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu); /* 0x04B542 move.b d4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);        /* 0x04B544 move.w d5, d1 */
    r->a[1] = a5 - 0x34ECu;                             /* 0x04B546 lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                      /* 0x04B54A rts */
}

int Gl_04ADFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    if (rd16(m, a4 + 0x70u) == 0u) {                /* 0x04ADFE tst.w $70(a4) ; beq.w */
        goto l_4af06;
    }
    if (rd8(m, a4 + 0x3Cu) != 0u) {                 /* 0x04AE06 tst.b $3c(a4) ; bne.w */
        goto l_4af06;
    }
    if (rd8(m, a4 + 0x3Eu) != 0u) {                 /* 0x04AE0E tst.b $3e(a4) ; bne.w */
        goto l_4af06;
    }
    /* 0x04AE16 tst.w $74(a4) ; bmi.b $4ae24 */
    w = rd16(m, a4 + 0x74u);
    if ((int16_t)w >= 0) {
        /* 0x04AE1C subq.w #$1, $74(a4) ; bpl.w $4af06 */
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x74u, w);
        if ((int16_t)w >= 0) {
            goto l_4af06;
        }
    }

    /* 0x04AE24 movem.w $24(a4), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    /* 0x04AE2A jsr $4b4f6.l */
    rom_4b4f6(m, r, 0x0004AE30u);
    /* 0x04AE30 move.b d0, $78(a4) ; 0x04AE34 move.w d1, $76(a4) */
    wr8(m, a4 + 0x78u, (uint8_t)(r->d[0] & 0xFFu));
    wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
    /* 0x04AE38 move.w $7a(a4), d0 ; 0x04AE3C move.w #$200, d1 ;
     * 0x04AE40 move.b $78(a4), d2 ; 0x04AE44 jsr $3a982.l */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x7Au));
    r->d[1] = set_word(r->d[1], 0x0200u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x78u);
    push_long(m, r, 0x0004AE4Au);
    Gl_03A982(m, r);
    /* 0x04AE4A move.w d0, $7a(a4) */
    wr16(m, a4 + 0x7Au, (uint16_t)r->d[0]);
    /* 0x04AE4E move.b $7a(a4), d0 ; 0x04AE52 move.b $7e(a4), d1 ;
     * 0x04AE56 jsr $4b69a.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Au);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    rom_4b69a(r);
    /* 0x04AE5C move.b d0, $7c(a4) ; 0x04AE60 move.b d1, $7e(a4) */
    wr8(m, a4 + 0x7Cu, (uint8_t)(r->d[0] & 0xFFu));
    wr8(m, a4 + 0x7Eu, (uint8_t)(r->d[1] & 0xFFu));
    /* 0x04AE64 cmpi.w #$1, $70(a4) ; beq.w $4af06 */
    if (rd16(m, a4 + 0x70u) == 0x0001u) {
        goto l_4af06;
    }
    /* 0x04AE6E tst.w $72(a4) ; bmi.b $4ae7c */
    w = rd16(m, a4 + 0x72u);
    if ((int16_t)w >= 0) {
        /* 0x04AE74 subq.w #$1, $72(a4) ; bpl.w $4af06 */
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x72u, w);
        if ((int16_t)w >= 0) {
            goto l_4af06;
        }
    }

    /* 0x04AE7C move.b $78(a4), d0 ; sub.b $7a(a4), d0 ; addi.b #$10, d0 ;
     * 0x04AE88 cmpi.b #$20, d0 ; bhi.w $4af06 */
    {
        uint8_t b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x78u) - rd8(m, a4 + 0x7Au)) + 0x10u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b > 0x20u) {
            goto l_4af06;
        }
    }
    /* 0x04AE90 cmpi.w #$70, $76(a4) ; bls.b $4aef8 */
    if (rd16(m, a4 + 0x76u) <= 0x0070u) {
        goto l_4aef8;
    }
    /* 0x04AE98 move.w $26(a4), d0 ; addi.w #$14, d0 ; cmpi.w #$8c, d0 ; bhi.b $4aef8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 0x14u));
    if ((uint16_t)r->d[0] > 0x008Cu) {
        goto l_4aef8;
    }
    /* 0x04AEA6 move.w $24(a4), d0 ; addi.w #$6e, d0 ; cmpi.w #$dc, d0 ; bhi.b $4aef8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) + 0x6Eu));
    if ((uint16_t)r->d[0] > 0x00DCu) {
        goto l_4aef8;
    }
    /* 0x04AEB4..0x04AED0: fire the spark object */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0x00010000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);
    r->d[6] = 0x00000008u;
    r->d[7] = 0x00000000u;
    r->a[0] = a4 + 0x24u;
    /* 0x04AED0 jsr $48b8a.l */
    return -1;                                      /* 0x048B8A not translated */

l_4aef8:
    /* 0x04AEF8 move.w -$5cf0(a5), d0 ; neg.w d0 ; addi.w #$1c, d0 ; move.w d0, $72(a4) */
    w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x5CF0u) + 0x1Cu);
    wr16(m, a4 + 0x72u, w);

l_4af06:
    /* 0x04AF06 move.l $8(a4), d0 ; 0x04AF0A move.l $14(a4), d1 ; 0x04AF0E jsr $2a0d4.l */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x14u);
    rom_2a0d4(m, r, 0x0004AF14u);
    /* 0x04AF14 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    /* 0x04AF1A jsr $30798.l ; 0x04AF20 beq.b $4af36 */
    rom_30798(m, r, 0x0004AF20u);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x04AF22 sub.w d1, $36(a4) ; 0x04AF26 bmi.w $4afac */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            goto l_4afac;
        }
        /* 0x04AF2A tst.w $3a(a4) ; bpl.b $4af36 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            /* 0x04AF30 move.w #$1, $3a(a4) */
            wr16(m, a4 + 0x3Au, 0x0001u);
        }
    }

    /* 0x04AF36 */
    /* 0x04AF36 move.l $14(a4), d0 ; 0x04AF3A sub.l -$2964(a5), d0 ; 0x04AF3E move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0xCu, r->d[0]);
    /* 0x04AF42 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    /* 0x04AF46 tst.w $3a(a4) ; bmi.b $4af54 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        /* 0x04AF4C subq.w #$1, $3a(a4) ; 0x04AF50 bmi.b $4af54 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0) {
            /* 0x04AF52 moveq #$2, d3 */
            r->d[3] = 0x00000002u;
        }
    }
    /* 0x04AF54 movem.w $48(a4), d0-d1 ; 0x04AF5A moveq #$0, d5 ;
     * 0x04AF5C move.b $7c(a4), d5 ; 0x04AF60 lsr.w #$4, d5 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[5] = (uint32_t)((uint16_t)rd8(m, a4 + 0x7Cu) >> 4);
    /* 0x04AF62 lea.l $c1036.l, a0 ; 0x04AF68 jsr $2a4d4.l */
    r->a[0] = 0x000C1036u;
    push_long(m, r, 0x0004AF6Eu);
    Gl_02A4D4(m, r);
    /* 0x04AF6E movem.w $48(a4), d0-d1 ; 0x04AF74 moveq #$0, d5 ;
     * 0x04AF76 move.b $64(a4), d5 ; 0x04AF7A lsr.w #$4, d5 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[5] = (uint32_t)((uint16_t)rd8(m, a4 + 0x64u) >> 4);
    /* 0x04AF7C lea.l $c0fd6.l, a0 ; 0x04AF82 jsr $2a514.l */
    r->a[0] = 0x000C0FD6u;
    push_long(m, r, 0x0004AF88u);
    Gl_02A514(m, r);
    /* 0x04AF88 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    /* 0x04AF8E cmpi.w #$ff48, $26(a4) ; bge.b $4afa0 */
    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF48u) {
        /* 0x04AF96 jsr $30880.l ; 0x04AF9C clr.w (a4) ; 0x04AF9E rts */
        rom_30880(m, r, 0x0004AF9Cu);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x04AFA0 move.w #$3, d2 ; 0x04AFA4 moveq #$0, d4 ; 0x04AFA6 jmp $3058a.l */
    r->d[2] = set_word(r->d[2], 0x0003u);
    r->d[4] = 0x00000000u;
    return Gl_03058A(m, r);

l_4afac:
    /* 0x04AFAC move.l #$200, d0 ; 0x04AFB2 jsr $308b8.l */
    r->d[0] = 0x00000200u;
    return -1;                                      /* 0x0308B8 not translated */
}
