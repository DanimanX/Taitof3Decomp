/* ROM 0x0B1E40: process popped bubbles (bit 5 of byte 0) in grid A4: spawn pop/score effects, add chain score, send vs attack if applicable, and clear slots. */
#include "pb_auto.h"

/* ROM 0x0B4752: add 4-byte big-endian BCD value at (A2) into player score at A0+0x78, saturating at 0x99999999. */
static int sub_0B4752(const f3mem_t *m, f3regs_t *r, uint8_t x_in)
{
    uint32_t a1 = r->a[0] + 0x7Cu;                      /* 0x0B4752..0x0B4754 */
    uint32_t a2 = r->a[2] + 4u;                         /* 0x0B475A */
    uint8_t x = x_in;
    int i;

    for (i = 0; i < 4; i++) {                           /* 0x0B4760..0x0B4766 abcd.b -(a2), -(a1) */
        uint8_t src, dst;
        uint16_t lo, res;

        a2 -= 1u;
        a1 -= 1u;
        src = rd8(m, a2);
        dst = rd8(m, a1);
        lo = (uint16_t)((dst & 0x0Fu) + (src & 0x0Fu) + x);
        res = (uint16_t)dst + (uint16_t)src + x;
        if (lo > 9u) {
            res += 6u;
        }
        if (res > 0x99u) {
            res += 0x60u;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, a1, (uint8_t)res);
    }
    r->a[1] = a1;
    r->a[2] = a2;
    if (x != 0u) {                                      /* 0x0B4768 bcc.b $b4772 */
        wr32(m, r->a[0] + 0x78u, 0x99999999u);          /* 0x0B476A move.l #$99999999, $78(a0) */
    }
    r->a[7] += 4u;                                      /* 0x0B4772 rts */
    return 0;
}

/* 0x0B4F60 (no capture reaches it yet, not counted): compute (d1,d2) velocity vector from (d1,d2) to (d3,d4) with speed d0.w. */
static int sub_0B4F60(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t dx, dy;

    if (d3w < d1w) {                                    /* 0x0B4F60..0x0B4F62 */
        d1w = (uint16_t)(d1w - d3w);
        wr16(m, 0x0041F880u, d1w);
        wr8(m, 0x0041F888u, 1u);
    } else {
        d3w = (uint16_t)(d3w - d1w);
        wr16(m, 0x0041F880u, d3w);
        wr8(m, 0x0041F888u, 0u);
    }
    if (d4w < d2w) {                                    /* 0x0B4F86..0x0B4F88 */
        d2w = (uint16_t)(d2w - d4w);
        wr16(m, 0x0041F882u, d2w);
        wr8(m, 0x0041F889u, 1u);
    } else {
        d4w = (uint16_t)(d4w - d2w);
        wr16(m, 0x0041F882u, d4w);
        wr8(m, 0x0041F889u, 0u);
    }

    wr16(m, 0x0041F884u, 0u);                           /* 0x0B4FAC */
    wr16(m, 0x0041F886u, 0u);                           /* 0x0B4FB2 */
    dx = rd16(m, 0x0041F880u);                          /* 0x0B4FB8 */
    dy = rd16(m, 0x0041F882u);                          /* 0x0B4FBE */
    d1w = dx;
    d2w = dy;

    if (d2w < d1w) {                                    /* 0x0B4FC4..0x0B4FC6 */
        for (;;) {
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0B4FC8..0x0B4FCC */
            if (d0w == 0xFFFFu) {
                break;
            }
            wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u));
            d1w = (uint16_t)(d1w - dy - dy);            /* 0x0B4FD6..0x0B4FDC */
            if ((int16_t)d1w < 0) {                     /* 0x0B4FE2 bpl $b4fc8 */
                wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u));
                d1w = (uint16_t)(d1w + dx + dx);        /* 0x0B4FEC..0x0B4FF2 */
            }
        }
    } else {
        for (;;) {
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0B4FFA..0x0B4FFE */
            if (d0w == 0xFFFFu) {
                break;
            }
            wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u));
            d2w = (uint16_t)(d2w - dx - dx);            /* 0x0B5008..0x0B500E */
            if ((int16_t)d2w < 0) {                     /* 0x0B5014 bpl $b4ffa */
                wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u));
                d2w = (uint16_t)(d2w + dy + dy);        /* 0x0B501E..0x0B5024 */
            }
        }
    }

    {
        uint8_t vx = rd8(m, 0x0041F885u);
        uint8_t vy = rd8(m, 0x0041F887u);
        if (rd8(m, 0x0041F888u) != 0u) {
            vx |= 0x80u;
        }
        if (rd8(m, 0x0041F889u) != 0u) {
            vy |= 0x80u;
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | vx;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | vy;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
    }
    r->a[7] += 4u;                                      /* 0x0B5060 rts */
    return 0;
}

/* ROM 0x0B2166: allocate a free falling-bubble slot A2 from *0x41F768 and initialize it from A1 with type D4.b. */
static int sub_0B2166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                 /* 0x0B2166 */

    wr8(m, a2 + 0u, 0x80u);                             /* 0x0B216C */
    wr8(m, a2 + 1u, 0u);                                /* 0x0B2170 */
    wr8(m, a2 + 2u, (uint8_t)r->d[4]);                  /* 0x0B2174 */
    wr8(m, a2 + 3u, 0u);                                /* 0x0B2178 */
    wr32(m, a2 + 4u, 0u);                               /* 0x0B217C */
    wr32(m, a2 + 8u, 0u);                               /* 0x0B2180 */
    wr8(m, a2 + 6u, 0u);                                /* 0x0B2184 */
    wr8(m, a2 + 7u, 0u);                                /* 0x0B2188 */
    wr16(m, a2 + 0x0Cu, rd16(m, a1 + 0x0Cu));           /* 0x0B218C */
    wr16(m, a2 + 0x0Eu, rd16(m, a1 + 0x0Eu));           /* 0x0B2192 */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B2198 */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B219C */

    r->a[2] = a2;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

/* ROM 0x0B21A2 (partial: 0x0B4F60 path not reached): in versus mode (0x41F76C != 1 && 0x41F772 == 2), spawn attack star toward opponent. */
static int sub_0B21A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;

    if (rd16(m, 0x0041F76Cu) == 1u || rd16(m, 0x0041F772u) != 2u) { /* 0x0B21A2..0x0B21B6 */
        r->a[7] += 4u;                                  /* 0x0B2232 rts */
        return 0;
    }

    a2 = rd32(m, 0x0041F768u);                          /* 0x0B21BA */
    r->a[2] = a2;
    wr8(m, a2 + 0u, 0x80u);                             /* 0x0B21C0 */
    wr8(m, a2 + 1u, 0u);                                /* 0x0B21C4 */
    wr8(m, a2 + 2u, 0x3Au);                             /* 0x0B21C8 */
    wr8(m, a2 + 3u, 0u);                                /* 0x0B21CE */
    wr32(m, a2 + 4u, 0u);                               /* 0x0B21D2 */
    wr32(m, a2 + 8u, 0u);                               /* 0x0B21D6 */
    wr16(m, a2 + 0x0Cu, rd16(m, a1 + 0x0Cu));           /* 0x0B21DA */
    wr16(m, a2 + 0x0Eu, rd16(m, a1 + 0x0Eu));           /* 0x0B21E0 */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B21E6 */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B21EA */
    wr8(m, a2 + 4u, 0x89u);                             /* 0x0B21EE */

    r->a[7] -= 20u;                                     /* 0x0B21F4 movem.l d0-d4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);

    r->d[3] = set_word(r->d[3], ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0000u : 0x0080u); /* 0x0B21F8..0x0B2208 */
    r->d[4] = set_word(r->d[4], 0x0098u);               /* 0x0B220C */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));   /* 0x0B2210 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x0Eu));   /* 0x0B2214 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x70u;          /* 0x0B2218 */
    push_long(m, r, 0x000B2222u);                       /* 0x0B221C jsr $b4f60 */
    sub_0B4F60(m, r);
    wr8(m, a2 + 8u, (uint8_t)r->d[1]);                  /* 0x0B2222 */
    wr8(m, a2 + 0x0Au, (uint8_t)r->d[2]);               /* 0x0B2226 */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B222A movem.l (a7)+, d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

/* ROM 0x0B206C: queue cleared/popped bubble slot A1 into list at *0x41F768 and clear slot. */
static int sub_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                 /* 0x0B2070 */
    uint8_t b0;

    push_long(m, r, r->d[4]);                           /* 0x0B206C movem.l d4, -(a7) */
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));                 /* 0x0B2076 */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));                 /* 0x0B2078 */
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));                 /* 0x0B207E */
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));               /* 0x0B2084 */
    wr8(m, a2 + 6u, 0u);                                /* 0x0B208A */
    wr8(m, a2 + 7u, 0u);                                /* 0x0B208E */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B2092 */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B2096 */

    b0 = rd8(m, a1);
    if ((b0 & 0x10u) != 0u) {                           /* 0x0B209A..0x0B209E */
        if (rd8(m, a1 + 2u) < 9u) {                     /* 0x0B20A0..0x0B20A6 */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));           /* 0x0B20A8 */
            wr8(m, a2 + 8u, 0u);                        /* 0x0B20AE */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {                 /* 0x0B20B2..0x0B20B8 */
            uint8_t b5 = rd8(m, a1 + 5u);
            if (b5 == 0u) {                             /* 0x0B20BA..0x0B20BE */
                wr8(m, a1 + 2u, 0xFFu);                 /* 0x0B2104 */
            } else {
                uint8_t d4 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                int branch_ee = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? ((b5 & 1u) == 0u) : ((b5 & 1u) != 0u);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
                if (!branch_ee) {
                    wr8(m, a1 + 2u, (rd8(m, a1 + 4u) == d4) ? 0xFFu : 0u);
                } else {
                    wr8(m, a1 + 2u, (rd8(m, a1 + 4u) == 0u || rd8(m, a1 + 4u) == d4) ? 0xFFu : 0u);
                }
            }
        } else {
            wr8(m, a1 + 2u, 0u);                        /* 0x0B210C */
        }
    } else {
        wr8(m, a1 + 2u, 0u);                            /* 0x0B210C */
    }

    if ((b0 & 0x10u) != 0u) {                           /* 0x0B2112..0x0B2144 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u));
    } else if ((b0 & 0x20u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u));
    } else if ((b0 & 0x08u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u));
    }

    wr8(m, a1 + 0u, 0u);                                /* 0x0B2144 */
    wr8(m, a1 + 1u, 0u);                                /* 0x0B2146 */
    wr8(m, a1 + 2u, 0u);                                /* 0x0B214A */

    r->d[4] = rd32(m, r->a[7]);                         /* 0x0B214E movem.l (a7)+, d4 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

int Pb_0B1E40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                              /* 0x0B1E40 movea.l a4, a1 */
    uint16_t d0w = rd16(m, 0x0041F788u);                /* 0x0B1E42 move.w $41f788.l, d0 */

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        r->a[7] -= 8u;                                  /* 0x0B1E48 movem.l d0/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a1);

        if ((rd8(m, a1) & 0x80u) != 0u                  /* 0x0B1E4C..0x0B1E50 */
            && (rd8(m, a1) & 0x20u) != 0u) {            /* 0x0B1E54..0x0B1E58 */
            uint8_t d4b = (uint8_t)(rd8(m, r->a[0] + 0x1Eu) + 0x48u); /* 0x0B1E5C..0x0B1E60 */
            if (d4b >= 0x4Cu) {                         /* 0x0B1E64..0x0B1E6C */
                d4b = 0x4Cu;
            }
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            push_long(m, r, 0x000B1E74u);               /* 0x0B1E70 bsr.w $b2166 */
            sub_0B2166(m, r);
            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x10u)); /* 0x0B1E74 */

            r->a[7] -= 16u;                             /* 0x0B1E7C movem.l d0/a0-a2, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);
            wr32(m, r->a[7] + 8u, a1);
            wr32(m, r->a[7] + 12u, r->a[2]);

            {
                uint32_t pa0 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x00413510u : 0x00413410u; /* 0x0B1E80..0x0B1E90 */
                uint32_t pa2 = pa0 + 0x7Cu;             /* 0x0B1E96..0x0B1E98 */
                uint8_t orig = rd8(m, pa0 + 0x1Eu);     /* 0x0B1E9E..0x0B1EA0 */
                uint8_t sc = (uint8_t)(orig + 1u);      /* 0x0B1EA4 addi.b #1, d0 */
                uint8_t x_in = (orig == 0xFFu) ? 1u : 0u;
                if (sc >= 5u) {                         /* 0x0B1EA8..0x0B1EAE */
                    sc = 5u;
                }
                r->a[0] = pa0;
                r->a[2] = pa2;
                r->d[0] = sc;
                wr32(m, pa2, (uint32_t)sc);             /* 0x0B1EB2 move.l d0, (a2) */
                push_long(m, r, 0x000B1EBAu);           /* 0x0B1EB4 jsr $b4752 */
                sub_0B4752(m, r, x_in);
            }

            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B1EBA movem.l (a7)+, d0/a0-a2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            a1 = rd32(m, r->a[7] + 8u);
            r->a[2] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            r->a[1] = a1;

            d4b = rd8(m, a1 + 2u);                      /* 0x0B1EBE */
            if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0B1EC2..0x0B1ED4 */
                d4b = (uint8_t)(d4b + 0x3Fu);           /* 0x0B1ED6 */
            } else {
                d4b = (uint8_t)(d4b + 0x30u);           /* 0x0B1EDC */
            }
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            push_long(m, r, 0x000B1EE4u);               /* 0x0B1EE0 bsr.w $b2166 */
            sub_0B2166(m, r);
            push_long(m, r, 0x000B1EE8u);               /* 0x0B1EE4 bsr.w $b21a2 */
            sub_0B21A2(m, r);
            push_long(m, r, 0x000B1EECu);               /* 0x0B1EE8 bsr.w $b206c */
            sub_0B206C(m, r);

            if ((rd8(m, 0x0041F841u) & 0x08u) == 0u) {  /* 0x0B1EEC..0x0B1EF4 */
                wr16(m, r->a[0] + 0x3Au, (uint16_t)(rd16(m, r->a[0] + 0x3Au) + 1u)); /* 0x0B1EF6 */
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B1EFA movem.l (a7)+, d0/a1 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 += 0x10u;                                    /* 0x0B1EFE adda.l #$10, a1 */
        r->a[1] = a1;
        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);       /* 0x0B1F04 dbra d0, $b1e48 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                      /* 0x0B1F08 rts */
    return 0;
}
