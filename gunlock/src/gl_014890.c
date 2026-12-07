/* ROM 0x014890: Update stage-4 cloud/haze layer countdown, trigger palette fade (0x002D44) and spawn next task (0x0016AA) */
#include "gl_auto.h"

/* ROM 0x012FCC: Compute scaled shadow/sprite offsets D0 and D1 from layer index D5 and scale factor D2 */
static int sub_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t d5w = (int16_t)(uint16_t)r->d[5];
    int16_t d2w = (int16_t)(uint16_t)r->d[2];
    int16_t tbl = (int16_t)rd16(m, (uint32_t)(0x012FF6 + (int32_t)d5w * 2)); /* 0x012FD0 */
    int32_t d0, d1;

    push_long(m, r, r->d[2]);                       /* 0x012FCC movem.l d2, -(a7) */
    d0 = (int32_t)tbl * (int32_t)d2w;               /* 0x012FD6 muls.w d2, d0 */
    d0 = (int32_t)((uint32_t)d0 << 8);              /* 0x012FD8 asl.l #8, d0 */

    d2w = (int16_t)(d2w & 0x00FE);                  /* 0x012FDA andi.w #$fe, d2 */
    d1 = 0x0071 * (int32_t)d2w;                     /* 0x012FDE..0x012FE2 muls.w d2, d1 */
    d1 = (int32_t)((uint32_t)d1 << 8);              /* 0x012FE4 asl.l #8, d1 */

    if (rd8(m, a5 - 0x5D51u) != 0u) {               /* 0x012FE6..0x012FEA */
        d0 = -d0;                                   /* 0x012FEC neg.l d0 */
        d1 = -d1;                                   /* 0x012FEE neg.l d1 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x012FF4 rts */
    return 0;
}

/* ROM 0x012B24: Update basic scroll layer state (X/Y parallax + scale) and push previous coordinates to hardware registers */
static int sub_012B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);                /* 0x012B24 move.w $4(a4), d5 */
    uint16_t d0w = (uint16_t)(d5w << 2);            /* 0x012B28..0x012B2C */
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4); /* 0x012B2E */
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem, d0s;
    int64_t prod;
    uint32_t d0;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012B34..0x012B36 */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012B3A..0x012B3C */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012B40..0x012B42 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012B46..0x012B48 */
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);                       /* 0x012B4C..0x012B4E */
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;       /* 0x012B52..0x012B56 */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u); /* 0x012B58..0x012B5C */
    wr16(m, a4 + 0x28u, (uint16_t)d6);              /* 0x012B5E */

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);        /* 0x012B62..0x012B64 */
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7)); /* 0x012B6A..0x012B6C */
    d3 = (-d3) >> 8;                                /* 0x012B70..0x012B72 */
    d3 += 0x10000;                                  /* 0x012B74 */
    if (d3 < 0) {                                   /* 0x012B7A bpl */
        d3 = 0;                                     /* 0x012B7C */
    }

    d2 = (uint32_t)(d3 >> 8);                       /* 0x012B7E..0x012B80 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);       /* 0x012B82 andi.w #$ff, d2 */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                /* 0x012B86 */
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80); /* 0x012B8A..0x012B90 */
    wr8(m, a4 + 0x37u, b);                          /* 0x012B94 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012B9Cu);                     /* 0x012B98 jsr $12fcc */
    sub_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);                   /* 0x012B9C */
    wr32(m, a4 + 0x3Cu, r->d[1]);                   /* 0x012BA0 */

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u); /* 0x012BA4..0x012BA8 */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BAC..0x012BB2 */
    prod = (int64_t)diff * (int64_t)s1;             /* 0x012BB4 muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012BB8..0x012BBA */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012BBE divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    d0 = (uint32_t)q + 0x00900000u;                 /* 0x012BC2 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);  /* 0x012BC8 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x012BCC swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)d0);              /* 0x012BCE */

    d0s = (int32_t)(rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u)); /* 0x012BD2..0x012BD6 */
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);             /* 0x012BDA */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BDE..0x012BE4 */
    prod = (int64_t)d0s * (int64_t)s1;              /* 0x012BE6 muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012BEA..0x012BEC */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012BF0 divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + (uint32_t)q); /* 0x012BF4 */
    d0 = ((uint32_t)q >> 16) | ((uint32_t)q << 16); /* 0x012BF8 swap d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x34u, (uint16_t)d0);              /* 0x012BFA */
    wr16(m, a4 + 0x18u, (uint16_t)d0);              /* 0x012BFE */
    r->a[7] = sp + 4u;                              /* 0x012C02 rts */
    return 0;
}

/* ROM 0x0148D0: Fill 224 scanlines of line-scroll (A5-0x5CA8) and line-scale (A5-0x5CB8) from 64-byte table at 0x014916 */
static int sub_0148D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (rd16(m, a5 - 0x7F50u) & 0x003Fu); /* 0x0148D0..0x0148D4 */
    uint32_t d1 = r->d[1];
    uint32_t a0 = 0x014916u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0148D8 */
    uint32_t a1 = 0x014956u;                        /* 0x0148DC */
    uint32_t a2 = rd32(m, a5 - 0x5CA8u);            /* 0x0148E0 */
    uint32_t a3 = rd32(m, a5 - 0x5CB8u);            /* 0x0148E4 */
    uint32_t a6 = 0x0001016Cu;                      /* 0x0148E8 */
    uint32_t d2 = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F31u); /* 0x0148EE */
    uint16_t d7w = 0x00DFu;                         /* 0x0148F2 */

    for (;;) {
        uint8_t b = rd8(m, a0++);                   /* 0x0148F6 move.b (a0)+, d0 */
        uint16_t w = (uint16_t)(((uint16_t)b << 8) | (uint8_t)d2); /* 0x0148FA..0x0148FC */
        d0 = (d0 & 0xFFFF0000u) | w;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)b;      /* 0x0148F8, 0x014900 */
        wr16(m, a2, w);                             /* 0x0148FE */
        a2 += 2u;
        wr16(m, a3, rd16(m, a6 + ((uint32_t)b << 1))); /* 0x014904 */
        a3 += 2u;
        if (a0 >= a1) {                             /* 0x014908..0x01490A cmpa.l a1, a0 ; bcs */
            a0 = 0x014916u;                         /* 0x01490C */
        }
        d7w = (uint16_t)(d7w - 1u);                 /* 0x014910 dbra d7 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[6] = a6;
    r->a[7] = sp + 4u;                              /* 0x014914 rts */
    return 0;
}

int Gl_014890(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t cnt;

    push_long(m, r, 0x014894u);                     /* 0x014890 jsr $12b24 */
    sub_012B24(m, r);

    wr16(m, a5 - 0x7F4Eu, 0u);                      /* 0x014894 clr.w -$7f4e(a5) */

    push_long(m, r, 0x01489Cu);                     /* 0x014898 jsr $148d0 */
    sub_0148D0(m, r);

    if ((rd8(m, a4 + 0x45u) & 1u) != 0u) {          /* 0x01489C..0x0148A2 btst #0, $45(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2004u; /* 0x0148A4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu; /* 0x0148A8 */
        r->d[2] = 1u;                               /* 0x0148AC */
        push_long(m, r, 0x0148B2u);                 /* 0x0148AE jsr $2d44.w */
        Gl_002D44(m, r);
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x44u) - 1u);     /* 0x0148B2 subq.w #1, $44(a4) */
    wr16(m, a4 + 0x44u, cnt);
    if ((cnt & 0x8000u) != 0u) {                    /* 0x0148B6 bmi $148ba */
        /* 0x0148BA (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] = sp + 4u;                              /* 0x0148B8 / 0x0148CE rts */
    return 0;
}
