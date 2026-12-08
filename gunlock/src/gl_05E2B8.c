/* ROM 0x05E2B8: per-frame sight/aim flash timer for an A4 object. Arms the
 * 0x74/0x76 blink flags when the frame counters pass the 0x1B - rate limit,
 * then takes two sight readings (0xAFA4) against the player record selected by
 * 0x3A8EA and steps the aim bytes at A4+0x80 and A4+0x7E towards them with
 * 0x3A982. Returns at 0x05E3EE. */
#include "gl_auto.h"

/* ROM 0x009E5E: A0 = 0x9F76 (cos), D0 = sign-extended word table[D0 & 0xFF]. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009F76u;                            /* 0x009E5E lea */
    r->d[0] = rd16(m, 0x0009F76u + ((r->d[0] & 0xFFu) * 2u)); /* 0x009E62 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x009E6A ext.l */
    r->a[7] += 4u;                                   /* 0x009E6C rts */
}

/* ROM 0x009E4E: A0 = 0x9EF6 (sin), D0 = sign-extended word table[D0 & 0xFF]. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009EF6u;                            /* 0x009E4E lea */
    r->d[0] = rd16(m, 0x0009EF6u + ((r->d[0] & 0xFFu) * 2u)); /* 0x009E52 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x009E5A ext.l */
    r->a[7] += 4u;                                   /* 0x009E5C rts */
}

/* ROM 0x00AFA4: sight/angle byte in the low byte of D0. A0 ends at the slope
 * table 0xB9E0. Four quadrant families (0xAFDC, 0xB1B6, 0xB3CC, 0xB5CA) pick a
 * refinement level from max(|dx|,|dy|) and index the table; the level also
 * leaves 0x10/0x20/0x40 in D1. Over 0x2000 -> D0 = D1 = -1. D2/D3 are left
 * holding the refined quotient. */
static void sGl_0AFA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t tbl = 0x000B9E0u;
    uint32_t d2 = r->d[2], d3 = r->d[3];
    int32_t sd2, sd3;
    uint16_t w2, w3, mag, idx, add;
    unsigned fam, i, k;
    uint8_t b;

    r->a[0] = tbl;                                   /* 0x00AFA4 lea */

    sd3 = (int32_t)(d3 - r->d[1]) >> 8;              /* 0x00AFA8 sub.l/asr.l */
    sd2 = (int32_t)(d2 - r->d[0]) >> 8;              /* 0x00AFAE sub.l/asr.l */

    d3 = (uint32_t)sd3;
    d2 = (uint32_t)sd2;
    if (sd3 >= 0) {                                  /* 0x00AFAC bmi not taken */
        w3 = (uint16_t)d3;
        w2 = (uint16_t)d2;
        if (sd2 < 0) {                               /* 0x00AFB2 bmi 0xB1B6 */
            fam = 1;
            w2 = (uint16_t)-w2;                      /* 0x00B1B6 neg.w d2 */
            d2 = (d2 & 0xFFFF0000u) | w2;
        } else {
            fam = 0;                                 /* 0x00AFB6 bra 0xAFDC */
        }
    } else {
        w3 = (uint16_t)-((uint16_t)d3);              /* 0x00AFB8 neg.w d3 */
        d3 = (d3 & 0xFFFF0000u) | w3;
        w2 = (uint16_t)d2;
        if (sd2 < 0) {                               /* 0x00AFBE bpl not taken */
            fam = 2;                                 /* 0x00AFC2 bra 0xB3CC */
            w2 = (uint16_t)-w2;                      /* 0x00B3CC neg.w d2 */
            d2 = (d2 & 0xFFFF0000u) | w2;
        } else {
            fam = 3;                                 /* 0x00AFBE bpl 0xB5CA */
        }
    }

    mag = (w3 >= w2) ? w3 : w2;                      /* 0x00AFDC cmp.w d2,d3 */
    mag = (uint16_t)(mag + 0x40u);                   /* 0x00AFE6 addi.w */
    if (mag >= 0x2000u) {                            /* 0x00AFEA bcc 0xAFC6 */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x00AFC6 moveq #$ff */
        r->d[1] = 0xFFFFFFFFu;                       /* 0x00AFC8 moveq #$ff */
        r->a[7] += 4u;                               /* 0x00AFCA rts */
        return;
    }
    i = (unsigned)(mag >> 6);                        /* 0x00AFF0 lsr.w #6 */
    k = 0;                                           /* level = bit length */
    while ((1u << k) <= i && k < 8u)
        k++;

    if (k == 0) {                                    /* 0xB0FE / 0xB2DC / ... */
        w3 = (uint16_t)(w3 << 6);                    /* lsl.w #6,d3 */
        d3 = (d3 & 0xFFFF0000u) | w3;
        w2 = (uint16_t)(w2 + w3);                    /* add.w d3,d2 */
        w2 = (uint16_t)(w2 + w2);                    /* add.w d2,d2 */
        d2 = (d2 & 0xFFFF0000u) | w2;
        idx = w2;
    } else {
        add = (uint16_t)(1u << (k - 1u));            /* rounding constant */
        if (k >= 5u)                                 /* moveq #0x10/0x20/0x40 */
            r->d[1] = 1u << (k - 1u);
        w2 = (uint16_t)(w2 + add);                   /* add.w d1,d2 */
        w3 = (uint16_t)(w3 + add);                   /* add.w d1,d3 */
        d2 = (d2 & 0xFFFF0000u) | w2;
        d3 = (d3 & 0xFFFF0000u) | w3;
        w3 = (uint16_t)((uint16_t)(w3 << (7u - k)) & 0xFF80u);
        w2 = (uint16_t)((uint16_t)(w2 >> (k - 1u)) & 0xFFFEu);
        idx = (uint16_t)(w3 + w2);                   /* add.w d3,d2 */
        d2 = (d2 & 0xFFFF0000u) | idx;
        d3 = (d3 & 0xFFFF0000u) | w3;
    }

    r->d[2] = d2;
    r->d[3] = d3;

    b = rd8(m, tbl + idx);                           /* move.b (a0,d2.w),d0 */
    switch (fam) {
    case 1: b = (uint8_t)((0u - b) + 0x80u); break;  /* neg.b d0 ; addi.b #$80 */
    case 2: b = (uint8_t)(b + 0x80u); break;         /* addi.b #$80 */
    case 3: b = (uint8_t)(0u - b); break;            /* neg.b d0 */
    default: break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u | b;
    r->a[7] += 4u;                                   /* rts */
}

/* ROM 0x00B7B6: unsigned sight/distance byte. Same slope table 0xB9E0 as
 * 0xAFA4 but with |dx|,|dy| (no quadrant), and the result comes back in D1 as
 * table_byte << level. Over 0x2000 -> D0 = D1 = -1. */
static void sGl_0B7B6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t tbl = 0x000B9E0u;
    int32_t s2, s3;
    uint32_t d2, d3;
    uint16_t w2, w3, mag, idx, add;
    unsigned i, k;
    uint8_t b;

    r->a[0] = tbl;                                   /* 0x00B7B6 lea */
    s2 = (int32_t)(r->d[2] - r->d[0]) >> 8;          /* 0x00B7BA sub.l/asr.l */
    s3 = (int32_t)(r->d[3] - r->d[1]) >> 8;          /* 0x00B7C2 sub.l/asr.l */
    d2 = (uint32_t)s2;
    d3 = (uint32_t)s3;
    w2 = (uint16_t)d2;
    if (s2 < 0) {                                    /* 0x00B7BE bpl */
        w2 = (uint16_t)-w2;                          /* 0x00B7C0 neg.w d2 */
        d2 = (d2 & 0xFFFF0000u) | w2;
    }
    w3 = (uint16_t)d3;
    if (s3 < 0) {                                    /* 0x00B7C6 bpl */
        w3 = (uint16_t)-w3;                          /* 0x00B7C8 neg.w d3 */
        d3 = (d3 & 0xFFFF0000u) | w3;
    }

    mag = (w3 >= w2) ? w3 : w2;                      /* 0x00B7E2 cmp.w d2,d3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | mag;
    mag = (uint16_t)(mag + 0x40u);                   /* 0x00B7EC addi.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | mag;
    if (mag >= 0x2000u) {                            /* 0x00B7F4 bcc 0xB7CC */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x00B7CC moveq #$ff */
        r->d[1] = 0xFFFFFFFFu;                       /* 0x00B7CE moveq #$ff */
        r->a[7] += 4u;                               /* 0x00B7D0 rts */
        return;
    }
    i = (unsigned)(mag >> 6);                        /* 0x00B7F6 lsr.w #6 */
    k = 0;
    while ((1u << k) <= i && k < 8u)
        k++;

    if (k == 0) {                                    /* 0x00B904 */
        w3 = (uint16_t)(w3 << 6);
        w2 = (uint16_t)(w2 + w3);
        w2 = (uint16_t)(w2 + w2);
        idx = w2;
    } else {                                         /* 0x00B912 .. 0x00B9C4 */
        add = (uint16_t)(1u << (k - 1u));
        if (k >= 5u)
            r->d[1] = 1u << (k - 1u);
        w2 = (uint16_t)(w2 + add);
        w3 = (uint16_t)(w3 + add);
        w3 = (uint16_t)((uint16_t)(w3 << (7u - k)) & 0xFF80u);
        w2 = (uint16_t)((uint16_t)(w2 >> (k - 1u)) & 0xFFFEu);
        idx = (uint16_t)(w3 + w2);
    }
    r->d[2] = (d2 & 0xFFFF0000u) | idx;
    r->d[3] = (d3 & 0xFFFF0000u) | w3;

    b = rd8(m, tbl + 1u + idx);                      /* move.b 1(a0,d2.w),d1 */
    r->d[1] = (uint32_t)b << k;                      /* add.w/lsl.w scaling */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;
    r->a[7] += 4u;                                   /* rts */
}

/* ROM 0x03A8EA: pick the player record for the A4 object. D0/D1 = A4+8/A4+0xC,
 * A1 = the record. With both player flags set the two records are compared by
 * sight distance (0xB7B6) and the nearer one wins. */
static void sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t d4;
    uint16_t d4w;

    r->d[0] = rd32(m, a4 + 0x08u);                   /* 0x03A8EA movem.l */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4 = rd8(m, a5 - 0x34EEu);                       /* 0x03A8F0 move.b */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0 || !(d4 & 2u)) {                     /* 0x03A8F4 / 0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                      /* 0x03A92A lea */
        r->a[7] += 4u;                               /* 0x03A92E rts */
        return;
    }
    if (!(d4 & 1u)) {                                /* 0x03A900 beq 0x3A930 */
        r->a[1] = a5 - 0x33ECu;                      /* 0x03A930 lea */
        r->a[7] += 4u;
        return;
    }

    /* 0x03A902 movem.l d0-d1,-(a7): D0 at the lower address */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);                 /* 0x03A906 movem.l */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                    /* 0x03A90C jsr 0xB7B6 */
    sGl_0B7B6(m, r);
    d4w = (uint16_t)r->d[1];                         /* 0x03A912 move.w d1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x03A914 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                 /* 0x03A918 movem.l */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                    /* 0x03A91E jsr 0xB7B6 */
    sGl_0B7B6(m, r);

    if ((uint16_t)r->d[1] <= d4w) {                  /* 0x03A924 cmp.w/bls */
        r->a[1] = a5 - 0x33ECu;                      /* 0x03A930 lea */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d4w;     /* 0x03A928 move.w d4,d1 */
        r->a[1] = a5 - 0x34ECu;                      /* 0x03A92A lea */
    }
    r->a[7] += 4u;                                   /* 0x03A92E / 0x03A934 rts */
}

int Gl_05E2B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d3;

    wr8(m, a4 + 0x74u, 0u);                          /* 0x05E2B8 sf.b */
    wr8(m, a4 + 0x76u, 0u);                          /* 0x05E2BC sf.b */
    wr16(m, a4 + 0x9Cu, (uint16_t)(rd16(m, a4 + 0x9Cu) + 1u));    /* 0x05E2C0 */
    wr16(m, a4 + 0x28Eu, (uint16_t)(rd16(m, a4 + 0x28Eu) + 1u));  /* 0x05E2C4 */

    d0 = (uint16_t)(0x1Bu - rd16(m, a5 - 0x5CF0u));   /* 0x05E2C8..0x05E2CE */
    if ((int16_t)(uint16_t)(d0 - rd16(m, a4 + 0x28Eu)) < 0) {  /* 0x05E2D4 bpl */
        wr16(m, a4 + 0x28Eu, 0u);                    /* 0x05E2D6 */
        wr16(m, a4 + 0x9Cu, 0u);                     /* 0x05E2DA */
        wr8(m, a4 + 0x74u, 0xFFu);                   /* 0x05E2DE st.b */
    }

    wr16(m, a4 + 0x28Cu, (uint16_t)(rd16(m, a4 + 0x28Cu) + 1u));  /* 0x05E2E2 */
    d0 = (uint16_t)(0x1Bu - rd16(m, a5 - 0x5CF0u));   /* 0x05E2E6..0x05E2EC */
    if ((int16_t)(uint16_t)(d0 - rd16(m, a4 + 0x28Cu)) < 0) {  /* 0x05E2F2 bpl */
        wr16(m, a4 + 0x28Cu, 0u);                    /* 0x05E2F4 */
        wr8(m, a4 + 0x76u, 0xFFu);                   /* 0x05E2F8 st.b */
    }
    /* 0x05E2FC bra.w 0x5E35E */

    push_long(m, r, 0x0005E364u);                    /* 0x05E35E jsr 0x3A8EA */
    sGl_03A8EA(m, r);
    r->d[2] = rd32(m, r->a[1] + 0x08u);              /* 0x05E364 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);              /* 0x05E368 */
    r->d[0] = rd32(m, a4 + 0x08u);                   /* 0x05E36C */
    r->d[1] = rd32(m, a4 + 0x0Cu);                   /* 0x05E370 */
    r->d[0] += 0xFFFFE800u;                          /* 0x05E374 addi.l #-$1800 */
    r->d[1] += 0x00000700u;                          /* 0x05E37A addi.l #$700 */
    push_long(m, r, 0x0005E386u);                    /* 0x05E380 jsr 0xAFA4 */
    sGl_0AFA4(m, r);

    d1 = 0x0220u;                                    /* 0x05E386 move.w #$220 */
    d3 = (uint16_t)(rd16(m, a5 - 0x5CF0u) << 2);     /* 0x05E38A asl.w #2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(d1 + d3);  /* 0x05E390 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);    /* 0x05E392 andi.w #$ff */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);    /* 0x05E396 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x80u);  /* 0x05E398 */
    push_long(m, r, 0x0005E3A2u);                    /* 0x05E39C jsr 0x3A982 */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x80u, (uint16_t)r->d[0]);          /* 0x05E3A2 move.w */

    push_long(m, r, 0x0005E3ACu);                    /* 0x05E3A6 jsr 0x3A8EA */
    sGl_03A8EA(m, r);
    r->d[2] = rd32(m, r->a[1] + 0x08u);              /* 0x05E3AC */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);              /* 0x05E3B0 */
    r->d[0] = rd32(m, a4 + 0x08u);                   /* 0x05E3B4 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                   /* 0x05E3B8 */
    r->d[0] += 0x00001800u;                          /* 0x05E3BC addi.l #$1800 */
    r->d[1] += 0x00000700u;                          /* 0x05E3C2 addi.l #$700 */
    push_long(m, r, 0x0005E3CEu);                    /* 0x05E3C8 jsr 0xAFA4 */
    sGl_0AFA4(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);    /* 0x05E3CE andi.w #$ff */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);    /* 0x05E3D2 */
    d1 = 0x0220u;                                    /* 0x05E3D4 move.w #$220 */
    d3 = (uint16_t)(rd16(m, a5 - 0x5CF0u) << 2);     /* 0x05E3D8 asl.w #2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(d1 + d3);  /* 0x05E3DE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x7Eu);  /* 0x05E3E0 */
    push_long(m, r, 0x0005E3EAu);                    /* 0x05E3E4 jsr 0x3A982 */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x7Eu, (uint16_t)r->d[0]);          /* 0x05E3EA move.w */

    r->a[7] += 4u;                                   /* 0x05E3EE rts */
    return 0;
}
