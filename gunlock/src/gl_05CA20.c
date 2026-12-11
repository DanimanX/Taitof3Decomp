/* ROM 0x05CA20: initialize flying enemy/boss unit at A4 and run its initial state tick. */
#include "gl_auto.h"

/* ROM 0x02A0D4: divide D0 (X) and D1 - A5[-0x4100] (Y) by A5[-0x40FC] via signed divs.w. */
static int sub_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t div = (int16_t)rd16(m, a5 - 0x40FCu);                   /* 0x02A0D4 move.w -$40fc(a5), d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)div;

    if (div != 0) {
        int32_t num0 = (int32_t)r->d[0];
        int32_t q0 = num0 / div;
        int32_t rem0 = num0 % div;
        if (q0 >= -32768 && q0 <= 32767) {                          /* 0x02A0D8 divs.w d2, d0 */
            r->d[0] = ((uint32_t)(uint16_t)(int16_t)rem0 << 16) | (uint16_t)(int16_t)q0;
        }
    }

    int32_t num1 = (int32_t)(r->d[1] - rd32(m, a5 - 0x4100u));      /* 0x02A0DA sub.l -$4100(a5), d1 */
    r->d[1] = (uint32_t)num1;
    if (div != 0) {
        int32_t q1 = num1 / div;
        int32_t rem1 = num1 % div;
        if (q1 >= -32768 && q1 <= 32767) {                          /* 0x02A0DE divs.w d2, d1 */
            r->d[1] = ((uint32_t)(uint16_t)(int16_t)rem1 << 16) | (uint16_t)(int16_t)q1;
        }
    }

    r->a[7] += 4u;                                                  /* 0x02A0E0 rts */
    return 0;
}

/* ROM 0x05CD46: clear the 8 sub-slot status bytes at A4+0x80..0xF0 (stride 0x10). */
static int sub_05CD46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x0080u;                                /* 0x05CD46 lea.l $80(a4), a0 */
    uint16_t d1 = 7u;                                               /* 0x05CD4A moveq #$7, d1 */

    r->d[0] = 0u;                                                   /* 0x05CD4C moveq #$0, d0 */
    for (;;) {
        wr8(m, a0, 0u);                                             /* 0x05CD4E move.b d0, (a0) */
        a0 += 0x10u;                                                /* 0x05CD50 lea.l $10(a0), a0 */
        if (d1 == 0u) {                                             /* 0x05CD54 dbra d1, $5cd4e */
            d1 = 0xFFFFu;
            break;
        }
        d1--;
    }
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;                         /* 0x05CD58 tst.w d1 */
    r->a[7] += 4u;                                                  /* 0x05CD5A rts */
    return 0;
}

/* ROM 0x05CD92: update and render active sub-slots at A4+0x80..0xF0. */
static int sub_05CD92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x0080u;                                /* 0x05CD92 lea.l $80(a4), a3 */
    uint16_t d7 = 7u;                                               /* 0x05CD96 moveq #$7, d7 */

    for (;;) {
        if (rd8(m, a3) != 0u) {                                     /* 0x05CD98 tst.b (a3) */
            /* 0x05CD9C (no capture reaches it yet, not counted) */
            uint16_t t = (uint16_t)(rd16(m, a3 + 2u) + 1u);
            wr16(m, a3 + 2u, t);
            int16_t idx = (int16_t)rd16(m, 0x0005CE08u + (uint32_t)(int16_t)t * 2u);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)idx;
            if (idx < 0) {
                wr8(m, a3, 0u);
            } else {
                uint32_t x = rd32(m, a3 + 4u) + (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0xCu);
                uint32_t y = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0xEu)
                           + rd32(m, r->a[5] - 0x294Cu);
                wr32(m, a3 + 4u, x);
                wr32(m, a3 + 8u, y);
                r->d[0] = x;
                r->d[1] = y;
                r->d[2] = (rd32(m, r->a[4] + 0x10u) + 0x0100u) & 0xFFFFu;
                r->d[2] = (rd32(m, r->a[4] + 0x10u) & 0xFFFF0000u) | r->d[2];
                r->d[3] = 0x36u;
                uint16_t off = (uint16_t)(((uint16_t)idx * 6u) << 4);
                r->a[0] = 0x000C2A2Cu + (uint32_t)(int16_t)off;
                uint8_t b = (uint8_t)((rd8(m, a3 + 1u) + 8u) >> 4);
                r->d[5] = (uint32_t)b;
                r->d[4] = 0x55u;
                r->a[3] = a3;
                r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
                push_long(m, r, 0x0005CDFEu);
                if (Gl_02A04E(m, r) < 0) return -1;
            }
        }
        a3 += 0x10u;                                                /* 0x05CDFE lea.l $10(a3), a3 */
        if (d7 == 0u) {                                             /* 0x05CE02 dbra d7, $5cd98 */
            d7 = 0xFFFFu;
            break;
        }
        d7--;
    }
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 4u;                                                  /* 0x05CE06 rts */
    return 0;
}

/* ROM 0x04B736: advance enemy script at A4+0x14C and dispatch on opcode word. */
static int sub_04B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x014Cu);                             /* 0x04B736 movea.l $14c(a4), a0 */

    for (;;) {
        uint16_t op = rd16(m, a0);                                  /* 0x04B73A move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | op;
        wr16(m, a4 + 0x0142u, op);                                  /* 0x04B73C move.w d0, $142(a4) */
        if (op == 0u) {                                             /* 0x04B740 jmp ([$4b746, pc, d0.w*4]) */
            /* 0x04B766 (no capture reaches it yet, not counted) */
            return Gl_04B766(m, r);
        } else if (op == 1u) {
            r->a[7] += 4u;                                          /* 0x04B764 rts */
            return 0;
        } else if (op == 3u) {
            /* 0x04B756 (no capture reaches it yet, not counted) */
            a0 = rd32(m, a0);
            r->a[0] = a0;
        } else {
            return -1;
        }
    }
}

/* ROM 0x009E4E: sine table lookup (sign-extended word at 0x009EF6 + (D0.b & 0xFF)*2). */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);                     /* 0x009E52 andi.w #$ff, d0 */
    r->a[0] = 0x00009EF6u;                                          /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)w * 2u); /* 0x009E56..009E5A */
    r->a[7] += 4u;                                                  /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: cosine table lookup (sign-extended word at 0x009F76 + (D0.b & 0xFF)*2). */
static int sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);                     /* 0x009E62 andi.w #$ff, d0 */
    r->a[0] = 0x00009F76u;                                          /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)w * 2u); /* 0x009E66..009E6A */
    r->a[7] += 4u;                                                  /* 0x009E6C rts */
    return 0;
}

/* ROM 0x04B638: scale angle D0.b and speed D1.w into 16.16 deltas in D0.l / D1.l. */
static int sub_04B638(const f3mem_t *m, f3regs_t *r)
{
    int32_t prod;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu);    /* 0x04B638 move.b d0, d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[1] & 0x0000FFFFu);    /* 0x04B63A move.w d1, d3 */
    push_long(m, r, 0x0004B642u);                                   /* 0x04B63C jsr $9e4e.l */
    if (sub_009E4E(m, r) < 0) return -1;

    prod = (int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04B642 muls.w d0, d1 */
    uint32_t d1 = (uint32_t)prod << 2;                              /* 0x04B644 asl.l #$2, d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                   /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;             /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu);    /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x0004B652u);                                   /* 0x04B64C jsr $9e5e.l */
    if (sub_009E5E(m, r) < 0) return -1;

    prod = (int32_t)(int16_t)(uint16_t)r->d[3] * (int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x04B652 muls.w d3, d0 */
    uint32_t d0 = (uint32_t)prod << 2;                              /* 0x04B654 asl.l #$2, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                   /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;             /* 0x04B658 ext.l d0 */

    r->a[7] += 4u;                                                  /* 0x04B65A rts */
    return 0;
}

/* ROM 0x04B8B2: motion/segment advance (handles case 3 at 0x04B9BC, delegates <3 to Gl_04B8B2). */
static int sub_04B8B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x0144u) & 0x000Fu;                  /* 0x04B8B2..04B8B6 */
    if (d0 < 3u) {
        return Gl_04B8B2(m, r);
    }
    r->d[0] = set_word(r->d[0], d0);
    if (d0 > 5u) {
        return -1;
    }
    if (d0 >= 4u) {
        /* 0x04B99A (no capture reaches it yet, not counted) */
        int16_t gap = (int16_t)((int16_t)rd16(m, a4 + 0x014Au) - (int16_t)rd16(m, a4 + 0x0146u)) >> 3;
        r->d[0] = set_word(r->d[0], (uint16_t)gap);
        if (gap > 1 || gap < -1) {
            wr16(m, a4 + 0x0146u, (uint16_t)(rd16(m, a4 + 0x0146u) + (uint16_t)gap));
        } else {
            wr16(m, a4 + 0x0146u, rd16(m, a4 + 0x014Au));
        }
    }
    /* 0x04B9BC */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0158u));             /* 0x04B9BC move.w $158(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0154u));             /* 0x04B9C0 move.w $154(a4), d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0152u);       /* 0x04B9C4 move.b $152(a4), d2 */
    push_long(m, r, 0x0004B9CCu);                                   /* 0x04B9C8 jsr $4b6ea(pc) */
    if (Gl_04B6EA(m, r) < 0) return -1;
    wr16(m, a4 + 0x0158u, (uint16_t)r->d[0]);                       /* 0x04B9CC move.w d0, $158(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0158u);       /* 0x04B9D0 move.b $158(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0146u));             /* 0x04B9D4 move.w $146(a4), d1 */
    push_long(m, r, 0x0004B9DCu);                                   /* 0x04B9D8 jsr $4b638(pc) */
    if (sub_04B638(m, r) < 0) return -1;

    int32_t dx = (int32_t)(r->d[0] - rd32(m, a4 + 0x0018u)) >> 4;   /* 0x04B9DC..04B9E4 */
    int32_t dy = (int32_t)(r->d[1] - rd32(m, a4 + 0x001Cu)) >> 4;   /* 0x04B9E0..04B9E6 */
    uint32_t vx = rd32(m, a4 + 0x0018u) + (uint32_t)dx;             /* 0x04B9E8 add.l d0, $18(a4) */
    uint32_t vy = rd32(m, a4 + 0x001Cu) + (uint32_t)dy;             /* 0x04B9EC add.l d1, $1c(a4) */
    wr32(m, a4 + 0x0018u, vx);
    wr32(m, a4 + 0x001Cu, vy);
    r->d[0] = vx;                                                   /* 0x04B9F0 movem.l $18(a4), d0-d1 */
    r->d[1] = vy;
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + vx);              /* 0x04B9F6 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0014u, rd32(m, a4 + 0x0014u) + vy);              /* 0x04B9FA add.l d1, $14(a4) */

    int16_t cnt = (int16_t)(rd16(m, a4 + 0x0150u) - 1u);            /* 0x04B9FE subq.w #$1, $150(a4) */
    wr16(m, a4 + 0x0150u, (uint16_t)cnt);
    if (cnt < 0) {                                                  /* 0x04BA02 bmi.b $4ba06 */
        /* 0x04BA06 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x0140u, 0u);
    }
    r->a[7] += 4u;                                                  /* 0x04BA04 / 0x04BA0A rts */
    return 0;
}

int Gl_05CA20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    wr16(m, a4 + 0x0046u, 0x0020u);                                 /* 0x05CA20 move.w #$20, $46(a4) */
    if (rd8(m, a4 + 0x0040u) != 0u) {                               /* 0x05CA26 tst.b $40(a4) */
        /* 0x05CA2C (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x0046u, 0x003Eu);
    }
    wr16(m, a4 + 0x0036u, 0x00DFu);                                 /* 0x05CA32 move.w #$df, $36(a4) */

    d0 = rd32(m, a4 + 0x000Cu);                                     /* 0x05CA38 move.l $c(a4), d0 */
    wr32(m, a4 + 0x0014u, d0);                                      /* 0x05CA3C move.l d0, $14(a4) */
    d0 -= rd32(m, a5 - 0x2964u);                                    /* 0x05CA40 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x000Cu, d0);                                      /* 0x05CA44 move.l d0, $c(a4) */

    wr16(m, a4 + 0x0026u, 0x0100u);                                 /* 0x05CA48 move.w #$100, $26(a4) */
    wr32(m, a4 + 0x0018u, 0u);                                      /* 0x05CA4E clr.l $18(a4) */
    wr32(m, a4 + 0x001Cu, 0u);                                      /* 0x05CA52 clr.l $1c(a4) */

    d0 = (uint32_t)rd8(m, a4 + 0x0042u) << 8;                       /* 0x05CA56..05CA5C */
    r->d[0] = d0;
    wr16(m, a4 + 0x0038u, (uint16_t)d0);                            /* 0x05CA5E move.w d0, $38(a4) */

    push_long(m, r, 0x0005CA66u);                                   /* 0x05CA62 jsr $5cd46(pc) */
    if (sub_05CD46(m, r) < 0) return -1;

    push_long(m, r, 0x0005CA6Eu);                                   /* 0x05CA68 jsr $5d046.l */
    if (Gl_05D046(m, r) < 0) return -1;
    wr32(m, a4 + 0x006Cu, r->a[1]);                                 /* 0x05CA6E move.l a1, $6c(a4) */

    push_long(m, r, 0x0005CA78u);                                   /* 0x05CA72 jsr $5d046.l */
    if (Gl_05D046(m, r) < 0) return -1;
    wr32(m, a4 + 0x0070u, r->a[1]);                                 /* 0x05CA78 move.l a1, $70(a4) */

    uint16_t w = rd16(m, a5 - 0x5CF0u);                             /* 0x05CA7C move.w -$5cf0(a5), d0 */
    w = (uint16_t)(0u - (w >> 2)) + 0x000Cu;                        /* 0x05CA80..05CA84 */
    wr16(m, a4 + 0x0060u, w);                                       /* 0x05CA88 move.w d0, $60(a4) */

    w = rd16(m, a5 - 0x5CF0u);                                      /* 0x05CA8C move.w -$5cf0(a5), d0 */
    w = (uint16_t)((w >> 3) + 2u);                                  /* 0x05CA90..05CA92 */
    wr16(m, a4 + 0x0062u, w);                                       /* 0x05CA94 move.w d0, $62(a4) */

    d0 = rd8(m, a4 + 0x0043u);                                      /* 0x05CA98..05CA9A */
    wr32(m, a4 + 0x014Cu, rd32(m, 0x0005CAC8u + d0 * 4u));          /* 0x05CA9E move.l $5cac8(pc,d0.w*4), $14c(a4) */
    wr16(m, a4 + 0x0144u, 0u);                                      /* 0x05CAA6 clr.w $144(a4) */
    wr16(m, a4 + 0x0148u, 0u);                                      /* 0x05CAAA clr.w $148(a4) */

    d0 = rd8(m, a4 + 0x0041u);                                      /* 0x05CAAE..05CAB0 */
    r->d[0] = d0;
    uint32_t a0 = rd32(m, 0x0005CAC0u + (uint32_t)(int16_t)d0 * 4u); /* 0x05CAB4 movea.l $5cac0(pc,d0.w*4), a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0004u, a0);                                      /* 0x05CABA move.l a0, $4(a4) */
    if (a0 == 0x0005CAE4u) {                                        /* 0x05CABE jmp (a0) */
        for (;;) {
            push_long(m, r, 0x0005CAEAu);                           /* 0x05CAE4 jsr $4b736.l */
            if (sub_04B736(m, r) < 0) return -1;
            if (rd16(m, a4 + 0x0142u) == 1u) {                      /* 0x05CAEA cmpi.w #$1, $142(a4) ; beq.b $5cad8 */
                /* 0x05CAD8 (no capture reaches it yet, not counted) */
                wr32(m, a4 + 0x0004u, 0x0005CC74u);
                break;
            }
            wr32(m, a4 + 0x0004u, 0x0005CAFAu);                     /* 0x05CAF2 move.l #$5cafa, $4(a4) */
            if (rd16(m, a4 + 0x0140u) != 0u) {                      /* 0x05CAFA tst.w $140(a4) ; beq.b $5cae4 */
                push_long(m, r, 0x0005CB06u);                       /* 0x05CB00 jsr $4b8b2.l */
                if (sub_04B8B2(m, r) < 0) return -1;
                r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0038u); /* 0x05CB06 move.w $38(a4), d0 */
                int16_t d1 = 0x03C0;                                /* 0x05CB0A move.w #$3c0, d1 */
                if ((int16_t)rd16(m, a4 + 0x0154u) < 0) {           /* 0x05CB0E..05CB14 */
                    d1 = (int16_t)(-d1);
                }
                r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0152u); /* 0x05CB16 move.b $152(a4), d2 */
                push_long(m, r, 0x0005CB20u);                       /* 0x05CB1A jsr $4b6ea.l */
                if (Gl_04B6EA(m, r) < 0) return -1;
                wr16(m, a4 + 0x0038u, (uint16_t)r->d[0]);           /* 0x05CB20 move.w d0, $38(a4) */
                uint8_t c64 = (uint8_t)(rd8(m, a4 + 0x0064u) + 1u); /* 0x05CB24 addq.b #$1, $64(a4) */
                wr8(m, a4 + 0x0064u, c64);
                if (c64 >= 3u) {                                    /* 0x05CB28 cmpi.b #$3, $64(a4) ; bcs.w $5cbca */
                    return -1;
                }
                if (rd8(m, a4 + 0x003Cu) == 0u                      /* 0x05CBCA tst.b $3c(a4) ; bne.w $5cc74 */
                    && rd8(m, a4 + 0x003Eu) == 0u) {                /* 0x05CBD2 tst.b $3e(a4) ; bne.w $5cc74 */
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0024u); /* 0x05CBDA movem.w $24(a4), d0-d1 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0026u);
                    push_long(m, r, 0x0005CBE6u);                   /* 0x05CBE0 jsr $4b4f6.l */
                    if (Gl_04B4F6(m, r) < 0) return -1;
                    wr8(m, a4 + 0x006Au, (uint8_t)r->d[0]);         /* 0x05CBE6 move.b d0, $6a(a4) */
                    if ((uint16_t)r->d[1] > 0x0060u) {              /* 0x05CBEA cmpi.w #$60, d1 ; bls.w $5cc74 */
                        uint16_t d1y = (uint16_t)(rd16(m, a4 + 0x0026u) + 0x0028u);
                        uint16_t d1x = (uint16_t)(rd16(m, a4 + 0x0024u) + 0x0072u);
                        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1y;
                        if (d1y <= 0x00C0u) {                       /* 0x05CBFA cmpi.w #$c0, d1 ; bhi.b $5cc74 */
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1x;
                            if (d1x <= 0x00E4u) {                   /* 0x05CC08 cmpi.w #$e4, d1 ; bhi.b $5cc74 */
                                int16_t c60 = (int16_t)(rd16(m, a4 + 0x0060u) - 1u); /* 0x05CC0E subq.w #$1, $60(a4) */
                                wr16(m, a4 + 0x0060u, (uint16_t)c60);
                                if (c60 < 0) {                      /* 0x05CC12 bpl.w $5cc74 */
                                    return -1;
                                }
                            }
                        }
                    }
                }
                break;
            }
        }
    } else if (a0 == 0x0005CAD8u) {
        /* 0x05CAD8 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x0004u, 0x0005CC74u);
    } else {
        return -1;
    }

    /* 0x05CC74 */
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05CC74 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0014u);                                /* 0x05CC78 move.l $14(a4), d1 */
    push_long(m, r, 0x0005CC82u);                                   /* 0x05CC7C jsr $2a0d4.l */
    if (sub_02A0D4(m, r) < 0) return -1;
    wr16(m, a4 + 0x0048u, (uint16_t)r->d[0]);                       /* 0x05CC82 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);

    push_long(m, r, 0x0005CC8Eu);                                   /* 0x05CC88 jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                                  /* 0x05CC8E beq.b $5cca4 */
        /* 0x05CC90 (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x0036u) - (int16_t)r->d[1]);
        wr16(m, a4 + 0x0036u, (uint16_t)hp);
        if (hp < 0) {
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x003Au) < 0) {
            wr16(m, a4 + 0x003Au, 1u);
        }
    }

    /* 0x05CCA4 */
    d0 = rd32(m, a4 + 0x0014u) - rd32(m, a5 - 0x2964u);             /* 0x05CCA4..05CCA8 */
    r->d[0] = d0;
    wr32(m, a4 + 0x000Cu, d0);                                      /* 0x05CCAC move.l d0, $c(a4) */

    uint16_t d3 = rd16(m, a4 + 0x0046u);                            /* 0x05CCB0 move.w $46(a4), d3 */
    int16_t d3a = (int16_t)rd16(m, a4 + 0x003Au);                   /* 0x05CCB4 tst.w $3a(a4) */
    if (d3a >= 0) {
        /* 0x05CCBA (no capture reaches it yet, not counted) */
        d3a--;
        wr16(m, a4 + 0x003Au, (uint16_t)d3a);
        if (d3a >= 0) {
            d3 = 2u;
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0048u);      /* 0x05CCC2 movem.w $48(a4), d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    r->d[4] = 0x55u;                                                /* 0x05CCC8 moveq #$55, d4 */
    uint8_t d5b = (uint8_t)((rd8(m, a4 + 0x0038u) + 8u) >> 4);      /* 0x05CCCA..05CCD4 */
    r->d[5] = (uint32_t)d5b;
    r->a[0] = 0x000C2956u;                                          /* 0x05CCD6 lea.l $c2956.l, a0 */
    push_long(m, r, 0x0005CCE2u);                                   /* 0x05CCDC jsr $2aa14.l */
    if (Gl_02AA14(m, r) < 0) return -1;

    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);                       /* 0x05CCE2 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);

    push_long(m, r, 0x0005CCECu);                                   /* 0x05CCE8 jsr $5cd92(pc) */
    if (sub_05CD92(m, r) < 0) return -1;

    if ((int16_t)rd16(m, a4 + 0x0026u) < (int16_t)0xFF48u) {        /* 0x05CCEE cmpi.w #$ff48, $26(a4) */
        /* 0x05CCF6 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[4] = 0x55u;                                                /* 0x05CD00 moveq #$55, d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;                         /* 0x05CD02 move.w #$4, d2 */
    return Gl_03058A(m, r);                                         /* 0x05CD06 jmp $3058a.l */
}
