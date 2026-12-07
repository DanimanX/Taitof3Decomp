/* ROM 0x018DF4: temporarily clamp/dampen *(A5-0x2954) above 0xC0 by 1/8, update layer via 0x012B24 and 0x01310A, then restore *(A5-0x2954). */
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

/* ROM 0x01310A: check scroll tilemap threshold (A4+0x18 - A4+0x1A >= 0x40); early rts when below threshold. */
static int sGl_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au)); /* 0x01310A..0x01310E */

    r->d[0] = set_word(r->d[0], (uint16_t)diff);
    if (diff < 0x40) {                                          /* 0x013112..0x013116 cmpi.w #$40 ; bge */
        r->a[7] += 4u;                                          /* 0x013118 rts */
        return 0;
    }
    return -1;                                                  /* 0x01311A (no capture reaches it yet, not counted) */
}

int Gl_018DF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t v = (int32_t)rd32(m, a5 - 0x2954u);

    push_long(m, r, (uint32_t)v);                               /* 0x018DF4 move.l -$2954(a5), -(a7) */
    if (v > 0xC0) {                                             /* 0x018DF8..0x018E00 cmpi.l #$c0 ; ble (0x018E02 no capture reaches it yet, not counted) */
        uint32_t d0 = (uint32_t)(((v - 0xC0) >> 3) + 0xC0);
        r->d[0] = d0;
        wr32(m, a5 - 0x2954u, d0);
    }
    push_long(m, r, 0x00018E1Eu);                               /* 0x018E18 jsr $12b24.l */
    if (sGl_012B24(m, r) < 0) return -1;
    push_long(m, r, 0x00018E24u);                               /* 0x018E1E jsr $1310a.l */
    if (sGl_01310A(m, r) < 0) return -1;
    wr32(m, a5 - 0x2954u, rd32(m, r->a[7]));                    /* 0x018E24 move.l (a7)+, -$2954(a5) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x018E28 rts */
    return 0;
}
