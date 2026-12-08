/* ROM 0x04AC66: initialise an object that starts its life in the aiming state:
 * size/HP/position from A4+$C, angle words from A4+$42, script pointer from the
 * kind table at 0x4AD0E, then jump into the per-kind entry block selected by
 * (A4+$41)&0xF from the table at 0x4ACFE. */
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

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended word of the table TBL via D0.b */
static void tbl_9e4e(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);
    r->a[0] = tbl;                                  /* lea.l $9ef6(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + (r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638: D1 = sin[D0.b]*D1.w, D0 = sin[D0.b+0x40]*D3.w (fixed point) */
static void rom_4b638(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4b638 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);        /* 0x04B63A move.w d1, d3 */
    tbl_9e4e(m, r, 0x00009EF6u, 0x0004B642u);              /* 0x04B63C jsr $9e4e.l */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B64A move.b d2, d0 */
    tbl_9e4e(m, r, 0x00009F76u, 0x0004B652u);              /* 0x04B64C jsr $9e5e.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[3] & 0xFFFFu)); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
}

/* ROM 0x04B6EA: step the angle D0.w towards D2.b (scaled by D1.w) */
static void rom_4b6ea(f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] << 8);   /* 0x04B6EA lsl.w #$8, d2 */
    uint16_t d3;
    uint16_t d0;
    uint16_t d1;

    r->d[2] = set_word(r->d[2], d2);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    d3 = (uint16_t)(d2 - d0);                            /* 0x04B6EC move.w d2,d3 ; sub.w d0,d3 */
    r->d[3] = set_word(r->d[3], d3);
    if ((int16_t)d1 >= 0) {                              /* 0x04B6F0 tst.w d1 ; bmi */
        if (d3 > d1) {                                   /* 0x04B6F4 cmp.w d1,d3 ; bls $4b708 */
            d0 = (uint16_t)(d0 + d1);                    /* 0x04B6F8 add.w d1,d0 */
        } else {
            d0 = d2;                                     /* 0x04B708 move.w d2,d0 */
        }
    } else {
        d1 = (uint16_t)(-(int16_t)d1);                   /* 0x04B6FC neg.w d1 */
        d3 = (uint16_t)(-(int16_t)d3);                   /* 0x04B6FE neg.w d3 */
        r->d[3] = set_word(r->d[3], d3);
        if (d3 > d1) {                                   /* 0x04B700 cmp.w d1,d3 ; bls $4b708 */
            d0 = (uint16_t)(d0 - d1);                    /* 0x04B704 sub.w d1,d0 */
        } else {
            d0 = d2;
        }
    }
    r->d[0] = set_word(r->d[0], d0);
}

/* ROM 0x04B8B2: run the movement class of the current script record */
static void rom_4b8b2(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a4 = r->a[4];
    uint16_t cls;
    uint16_t w;

    push_long(m, r, rts_addr);                      /* jsr $4b8b2 */
    cls = (uint16_t)(rd16(m, a4 + 0x144u) & 0x000Fu);
    r->d[0] = set_word(r->d[0], cls);               /* 0x04B8B2 move.w $144(a4),d0 ; andi #$f */

    if (cls == 0u) {
        /* 0x04B8D8 move.w $146(a4), d0 ; ext.l d0 ; add.l d0, $160(a4) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
        wr32(m, a4 + 0x160u, rd32(m, a4 + 0x160u) + r->d[0]);
        r->d[0] = rd32(m, a4 + 0x160u);             /* 0x04B8E2 */
        if (r->d[0] >= rd32(m, a4 + 0x15Cu)) {      /* 0x04B8E6 cmp.l $15c ; bcc $4b968 */
            goto l_4b968;
        }
        /* 0x04B8EE movem.l $18(a4), d0-d1 ; add.l d0,$8 ; add.l d1,$14 ; rts */
        r->d[0] = rd32(m, a4 + 0x18u);
        r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);
        r->a[7] += 4u;
        return;
    }

    if (cls == 1u || cls == 2u) {
        /* 0x04B8FE move.l $164(a4), d0 ; beq.b $4b916 */
        r->d[0] = rd32(m, a4 + 0x164u);
        if (r->d[0] != 0u) {
            /* 0x04B904 move.l $15c(a4),d1 ; sub.l $160(a4),d1 ; cmp.l $164 ; bhi $4b938 */
            r->d[1] = rd32(m, a4 + 0x15Cu) - rd32(m, a4 + 0x160u);
            if (r->d[1] > rd32(m, a4 + 0x164u)) {
                goto l_4b938;
            }
            wr32(m, a4 + 0x164u, 0u);               /* 0x04B912 clr.l $164(a4) */
        }
        /* 0x04B916 move.w $14a(a4),d0 ; sub.w $146(a4),d0 ; asr.w #$3,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x14Au) - rd16(m, a4 + 0x146u));
        r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w >> 3));
        if ((int16_t)(r->d[0] & 0xFFFFu) <= 1 && (int16_t)(r->d[0] & 0xFFFFu) >= -1) {
            /* 0x04B92C move.w $14a(a4), $146(a4) */
            wr16(m, a4 + 0x146u, rd16(m, a4 + 0x14Au));
        } else {
            /* 0x04B934 add.w d0, $146(a4) */
            wr16(m, a4 + 0x146u, (uint16_t)(rd16(m, a4 + 0x146u) + (uint16_t)r->d[0]));
        }
    l_4b938:
        /* 0x04B938 move.w $146(a4),d0 ; ext.l d0 ; add.l d0,$160(a4) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
        wr32(m, a4 + 0x160u, rd32(m, a4 + 0x160u) + r->d[0]);
        r->d[0] = rd32(m, a4 + 0x160u);
        if (r->d[0] >= rd32(m, a4 + 0x15Cu)) {      /* 0x04B942 cmp.l $15c ; bcc $4b968 */
            goto l_4b968;
        }
        /* 0x04B94C move.b $158(a4),d0 ; move.w $146(a4),d1 ; jsr $4b638 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x146u));
        rom_4b638(m, r, 0x0004B958u);
        wr32(m, a4 + 0x18u, r->d[0]);               /* 0x04B958 movem.l d0-d1,$18(a4) */
        wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);
        r->a[7] += 4u;                              /* 0x04B966 rts */
        return;
    }

    if (cls >= 4u) {
        /* 0x04B99A move.w $14a(a4),d0 ; sub.w $146(a4),d0 ; asr.w #$3,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x14Au) - rd16(m, a4 + 0x146u));
        r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w >> 3));
        if ((int16_t)(r->d[0] & 0xFFFFu) <= 1 && (int16_t)(r->d[0] & 0xFFFFu) >= -1) {
            wr16(m, a4 + 0x146u, rd16(m, a4 + 0x14Au)); /* 0x04B9B0 */
        } else {
            wr16(m, a4 + 0x146u, (uint16_t)(rd16(m, a4 + 0x146u) + (uint16_t)r->d[0]));
        }
    }

    /* 0x04B9BC / 0x04B99A tail */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x158u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x154u));
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x152u);
    rom_4b6ea(r);                                   /* 0x04B9C8 jsr $4b6ea(pc) */
    wr16(m, a4 + 0x158u, (uint16_t)r->d[0]);        /* 0x04B9CC move.w d0,$158(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x146u));
    rom_4b638(m, r, 0x0004B9DCu);                   /* 0x04B9D8 jsr $4b638(pc) */
    r->d[0] -= rd32(m, a4 + 0x18u);                 /* 0x04B9DC sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x04B9E4 asr.l #$4 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);
    r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x04B9F0 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);
    w = (uint16_t)(rd16(m, a4 + 0x150u) - 1u);      /* 0x04B9FE subq.w #$1,$150(a4) */
    wr16(m, a4 + 0x150u, w);
    if ((int16_t)w < 0) {
        wr16(m, a4 + 0x140u, 0u);                   /* 0x04BA06 clr.w $140(a4) */
    }
    r->a[7] += 4u;                                  /* 0x04BA0A rts */
    return;

l_4b968:
    /* 0x04B968 move.l d1, $160(a4) ; clr.w $140(a4) */
    wr32(m, a4 + 0x160u, r->d[1]);
    wr16(m, a4 + 0x140u, 0u);
    /* 0x04B970 move.w $144(a4),d0 ; andi.w #$f0,d0 ; bne.b $4b98a */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x144u) & 0x00F0u));
    if ((uint16_t)r->d[0] == 0u) {
        /* 0x04B97A movem.l $150(a4),d0-d1 ; move.l d0,$8(a4) ; move.l d1,$14(a4) */
        r->d[0] = rd32(m, a4 + 0x150u);
        r->d[1] = rd32(m, a4 + 0x154u);
        wr32(m, a4 + 8u, r->d[0]);
        wr32(m, a4 + 0x14u, r->d[1]);
    } else {
        /* 0x04B98A movem.l $18(a4),d0-d1 ; add.l */
        r->d[0] = rd32(m, a4 + 0x18u);
        r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);
    }
    r->a[7] += 4u;                                  /* 0x04B988 / 0x04B998 rts */
}

/* 0x04BE40 / 0x04BE5E divu.l d0,d1: 32/32 unsigned divide, the quotient lands
 * in the whole long of D1 (D1.w is what the callers read). */
static void divu_l_32(f3regs_t *r)
{
    if (r->d[0] != 0u) {
        r->d[1] = r->d[1] / r->d[0];
    }
}

/* ROM 0x04BE18: octant atan of (D1,D0) -> D0.w angle (0..0x3FFF), D1 = radius */
static void rom_4be18(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4be18 */
    /* 0x04BE18 moveq #$0, d2 ; 0x04BE1A tst.l d0 ; bpl.b $4be22 */
    r->d[2] = 0x00000000u;
    if ((int32_t)r->d[0] < 0) {
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x04BE1E neg.l d0 */
        r->d[2] = 0x00000002u;                      /* 0x04BE20 moveq #$2, d2 */
    }
    /* 0x04BE22 tst.l d1 ; bpl.b $4be2a */
    if ((int32_t)r->d[1] < 0) {
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);    /* 0x04BE26 neg.l d1 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x04BE28 */
    }
    /* 0x04BE2A cmp.l d0, d1 ; bls.b $4be32 */
    if (r->d[1] > r->d[0]) {
        uint32_t t = r->d[0];                       /* 0x04BE2E exg.l d0, d1 */
        r->d[0] = r->d[1];
        r->d[1] = t;
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 4u)); /* 0x04BE30 */
    }
    /* 0x04BE32 move.l d0, d3 ; 0x04BE34 bne.b $4be3c */
    r->d[3] = r->d[0];
    if (r->d[0] == 0u) {
        r->d[0] = 0u;                               /* 0x04BE36 moveq #$0, d0 */
        r->d[1] = 0u;                               /* 0x04BE38 moveq #$0, d1 */
        r->a[7] += 4u;                              /* 0x04BE3A rts */
        return;
    }
    /* 0x04BE3C lsl.l #$8, d1 ; 0x04BE3E lsl.l #$2, d1 */
    r->d[1] = r->d[1] << 10;
    /* 0x04BE40 divu.l d0, d1 */
    divu_l_32(r);
    /* 0x04BE44 move.w $76(a16,d1.w*2), d0 (word table at 0x4BEBC) */
    r->d[0] = set_word(r->d[0],
                       rd16(m, 0x004BEBCu
                                 + (uint32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u));
    /* 0x04BE4A move.w d0, d1 ; 0x04BE4C exg.l d1, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    {
        uint32_t t = r->d[1];
        r->d[1] = r->d[3];
        r->d[3] = t;
    }
    /* 0x04BE4E addi.w #$8, d0 ; 0x04BE52 lsr.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4));
    /* 0x04BE54 jsr $a454.l */
    push_long(m, r, 0x0004BE5Au);
    Gl_00A454(m, r);
    /* 0x04BE5A lsl.l #$8, d1 ; 0x04BE5C lsr.w #$6, d0 ; 0x04BE5E divu.l d0, d1 */
    r->d[1] = r->d[1] << 8;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6));
    divu_l_32(r);
    /* 0x04BE62 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
    /* 0x04BE64 jmp ([$4be6a,pc,d2.w*4]): octant fix-up */
    switch ((int16_t)(r->d[2] & 0xFFFFu)) {
    case 0:                                         /* 0x04BEB6 */
        break;
    case 1:                                         /* 0x04BE8A */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        break;
    case 2:                                         /* 0x04BE8E */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x2000u));
        break;
    case 3:                                         /* 0x04BE96 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x2000u));
        break;
    case 4:                                         /* 0x04BE9C */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1000u));
        break;
    case 5:                                         /* 0x04BEA4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x1000u));
        break;
    case 6:                                         /* 0x04BEAA */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1000u));
        break;
    default:                                        /* 0x04BEB0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x1000u));
        break;
    }
    /* 0x04BEB6 andi.w #$3fff, d0 ; 0x04BEBA rts */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
    r->a[7] += 4u;
}

/* 0x04B7CC..0x04B8B0: clear the aim, then compute angle + distance to the
 * target at A4+$150 and store the facing byte A4+$158 and radius A4+$15C. */
static void aim_and_setup(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a1)
{
    /* 0x04B7DA move.l $8(a4), d2 ; 0x04B7DE move.l $14(a4), d3 */
    r->d[2] = rd32(m, a4 + 8u);
    r->d[3] = rd32(m, a4 + 0x14u);
    /* 0x04B7E2 movem.l $150(a4), d0-d1 */
    r->d[0] = rd32(m, a4 + 0x150u);
    r->d[1] = rd32(m, a4 + 0x154u);
    /* 0x04B7E8 sub.l d2, d0 ; 0x04B7EA sub.l d3, d1 */
    r->d[0] -= r->d[2];
    r->d[1] -= r->d[3];
    /* 0x04B7EC jsr $4be18(pc) */
    rom_4be18(m, r, a1 + 0x04u);
    /* 0x04B7F2 addi.w #$20, d0 ; 0x04B7F6 lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x20u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6));
    /* 0x04B7F8 move.b d0, $158(a4) ; 0x04B7FC move.l d1, $15c(a4) */
    wr8(m, a4 + 0x158u, (uint8_t)(r->d[0] & 0xFFu));
    wr32(m, a4 + 0x15Cu, r->d[1]);
}

static int rom_4b766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t w;
    uint16_t cls;

    /* 0x04B766 move.w #$1, $140(a4) ; 0x04B76C move.w (a0)+, d0 ; 0x04B76E move.w d0, $144(a4) */
    wr16(m, a4 + 0x140u, 0x0001u);
    w = rd16(m, a0);
    a0 += 2u;
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x144u, w);
    /* 0x04B772 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(w & 0x000Fu));
    cls = (uint16_t)(w & 0x000Fu);
    r->a[0] = a0;

    /* 0x04B776 cmpi.w #$3, d0 ; 0x04B77A bcc.b $4b794 */
    if (cls < 0x0003u) {
        /* 0x04B77C movem.w (a0)+, d1-d2 (movem.w sign-extends) */
        w = rd16(m, a0);
        r->d[1] = set_word(r->d[1], w);
        w = rd16(m, a0 + 2u);
        r->d[2] = set_word(r->d[2], w);
        a0 += 4u;
        r->a[0] = a0;
        r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B780 ext.l d1 */
        r->d[2] = (uint32_t)(int32_t)(int16_t)(r->d[2] & 0xFFFFu); /* 0x04B782 ext.l d2 */
        r->d[1] = r->d[1] << 8;                                /* 0x04B784 asl.l #$8, d1 */
        r->d[2] = r->d[2] << 8;                                /* 0x04B786 asl.l #$8, d2 */
        /* 0x04B788 movem.l d1-d2, $150(a4) */
        wr32(m, a4 + 0x150u, r->d[1]);
        wr32(m, a4 + 0x154u, r->d[2]);
        /* 0x04B78E jmp ([$4b7b4,pc,d0.w*4]) */
    } else {
        /* 0x04B794 move.w (a0)+, $150(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        wr16(m, a4 + 0x150u, w);
        r->a[0] = a0;
        /* 0x04B798 beq.b $4b7a0 */
        if (w != 0u) {
            /* 0x04B79A move.w (a0)+, $152(a4) */
            wr16(m, a4 + 0x152u, rd16(m, a0));
            a0 += 2u;
            r->a[0] = a0;
        } else {
            /* 0x04B7A0 move.w (a0)+, d1 ; 0x04B7A2 move.w d1, $152(a4) ;
             * 0x04B7A6 move.w d1, $158(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[1] = set_word(r->d[1], w);
            wr16(m, a4 + 0x152u, w);
            wr16(m, a4 + 0x158u, w);
            r->a[0] = a0;
        }
        /* 0x04B7AA move.w (a0)+, $154(a4) */
        wr16(m, a4 + 0x154u, rd16(m, a0));
        a0 += 2u;
        r->a[0] = a0;
        /* 0x04B7AE jmp ([$4b7b4,pc,d0.w*4]) */
    }

    switch (cls) {
    case 0:                                             /* 0x04B7CC */
        /* 0x04B7CC move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
        /* 0x04B7D6 move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        aim_and_setup(m, r, a4, 0x0004B7ECu);
        /* 0x04B800 move.b $158(a4), d0 ; 0x04B804 move.w $146(a4), d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x146u));
        /* 0x04B808 jsr $4b638(pc) */
        rom_4b638(m, r, 0x0004B80Cu);
        /* 0x04B80C movem.l d0-d1, $18(a4) ; 0x04B812 clr.l $160(a4) */
        wr32(m, a4 + 0x18u, r->d[0]);
        wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x160u, 0u);
        break;

    case 1:                                             /* 0x04B822 */
    case 2:                                             /* 0x04B818 + fall-through */
        if (cls == 2) {
            /* 0x04B818 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
            wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
            r->a[0] = a0;
        }
        /* 0x04B822 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $14a(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x14Au, (uint16_t)r->d[0]);
        /* 0x04B82C move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        aim_and_setup(m, r, a4, 0x0004B842u);
        wr32(m, a4 + 0x160u, 0u);
        /* 0x04B85A move.w $14a(a4), d0 ; 0x04B85E sub.w $146(a4), d0 ; bpl.b $4b86e */
        r->d[0] = set_word(r->d[0],
                           (uint16_t)(rd16(m, a4 + 0x14Au) - rd16(m, a4 + 0x146u)));
        if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {
            /* 0x04B864 move.w $144(a4), d0 ; 0x04B868 andi.w #$f0, d0 ; beq.b $4b874 */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x144u) & 0x00F0u));
            if ((uint16_t)r->d[0] != 0u) {
                goto l_4b86e;
            }
            /* 0x04B874 move.w $146(a4), d0 ; ext.l d0 ; move.l d0, d1 ;
             * lsl.l #$3, d0 ; add.l d1, d1 ; add.l d1, d0 -> 10x */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
            r->d[1] = r->d[0];
            r->d[0] = r->d[0] << 3;
            r->d[1] = r->d[1] + r->d[1];
            r->d[0] = r->d[0] + r->d[1];
            wr32(m, a4 + 0x164u, r->d[0]);
            r->a[7] += 4u;                              /* 0x04B886 rts */
            return 0;
        }
    l_4b86e:
        /* 0x04B86E clr.l $164(a4) ; 0x04B872 rts */
        wr32(m, a4 + 0x164u, 0u);
        break;

    case 3:                                             /* 0x04B888 */
        /* 0x04B888 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
        /* 0x04B892 move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        break;

    case 4:                                             /* 0x04B8A2 */
    case 5:                                             /* 0x04B898 + fall-through */
        if (cls == 5) {
            /* 0x04B898 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
            wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
            r->a[0] = a0;
        }
        /* 0x04B8A2 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $14a(a4) ;
         * 0x04B8AC move.l a0, $14c(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x14Au, (uint16_t)r->d[0]);
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        break;

    default:
        /* target outside the 6-entry table: no capture reaches it */
        return -1;
    }

    r->a[7] += 4u;                                      /* rts */
    return 0;
}
/* ROM 0x04B736: run one script command word from the list at A4+$14C, putting
 * the command in A4+$142.  Command 2 deletes the object (it drops our return
 * address), command 3 follows the pointer in (A0). */
static int rom_4b736(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t cmd;

    push_long(m, r, rts_addr);                      /* jsr $4b736 */
    for (;;) {
        a0 = rd32(m, a4 + 0x14Cu);                  /* 0x04B736 movea.l $14c(a4),a0 */
        r->a[0] = a0;
        cmd = rd16(m, a0);                          /* 0x04B73A move.w (a0)+,d0 */
        a0 += 2u;
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], cmd);
        wr16(m, a4 + 0x142u, cmd);                  /* 0x04B73C move.w d0,$142(a4) */
        if (cmd == 1u) {                            /* 0x04B764 rts */
            r->a[7] += 4u;
            return 0;
        }
        if (cmd == 2u) {
            /* 0x04B75A jsr $30880.l ; 0x04B760 clr.w (a4) ; addq.w #$4,a7 ; rts */
            rom_30880(m, r, 0x0004B760u);
            wr16(m, a4, 0u);
            r->a[7] += 8u;                          /* the handler drops our return address */
            return 0;
        }
        if (cmd == 3u) {                            /* 0x04B756 movea.l (a0),a0 ; bra $4b73a */
            a0 = rd32(m, a0);
            r->a[0] = a0;
            cmd = rd16(m, a0);
            a0 += 2u;
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], cmd);
            wr16(m, a4 + 0x142u, cmd);
            continue;
        }
        /* 0x04B766 script record parser */
        return rom_4b766(m, r);                     /* its rts pops our return address */
    }
}

int Gl_04AC66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t h;
    uint16_t w;
    uint8_t b;

    /* 0x04AC66 move.w #$20, $46(a4) */
    wr16(m, a4 + 0x46u, 0x0020u);
    /* 0x04AC6C tst.b $40(a4) ; beq.b $4ac78 ; 0x04AC72 move.w #$3e, $46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u) {
        wr16(m, a4 + 0x46u, 0x003Eu);
    }
    /* 0x04AC78 move.w #$df, $36(a4) ; 0x04AC7E move.w #$ffff, $3a(a4) */
    wr16(m, a4 + 0x36u, 0x00DFu);
    wr16(m, a4 + 0x3Au, 0xFFFFu);
    /* 0x04AC84 move.l $c(a4), d0 ; 0x04AC88 move.l d0, $14(a4) */
    r->d[0] = rd32(m, a4 + 0xCu);
    wr32(m, a4 + 0x14u, r->d[0]);
    /* 0x04AC8C sub.l -$2964(a5), d0 ; 0x04AC90 move.l d0, $c(a4) */
    r->d[0] -= rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0xCu, r->d[0]);
    /* 0x04AC94 move.b $42(a4), d0 ; 0x04AC98 move.b d0, d1 */
    b = rd8(m, a4 + 0x42u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
    /* 0x04AC9A andi.w #$f0, d0 ; 0x04AC9E lsl.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(b & 0xF0u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)(b & 0xF0u) << 8));
    /* 0x04ACA0 move.w d0, $62(a4) ; 0x04ACA4 $64(a4) ; 0x04ACA8 $66(a4) */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x64u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);
    /* 0x04ACAC andi.w #$f, d1 ; 0x04ACB0 ror.w #$4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(b & 0x0Fu));
    {
        uint16_t v = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)(v >> 4) | (uint16_t)(v << 12)));
    }
    /* 0x04ACB2..0x04ACBE move.w d1, $78/$7a/$7c/$7e(a4) */
    wr16(m, a4 + 0x78u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x7Au, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x7Cu, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x7Eu, (uint16_t)r->d[1]);
    /* 0x04ACC2 clr.w $72(a4) */
    wr16(m, a4 + 0x72u, 0u);
    /* 0x04ACC6 move.w -$5cf0(a5),d0 ; neg.w d0 ; addi.w #$28,d0 ; move.w d0,$74(a4) */
    w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x5CF0u) + 0x28u);
    wr16(m, a4 + 0x74u, w);
    /* 0x04ACD4 moveq #$0,d0 ; 0x04ACD6 move.b $43(a4),d0 ;
     * 0x04ACDA move.l $4ad0e(pc,d0.w*4), $14c(a4) */
    b = rd8(m, a4 + 0x43u);
    r->d[0] = (uint32_t)b;
    wr32(m, a4 + 0x14Cu, rd32(m, 0x0004AD0Eu + (uint32_t)b * 4u));
    /* 0x04ACE2 clr.w $144(a4) ; 0x04ACE6 clr.w $148(a4) */
    wr16(m, a4 + 0x144u, 0u);
    wr16(m, a4 + 0x148u, 0u);
    /* 0x04ACEA move.b $41(a4),d0 ; andi.w #$f,d0 ;
     * 0x04ACF2 movea.l $4acfe(pc,d0.w*4),a0 ; 0x04ACF8 move.l a0,$4(a4) ; jmp (a0) */
    b = (uint8_t)(rd8(m, a4 + 0x41u) & 0x0Fu);
    r->d[0] = (uint32_t)b;
    h = rd32(m, 0x0004ACFEu + (uint32_t)b * 4u);
    r->a[0] = h;
    wr32(m, a4 + 4u, h);
    if (h == 0x0004AD46u) {
        goto l_4ad46;
    }
    if (h == 0x0004AD66u) {
        goto l_4ad66;
    }
    if (h == 0x0004AD78u) {
        goto l_4ad78;
    }
    if (h == 0x0004ADAAu) {
        goto l_4adaa;
    }
    return -1;                                      /* outside the 4-entry table */

l_4adcc:
    /* 0x04ADCC jsr $4b8b2.l */
    rom_4b8b2(m, r, 0x0004ADD2u);
    /* 0x04ADD2 move.w $62(a4),d0 ; 0x04ADD6 move.w #$400,d1 ;
     * 0x04ADDA move.b $158(a4),d2 ; 0x04ADDE jsr $3a982.l */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x62u));
    r->d[1] = set_word(r->d[1], 0x0400u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);
    push_long(m, r, 0x0004ADE4u);
    Gl_03A982(m, r);
    /* 0x04ADE4 move.w d0, $62(a4) */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);
    /* 0x04ADE8 move.b $62(a4),d0 ; 0x04ADEC move.b $66(a4),d1 ; jsr $4b69a */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u);
    rom_4b69a(r);
    /* 0x04ADF6 move.b d0, $64(a4) ; 0x04ADFA move.b d1, $66(a4) */
    wr8(m, a4 + 0x64u, (uint8_t)(r->d[0] & 0xFFu));
    wr8(m, a4 + 0x66u, (uint8_t)(r->d[1] & 0xFFu));
    /* falls through into the shared body at 0x04ADFE */
l_4adfe:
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

l_4adb0:
    /* 0x04ADB0 jsr $4b736.l */
    if (rom_4b736(m, r, 0x0004ADB6u) < 0) {
        return -1;
    }
    /* 0x04ADB6 cmpi.w #$1, $142(a4) ; 0x04ADBC beq.b $4ad66 */
    if (rd16(m, a4 + 0x142u) == 0x0001u) {
        goto l_4ad66;
    }
    /* 0x04ADBE move.l #$4adc6, $4(a4) ; 0x04ADC6 tst.w $140(a4) ; beq.b $4adb0 */
    wr32(m, a4 + 4u, 0x0004ADC6u);
    if (rd16(m, a4 + 0x140u) == 0u) {
        goto l_4adb0;
    }
    goto l_4adcc;

l_4ad66:
    /* 0x04AD66 move.l #$4adfe, $4(a4) ; 0x04AD6E move.w #$2, $70(a4) ; 0x04AD74 bra.w $4adfe */
    wr32(m, a4 + 4u, 0x0004ADFEu);
    wr16(m, a4 + 0x70u, 0x0002u);
    goto l_4adfe;

l_4ad46:
    /* 0x04AD46 moveq #$0,d0 ; move.b $41(a4),d0 ; lsr.b #$4,d0 ;
     * 0x04AD4E cmp.w -$5cf0(a5),d0 ; 0x04AD52 bls.b $4ad66 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x41u) >> 4);
    if ((uint16_t)r->d[0] <= rd16(m, a5 - 0x5CF0u)) {
        goto l_4ad66;
    }
    /* 0x04AD54 move.l #$4adfe, $4(a4) ; 0x04AD5C move.w #$1, $70(a4) */
    wr32(m, a4 + 4u, 0x0004ADFEu);
    wr16(m, a4 + 0x70u, 0x0001u);
    goto l_4adfe;

l_4ad78:
    /* 0x04AD78 moveq #$0,d0 ; move.b $41(a4),d0 ; lsr.b #$4,d0 ;
     * 0x04AD80 cmp.w -$5cf0(a5),d0 ; 0x04AD84 bls.b $4adaa */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x41u) >> 4);
    if ((uint16_t)r->d[0] <= rd16(m, a5 - 0x5CF0u)) {
        goto l_4adaa;
    }
    /* 0x04AD86 move.w #$1, $70(a4) */
    wr16(m, a4 + 0x70u, 0x0001u);

l_4ad8c:
    /* 0x04AD8C jsr $4b736.l ; 0x04AD92 cmpi.w #$1, $142(a4) ; beq.b $4ad46 */
    if (rom_4b736(m, r, 0x0004AD92u) < 0) {
        return -1;
    }
    if (rd16(m, a4 + 0x142u) == 0x0001u) {
        goto l_4ad46;
    }
    /* 0x04AD9A move.l #$4ada2, $4(a4) */
    wr32(m, a4 + 4u, 0x0004ADA2u);
    /* 0x04ADA2 tst.w $140(a4) ; 0x04ADA6 beq.b $4ad8c ; 0x04ADA8 bra.b $4adcc */
    if (rd16(m, a4 + 0x140u) == 0u) {
        goto l_4ad8c;
    }
    goto l_4adcc;

l_4adaa:
    /* 0x04ADAA move.w #$2, $70(a4) */
    wr16(m, a4 + 0x70u, 0x0002u);
    goto l_4adb0;
}
