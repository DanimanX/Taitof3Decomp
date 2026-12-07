/* ROM 0x018F1C: update layer via 0x012B24 and 0x01310A, advance raster wave phase *(A5-0x7F48), fill 16-entry flat prefix and sine-modulated scanline scroll/zoom tables at *(A5-0x5CC4) and *(A5-0x5CB4), and queue script transition 0x018FDE via Gl_0016AA when A4+0x1C == 0x019104. */
#include "gl_auto.h"

/* ROM 0x012FCC: compute layer scroll delta (D0, D1) from table 0x012FF6[D5] and zoom D2, negated if *(A5-0x5D51) != 0. */
static int sGl_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t tbl = (int16_t)rd16(m, 0x00012FF6u + (uint32_t)(int16_t)d5w * 2u); /* 0x012FD0 */
    int32_t d0 = (int32_t)((int32_t)(int16_t)d2w * (int32_t)tbl) << 8; /* 0x012FD6..0x012FD8 */
    int32_t d1;

    push_long(m, r, r->d[2]);                                   /* 0x012FCC movem.l d2, -(a7) */
    d2w &= 0x00FEu;                                             /* 0x012FDA andi.w #$fe, d2 */
    d1 = (int32_t)((int32_t)(int16_t)d2w * 0x0071) << 8;        /* 0x012FDE..0x012FE4 */
    if (rd8(m, a5 - 0x5D51u) != 0u) {                           /* 0x012FE6..0x012FEA */
        d0 = -d0;                                               /* 0x012FEC neg.l d0 */
        d1 = -d1;                                               /* 0x012FEE neg.l d1 */
    }
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x012FF4 rts */
    return 0;
}

/* ROM 0x012B24: commit previous layer regs via pointer table 0x012F78[A4+4], compute scale/scroll from A4+0x10..0x17 and A5-0x2968/0x2954. */
static int sGl_012B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d5w = rd16(m, a4 + 4u);                            /* 0x012B24 move.w $4(a4), d5 */
    uint16_t idx = (uint16_t)(d5w * 4u);                        /* 0x012B28..0x012B2C */
    uint32_t a1 = 0x00012F78u + (uint32_t)(int16_t)idx * 4u;    /* 0x012B2E lea.l $448(pc, d0.w * 4), a1 */
    uint32_t a0;
    int32_t d7, d6, d3, d2;
    uint8_t d0b;
    int64_t prod, num;
    int32_t div_res, rem_res, den;
    uint32_t u0;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012B34..0x012B36 */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012B3A..0x012B3C */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012B40..0x012B42 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012B46..0x012B48 */

    d7 = (int32_t)rd16(m, a4 + 0x14u);                          /* 0x012B4C..0x012B4E */
    d6 = (int32_t)rd32(m, a4 + 0x10u) >> 8;                     /* 0x012B52..0x012B56 asr.l #8 */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x0100u);            /* 0x012B58..0x012B5C addi.w #$100 ; ext.l */
    wr16(m, a4 + 0x28u, (uint16_t)d6);                          /* 0x012B5E */

    d7 = -d7 + 0x00010000;                                      /* 0x012B62..0x012B64 */
    d3 = d7 * d6;                                               /* 0x012B6A..0x012B6C muls.l d6, d3 */
    d3 = ((-d3) >> 8) + 0x00010000;                             /* 0x012B70..0x012B74 */
    if (d3 < 0) {                                               /* 0x012B7A bpl */
        d3 = 0;                                                 /* 0x012B7C (no capture reaches it yet, not counted) */
    }
    d2 = (d3 >> 8) & 0x000000FF;                                /* 0x012B7E..0x012B82 */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                            /* 0x012B86 */
    d0b = (uint8_t)((uint8_t)(-(int8_t)((uint8_t)d2 >> 1)) + 0x80u); /* 0x012B8A..0x012B90 */
    wr8(m, a4 + 0x37u, d0b);                                    /* 0x012B94 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    r->d[3] = (uint32_t)d3;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = (uint32_t)d6;
    r->d[7] = (uint32_t)d7;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00012B9Cu);                               /* 0x012B98 jsr $12fcc(pc) */
    sGl_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);                               /* 0x012B9C */
    wr32(m, a4 + 0x3Cu, r->d[1]);                               /* 0x012BA0 */

    u0 = rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);              /* 0x012BA4..0x012BA8 */
    prod = (int64_t)(int32_t)u0 * (int64_t)((int32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BAC..0x012BB4 */
    den = (int32_t)rd8(m, a4 + 0x17u);                          /* 0x012BB8..0x012BBA */
    if (den == 0) {
        return -1;
    }
    div_res = (int32_t)(prod / den);                            /* 0x012BBE divs.l */
    rem_res = (int32_t)(prod % den);
    u0 = (uint32_t)div_res + 0x00900000u;                       /* 0x012BC2 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + u0);              /* 0x012BC8 */
    u0 = (u0 >> 16) | (u0 << 16);                               /* 0x012BCC swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)u0);                          /* 0x012BCE */

    u0 = rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u);           /* 0x012BD2..0x012BD6 */
    wr32(m, a4 + 0x0Cu, u0);                                    /* 0x012BDA */
    num = (int64_t)(int32_t)u0 * (int64_t)((int32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BDE..0x012BE6 */
    div_res = (int32_t)(num / den);                             /* 0x012BEA..0x012BF0 */
    rem_res = (int32_t)(num % den);
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + (uint32_t)div_res); /* 0x012BF4 */
    u0 = ((uint32_t)div_res >> 16) | ((uint32_t)div_res << 16); /* 0x012BF8 swap d0 */
    wr16(m, a4 + 0x34u, (uint16_t)u0);                          /* 0x012BFA */
    wr16(m, a4 + 0x18u, (uint16_t)u0);                          /* 0x012BFE */

    r->d[0] = u0;
    r->d[1] = (uint32_t)den;
    r->d[4] = (uint32_t)rem_res;
    r->a[7] += 4u;                                              /* 0x012C02 rts */
    return 0;
}

/* ROM 0x0024A4: clear (D1.w+1) longs per row for (D1_hi.w+1) rows at A0 with stride 0x100. */
static int sGl_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t saved_d2 = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t d1 = (r->d[1] >> 16) | (r->d[1] << 16);            /* 0x0024A8 swap d1 */
    uint16_t row = (uint16_t)(d1 >> 16);
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a1 = a0;

    push_word(m, r, saved_d2);                                  /* 0x0024A4 move.w d2, -(a7) */
    do {
        uint16_t col = d0w;                                     /* 0x0024AA move.w d0, d1 */
        a1 = a0;                                                /* 0x0024AC lea.l (a0), a1 */
        do {
            wr32(m, a1, 0u);                                    /* 0x0024AE move.l d2, (a1)+ */
            a1 += 4u;
        } while (col-- != 0u);                                  /* 0x0024B0 dbra d1 */
        a0 += 0x0100u;                                          /* 0x0024B4 lea.l $100(a0), a0 */
    } while (row-- != 0u);                                      /* 0x0024B8..0x0024BA swap d1 ; dbra d1 */

    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = set_word(0u, rd16(m, r->a[7]));                   /* 0x0024BE move.w (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 2u;
    r->a[7] += 4u;                                              /* 0x0024C0 rts */
    return 0;
}

/* ROM 0x01310A: check scroll tilemap threshold (A4+0x18 - A4+0x1A >= 0x40); when reached, execute tilemap script commands at *(A4+0x1C). */
static int sGl_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au)); /* 0x01310A..0x01310E */
    uint16_t d0w;
    uint32_t a3, a2;

    if (diff < 0x40) {                                          /* 0x013112..0x013116 cmpi.w #$40 ; bge */
        r->d[0] = set_word(r->d[0], (uint16_t)diff);
        r->a[7] += 4u;                                          /* 0x013118 rts */
        return 0;
    }

    d0w = rd16(m, a4 + 4u);                                     /* 0x01311A move.w $4(a4), d0 */
    a3 = rd32(m, 0x000131D8u + (uint32_t)(int16_t)d0w * 4u) + 0x1000u; /* 0x01311E..0x013124 */
    d0w = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x0040u);            /* 0x013128..0x01312C */
    wr16(m, a4 + 0x1Au, d0w);                                   /* 0x013130 */
    d0w = (uint16_t)(((d0w + 0x0140u) & 0x03F0u) >> 2);         /* 0x013134..0x01313C */
    a3 += (uint32_t)(int16_t)d0w;                               /* 0x01313E adda.w d0, a3 */
    a2 = rd32(m, a4 + 0x1Cu);                                   /* 0x013140 movea.l $1c(a4), a2 */

    for (;;) {
        uint16_t cmd = rd16(m, a2);                             /* 0x013144 move.w (a2)+, d0 */
        a2 += 2u;
        if ((int16_t)cmd < 0) {                                 /* 0x013146 bmi.b $13186 */
            uint16_t sub = cmd & 0x00FFu;                       /* 0x013186 andi.w #$ff, d0 */
            if (sub == 0u) {                                    /* 0x01318A beq.b $131a8 */
                uint32_t a0 = a3;
                int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
                uint32_t d1v, d0v;
                a0 += (uint32_t)(int16_t)(dx << 8);             /* 0x0131AA..0x0131B0 */
                a0 += (uint32_t)(int16_t)(dy * 4);              /* 0x0131B2..0x0131BA */
                d1v = rd8(m, a2++);                             /* 0x0131BC..0x0131BE */
                d0v = rd8(m, a2++);                             /* 0x0131C0..0x0131C2 */
                r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
                r->d[0] = d0v; r->d[1] = d1v;
                push_long(m, r, 0x000131CAu);                   /* 0x0131C4 jsr $24a4.l */
                sGl_0024A4(m, r);
                a2 = r->a[2]; a3 = r->a[3];
                if ((rd8(m, a2) & 0x40u) == 0u) continue;       /* 0x0131CA..0x0131CE */
                wr32(m, a4 + 0x1Cu, a2);                        /* 0x0131D2 */
                r->a[7] += 4u;                                  /* 0x0131D6 rts */
                return 0;
            } else if (sub == 1u) {                             /* 0x01318C..0x013190 (0x01319A no capture reaches it yet, not counted) */
                a2 = rd32(m, a2);
                if ((rd8(m, a2) & 0x40u) == 0u) continue;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            } else {                                            /* 0x013192 (no capture reaches it yet, not counted) */
                a2 -= 2u;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            }
        } else {                                                /* 0x013148..0x013184 (no capture reaches it yet, not counted) */
            uint32_t a0 = a3;
            int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
            uint32_t d1raw, rol, d1idx;
            uint32_t target;
            r->d[0] = (uint32_t)(cmd & 0x01FFu) << 16 | (r->d[0] >> 16); /* 0x013148..0x01314C */
            a0 += (uint32_t)(int16_t)(dx << 8);                 /* 0x013150..0x013156 */
            a0 += (uint32_t)(int16_t)(dy * 4);                  /* 0x013158..0x013160 */
            d1raw = rd32(m, a2);                                /* 0x013162 move.l (a2)+, d1 */
            a2 += 4u;
            r->d[2] = d1raw & 0x0FFFFFFFu;                      /* 0x013164..0x013166 */
            r->a[1] = r->d[2];                                  /* 0x01316C movea.l d2, a1 */
            rol = (d1raw << 3) | (d1raw >> 29);                 /* 0x01316E rol.l #$3, d1 */
            d1idx = rol & 7u;                                   /* 0x013170 andi.w #$7, d1 */
            r->d[1] = set_word(rol, (uint16_t)d1idx);
            r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
            target = rd32(m, 0x000130D4u + d1idx * 4u);
            push_long(m, r, 0x0001317Au);                       /* 0x013174 jsr ([$130d4, d1.w * 4]) */
            if (target == 0x00001F7Cu) {
                if (Gl_001F7C(m, r) < 0) return -1;
            } else if (target == 0x0000208Cu) {
                if (Gl_00208C(m, r) < 0) return -1;
            } else if (target == 0x00002000u) {
                if (Gl_002000(m, r) < 0) return -1;
            } else if (target == 0x00002116u) {
                if (Gl_002116(m, r) < 0) return -1;
            } else {
                return -1;
            }
            a2 = r->a[2]; a3 = r->a[3];
            if ((rd8(m, a2) & 0x40u) == 0u) continue;           /* 0x01317A..0x01317E */
            wr32(m, a4 + 0x1Cu, a2);                            /* 0x013180 move.l a2, $1c(a4) */
            r->a[7] += 4u;                                      /* 0x013184 rts */
            return 0;
        }
    }
}

/* ROM 0x009E4E: 256-entry signed 16-bit sine/lookup table at 0x009EF6 indexed by (uint8_t)D0, sign-extended to 32 bits. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;                                  /* 0x009E4E lea.l $9ef6(pc), a0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);               /* 0x009E52 andi.w #$ff, d0 */
    int16_t v = (int16_t)rd16(m, a0 + (uint32_t)idx * 2u);      /* 0x009E56 move.w (a0, d0.w * 2), d0 */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)v;                             /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                              /* 0x009E5C rts */
    return 0;
}

int Gl_018F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t d6b, d7b;
    int16_t d5w, d0w;
    uint16_t d1w, d2w;
    uint32_t a2, a3;

    push_long(m, r, 0x00018F22u);                               /* 0x018F1C jsr $12b24.l */
    if (sGl_012B24(m, r) < 0) return -1;

    wr16(m, a5 - 0x7F48u, (uint16_t)(rd16(m, a5 - 0x7F48u) + 8u)); /* 0x018F22 */
    wr16(m, a5 - 0x7F46u, 0u);                                  /* 0x018F28 clr.w -$7f46(a5) */

    push_long(m, r, 0x00018F32u);                               /* 0x018F2C jsr $1310a.l */
    if (sGl_01310A(m, r) < 0) return -1;

    d6b = rd8(m, a4 + 0x40u);                                   /* 0x018F32 move.b $40(a4), d6 */
    d7b = rd8(m, a4 + 0x41u);                                   /* 0x018F36 move.b $41(a4), d7 */
    d5w = (int16_t)(rd16(m, a5 - 0x7F48u) & 0x01FFu);           /* 0x018F3A..0x018F3E */
    d5w = (int16_t)(-(int16_t)(d5w - 0x0090) + 0x0040);         /* 0x018F42..0x018F48 */
    a2 = rd32(m, a5 - 0x5CC4u);                                 /* 0x018F4C movea.l -$5cc4(a5), a2 */
    a3 = rd32(m, a5 - 0x5CB4u);                                 /* 0x018F50 movea.l -$5cb4(a5), a3 */
    r->d[4] = 0x0000000Du;                                      /* 0x018F54 moveq #$d, d4 */

    d0w = (int16_t)(d5w - 0x0010);                              /* 0x018F56..0x018F58 */
    d1w = 0x003Fu;                                              /* 0x018F5C move.w #$3f, d1 */
    d2w = 0u;                                                   /* 0x018F60 moveq #$0, d2 */
    r->d[2] = 0u;
    while (d0w < d5w) {                                         /* 0x018F72..0x018F74 cmp.w d5, d0 ; blt */
        if ((uint16_t)d0w <= 0x00DFu) {                         /* 0x018F62..0x018F66 cmpi.w #$df ; bhi */
            wr16(m, a3 + (uint32_t)(int32_t)d0w * 2u, d1w);     /* 0x018F68 move.w d1, (a3, d0.w * 2) */
            wr16(m, a2 + (uint32_t)(int32_t)d0w * 2u, d2w);     /* 0x018F6C move.w d2, (a2, d0.w * 2) */
        }
        d0w = (int16_t)(d0w + 1);                               /* 0x018F70 addq.w #$1, d0 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], d1w);

    while (d5w <= 0x00DF) {                                     /* 0x018F76..0x018F7A cmpi.w #$df, d5 ; bgt */
        if (d5w >= 0) {                                         /* 0x018F7C..0x018F7E tst.w d5 ; bmi */
            int16_t s0;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d7b;            /* 0x018F80 move.b d7, d0 */
            push_long(m, r, 0x00018F88u);                       /* 0x018F82 jsr $9e4e.l */
            sGl_009E4E(m, r);
            s0 = (int16_t)((int16_t)r->d[0] >> 13);             /* 0x018F88 asr.w d4, d0 (d4=13) */
            s0 = (int16_t)(s0 & 0x01FF);                        /* 0x018F8A andi.w #$1ff, d0 */
            wr16(m, a2 + (uint32_t)(int32_t)d5w * 2u, (uint16_t)s0); /* 0x018F8E move.w d0, (a2, d5.w * 2) */
            s0 = (int16_t)(s0 << 4);                            /* 0x018F92 asl.w #$4, d0 */
            s0 = (int16_t)((s0 & 0xFF00) | (uint8_t)((uint8_t)s0 + d6b)); /* 0x018F94 add.b d6, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)s0);
            push_long(m, r, 0x00018F9Cu);                       /* 0x018F96 jsr $9e4e.l */
            sGl_009E4E(m, r);
            s0 = (int16_t)((int16_t)r->d[0] >> 8);              /* 0x018F9C asr.w #$8, d0 */
            s0 = (int16_t)(s0 | 0x003F);                        /* 0x018F9E ori.w #$3f, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)s0);
            wr16(m, a3 + (uint32_t)(int32_t)d5w * 2u, (uint16_t)s0); /* 0x018FA2 move.w d0, (a3, d5.w * 2) */
        }
        d6b = (uint8_t)(d6b + 0x10u);                           /* 0x018FA6 addi.b #$10, d6 */
        d7b = (uint8_t)(d7b + 6u);                              /* 0x018FAA addq.b #$6, d7 */
        d5w = (int16_t)(d5w + 1);                               /* 0x018FAC addq.w #$1, d5 */
    }

    r->d[5] = set_word(r->d[5], (uint16_t)d5w);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;
    r->a[2] = a2;
    r->a[3] = a3;

    wr8(m, a4 + 0x40u, (uint8_t)(rd8(m, a4 + 0x40u) + 3u));     /* 0x018FB0 addq.b #$3, $40(a4) */
    wr8(m, a4 + 0x41u, (uint8_t)(rd8(m, a4 + 0x41u) + 1u));     /* 0x018FB4 addq.b #$1, $41(a4) */

    if (rd32(m, a4 + 0x1Cu) == 0x00019104u) {                   /* 0x018FB8..0x018FC0 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00018FDEu);                           /* 0x018FC4 move.l #$18fde, -(a7) */
        push_word(m, r, 1u);                                    /* 0x018FCA move.w #$1, -(a7) */
        push_long(m, r, 0x00018FD4u);                           /* 0x018FCE jsr $16aa.l */
        if (Gl_0016AA(m, r) < 0) return -1;
        r->a[7] += 6u;                                          /* 0x018FD4 addq.l #$6, a7 */
        wr32(m, a4, 0x00018FDCu);                               /* 0x018FD6 move.l #$18fdc, (a4) */
    }

    r->a[7] += 4u;                                              /* 0x018FC2 / 0x018FDC rts */
    return 0;
}
