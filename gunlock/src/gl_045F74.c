/* ROM 0x045F74: count down A4+0x128; while >= 0 run 0x045CF8, on expiry fire
 * an aimed shot via 0x00A6C2 / 0x04B638 / 0x03A606, request sounds 0x32 and 0x33
 * via 0x0B562A, switch A4+0xF4 to 0x04601E (A4+0x128 = 0x20) and fall into 0x04601E. */
#include "gl_auto.h"

/* ROM 0x03A606: allocate a free 0x80-byte slot in bank 0x41C608 / 0x41DE08. */
static void sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A606 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x620Du);                 /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                               /* 0x03A62C lea.l $41de08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A632 move.w #$2f,d7 */
            a1 -= 0x80u;                                /* 0x03A636 lea.l -$80(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A63A tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A63E dbra d7,$3a636 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A644 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x0041C608u;                               /* 0x03A60E lea.l $41c608.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A614 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A618 tst.w (a1) */
                break;
            a1 += 0x80u;                                /* 0x03A61C lea.l $80(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A620 dbra d7,$3a618 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A626 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A64A move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A64C */
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A654 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A65A move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A65E clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A662 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A666 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A66A move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A670 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A67A rts */
}

/* ROM 0x0B55EA: copy one length-prefixed packet from A5+0x7122 into (A1,D1)&0x3FF. */
static void sub_B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t d0 = rd8(m, a2);
    uint32_t d1 = r->d[1];

    a2 += 1u;
    wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), (uint8_t)d0);
    d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu);
    for (;;) {
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x03FFu);
        d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu);
        if ((d0 & 0xFFFFu) == 0xFFFFu)
            break;
        wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), rd8(m, a2));
        a2 += 1u;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;
}

/* ROM 0x0B562A: sound-request gate (sound-FIFO part if taken). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a0;
    uint16_t d0w, d1w, d2w;
    uint8_t cmd_b;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {            /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
        if (rd8(m, a5 - 0x5D50u) == 0u ||               /* 0x0B5630 tst.b -$5d50(a5) ; beq.b $b563c */
            rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 tst.b -$5cf7(a5) ; bne.b $b563e */
            r->a[7] += 4u;                              /* 0x0B563C rts */
            return 0;
        }
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {             /* 0x0B563E tst.b -$7f5c(a5) ; bmi.b $b563c */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->a[2]);                           /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, a5 + 0x70A0u) == 0u) {                   /* 0x0B5648 tst.b $70a0(a5) ; bne.b $b5688 */
        d0w = rd16(m, r->a[7] + 0x1Cu);                 /* 0x0B564E move.w $1c(a7),d0 */
        if ((int16_t)d0w >= 0) {                        /* 0x0B5652 bmi.b $b5688 */
            d2w = rd16(m, 0x000B5EB4u);                 /* 0x0B5654 move.w $b5eb4.l,d2 */
            if ((int16_t)d0w <= (int16_t)d2w) {         /* 0x0B565A cmp.w d2,d0 ; bgt.b $b5688 */
                a1 = 0x00C00000u;                       /* 0x0B565E lea.l $c00000.l,a1 */
                d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664..0B5668 */
                a0 = rd32(m, a5 + 0x709Cu);             /* 0x0B566A movea.l $709c(a5),a0 */
                a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0B566E */
                cmd_b = rd8(m, a0);                     /* 0x0B5672..0B5674 */
                a0 += 1u;
                d0w = rd16(m, 0x000B568Eu + (uint32_t)cmd_b * 2u); /* 0x0B5676 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
                r->a[0] = a0;
                r->a[1] = a1;
                uint32_t handler = 0x000B568Eu + (uint32_t)(int32_t)(int16_t)d0w;
                if (handler == 0x000B5698u) {
                    push_long(m, r, 0x0B5682u);         /* 0x0B567E jsr $b568e(pc,d0.w) */
                    if (Gl_0B5698(m, r) < 0)
                        return -1;
                    d1w = (uint16_t)r->d[1];
                } else if (handler == 0x000B570Au) {
                    uint8_t ch = rd8(m, a0);
                    uint32_t a2 = a5 + 0x7122u;
                    push_long(m, r, 0x0B5682u);
                    wr8(m, a5 + 0x70A2u + (uint32_t)(ch & 0x7Fu), ch);
                    wr16(m, a2, 0x0381u); wr8(m, a2 + 2u, ch);
                    push_long(m, r, 0x0B5728u); sub_B55EA(m, r);
                    a2 = a5 + 0x7122u;
                    wr16(m, a2, 0x0486u); wr8(m, a2 + 2u, ch); wr8(m, a2 + 3u, rd8(m, a0 + 1u));
                    push_long(m, r, 0x0B573Au); sub_B55EA(m, r);
                    a2 = a5 + 0x7122u;
                    wr16(m, a2, 0x0488u); wr8(m, a2 + 2u, ch); wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                    push_long(m, r, 0x0B574Cu); sub_B55EA(m, r);
                    r->a[7] += 4u;
                    d1w = (uint16_t)r->d[1];
                } else if (handler == 0x000B574Eu) {
                    uint8_t d0b = rd8(m, a0);
                    uint16_t idx = (uint16_t)(d0b - 1u);
                    uint32_t pea_addr, a2;
                    idx = (uint16_t)(idx << 3);
                    idx = (uint16_t)((idx & 0xFF00u) | ((idx + rd8(m, a0 + 2u)) & 0xFFu));
                    pea_addr = a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)idx;
                    push_long(m, r, 0x0B5682u);         /* jsr $b568e(pc,d0.w) */
                    push_long(m, r, pea_addr);          /* 0x0B575C pea.l $7075(a5,d0.w) */
                    d0b = rd8(m, pea_addr);             /* 0x0B5762 move.b $7075(a5,d0.w),d0 */
                    if (d0b != 0u) {                    /* 0x0B5768 beq.b $b577e */
                        a2 = a5 + 0x7122u;
                        wr16(m, a2, 0x058Fu);
                        wr8(m, a2 + 2u, rd8(m, a0));
                        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                        wr8(m, a2 + 4u, d0b);
                        push_long(m, r, 0x0B577Eu); sub_B55EA(m, r);
                    }
                    a2 = a5 + 0x7122u;
                    wr16(m, a2, 0x068Du);
                    wr8(m, a2 + 2u, rd8(m, a0));
                    wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                    wr8(m, a2 + 4u, rd8(m, a0 + 3u));
                    wr8(m, a2 + 5u, rd8(m, a0 + 4u));
                    push_long(m, r, 0x0B5798u); sub_B55EA(m, r);
                    a2 = a5 + 0x7122u;
                    wr16(m, a2, 0x068Eu);
                    wr8(m, a2 + 2u, rd8(m, a0));
                    wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                    wr8(m, a2 + 4u, rd8(m, a0 + 5u));
                    wr8(m, a2 + 5u, rd8(m, a0 + 1u));
                    push_long(m, r, 0x0B57B2u); sub_B55EA(m, r);
                    a2 = rd32(m, r->a[7]);              /* 0x0B57B2 movea.l (a7)+,a2 */
                    r->a[7] += 4u;
                    wr8(m, a2, rd8(m, a0 + 5u));        /* 0x0B57B4 move.b $5(a0),(a2) */
                    r->a[7] += 4u;                      /* 0x0B57B8 rts */
                    d1w = (uint16_t)r->d[1];
                } else {
                    return -1;
                }
                d1w = (uint16_t)(d1w + d1w);            /* 0x0B5682 add.w d1,d1 */
                wr16(m, a1 + 0x480u, d1w);              /* 0x0B5684 move.w d1,$480(a1) */
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0x00u);                 /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->a[0] = rd32(m, r->a[7] + 0x0Cu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[2] = rd32(m, r->a[7] + 0x14u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                      /* 0x0B568C rts */
    return 0;
}

/* ROM 0x045D18: damped-velocity body of 0x045CF8 (when entered past tst.b $12c). */
static int sub_045D18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;
    uint16_t w;

    /* 0x045D18..0x045D3E */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x10Cu) >> 4);
    r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x110u) >> 4);
    r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x114u) >> 4);
    wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) - r->d[0]);
    wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) - r->d[1]);
    wr32(m, a4 + 0x114u, rd32(m, a4 + 0x114u) - r->d[2]);
    r->d[0] = rd32(m, a4 + 0x10Cu);
    r->d[1] = rd32(m, a4 + 0x110u);
    r->d[2] = rd32(m, a4 + 0x114u);
    wr32(m, a4 + 0x100u, rd32(m, a4 + 0x100u) + r->d[0]);
    wr32(m, a4 + 0x104u, rd32(m, a4 + 0x104u) + r->d[1]);
    wr32(m, a4 + 0x108u, rd32(m, a4 + 0x108u) + r->d[2]);

    if ((int16_t)rd16(m, a4 + 0x00F2u) < 0)
        goto e3a;
    if (rd32(m, a4 + 0x0108u) != 0u)
        goto e0e;
    if (rd8(m, a4 + 0x00FAu) != 0u)
        goto db0;

    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00001200u;
    r->d[4] -= 0x00002800u;
    r->d[5] -= 0x00001000u;
    push_long(m, r, 0x045D82u);
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u || (int16_t)w <= 0x27)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

db0:
    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00001000u;
    r->d[5] += 0x00002600u;
    push_long(m, r, 0x045E0Eu);
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u)
                return -1;
            if (rd8(m, a4 + 0x00FAu) == 0u && (int16_t)w <= 0x27)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

e0e:
    r->a[0] = a4 + 0x0124u;
    push_long(m, r, 0x045E18u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            d0 = r->d[1] & 0x3FFFu;
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)d0);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

e3a:
    r->a[0] = 0x000C143Eu;
    r->d[3] = 0x0000002Au;
    if (rd32(m, a4 + 0x0108u) != 0u)
        r->d[3] = 0x00000030u;
    w = rd16(m, a4 + 0x00F8u);
    if ((w & 0x8000u) == 0u) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x00F8u, w);
        if ((w & 0x8000u) == 0u)
            r->d[3] = 0x00000002u;
    }

    r->d[5] = rd8(m, a4 + 0x00FAu) != 0u ? 1u : 0u;
    d2 = rd32(m, a4 + 0x0108u);
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x100u);
    r->d[1] = rd32(m, a4 + 0x104u);
    if (d2 == 0u) {
        push_long(m, r, 0x045E74u);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x045E82u);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x00FCu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x00FEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x00FBu, (uint8_t)r->d[4]);
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00F2u));
    if ((r->d[2] & 0x8000u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = a4 + 0x0124u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FEu);
    r->d[5] = rd32(m, a4 + 0x100u);
    r->d[6] = rd32(m, a4 + 0x104u);
    r->d[7] = rd32(m, a4 + 0x108u);
    if (r->d[7] == 0u)
        return Gl_0306E6(m, r);

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    r->d[2] = set_word(r->d[2], 0x0002u);
    r->d[3] = set_word(r->d[3], 0x0006u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x00FBu);
    return Gl_030446(m, r);
}

int Gl_045F74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x0128u) - 1u); /* 0x045F74 subq.w #$1,$128(a4) */
    uint16_t d4w, d5w;

    wr16(m, a4 + 0x0128u, timer);
    if ((int16_t)timer >= 0)                            /* 0x045F78 bpl.w $45cf8 */
        return Gl_045CF8(m, r);

    /* 0x045F7C bra.b $45fb0 */
    r->d[0] = rd32(m, a4 + 0x0190u);                    /* 0x045FB0 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0194u);
    r->d[2] = rd32(m, a4 + 0x0100u);                    /* 0x045FB6 movem.l $100(a4),d2-d3 */
    r->d[3] = rd32(m, a4 + 0x0104u);
    push_long(m, r, 0x045FC2u);                         /* 0x045FBC jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    d4w = (uint16_t)r->d[0];                            /* 0x045FC2 move.w d0,d4 */
    d5w = (uint16_t)r->d[1];                            /* 0x045FC4 move.w d1,d5 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    uint32_t d2_hi;
    r->d[1] = set_word(r->d[1], 0x0180u);               /* 0x045FC6 move.w #$180,d1 */
    d2_hi = r->d[2] & 0xFFFFFF00u;
    push_long(m, r, 0x045FD0u);                         /* 0x045FCA jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[2] = d2_hi | (r->d[2] & 0xFFu);                /* 0x04B638 move.b d0,d2 preserves bits 31..8 */
    wr32(m, a4 + 0x010Cu, rd32(m, a4 + 0x010Cu) + r->d[0]); /* 0x045FD0 add.l d0,$10c(a4) */
    wr32(m, a4 + 0x0110u, rd32(m, a4 + 0x0110u) + r->d[1]); /* 0x045FD4 add.l d1,$110(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d4w;   /* 0x045FD8 move.b d4,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] + 0x80u) & 0xFFu); /* 0x045FDA addi.b #$80,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(d5w << 7));  /* 0x045FDE move.w d5,d1 ; 0x045FE0 lsl.w #7,d1 */
    d2_hi = r->d[2] & 0xFFFFFF00u;
    push_long(m, r, 0x045FE8u);                         /* 0x045FE2 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[2] = d2_hi | (r->d[2] & 0xFFu);                /* 0x04B638 move.b d0,d2 preserves bits 31..8 */
    r->d[0] += rd32(m, a4 + 0x0100u);                   /* 0x045FE8 add.l $100(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x0104u);                   /* 0x045FEC add.l $104(a4),d1 */
    r->d[3] = 0x00000003u;                              /* 0x045FF0 moveq #$3,d3 */
    push_long(m, r, 0x045FF8u);                         /* 0x045FF2 jsr $3a606.l */
    sub_03A606(m, r);
    push_word(m, r, 0x0032u);                           /* 0x045FF8 move.w #$32,-(a7) */
    push_long(m, r, 0x046002u);                         /* 0x045FFC jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x046002 addq.l #$2,a7 */
    push_word(m, r, 0x0033u);                           /* 0x046004 move.w #$33,-(a7) */
    push_long(m, r, 0x04600Eu);                         /* 0x046008 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x04600E addq.l #$2,a7 */
    wr32(m, a4 + 0x00F4u, 0x0004601Eu);                 /* 0x046010 move.l #$4601e,$f4(a4) */
    wr16(m, a4 + 0x0128u, 0x0020u);                     /* 0x046018 move.w #$20,$128(a4) */

    /* Falls through into 0x04601E: timer = 0x20 - 1 = 0x1F >= 0 -> 0x045D18 */
    timer = (uint16_t)(rd16(m, a4 + 0x0128u) - 1u);     /* 0x04601E subq.w #$1,$128(a4) */
    wr16(m, a4 + 0x0128u, timer);
    if ((int16_t)timer >= 0)                            /* 0x046022 bpl.w $45d18 */
        return sub_045D18(m, r);
    return -1;
}
