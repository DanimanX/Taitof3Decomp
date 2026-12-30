/* partial 0x0ABDAE: Draw ceiling bar and full 15-row playfield bubble grid. */
#include "pb_auto.h"

/* ROM 0x0AE008: Add playfield scroll offset and submit sprite via 0x002A70. */
static int pb_0AE008(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                 /* 0x0AE008 movem.l d0-d3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    uint16_t d0 = (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, 0x0041F784u));
    r->d[0] = set_word(r->d[0], d0);
    uint16_t d1 = (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, 0x0041F786u));
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu));
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFE2: Clear flip flag D3.b and submit sprite via 0x0AE008. */
static int pb_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                       /* 0x0ADFE2 movem.l d3, -(a7) */
    r->d[3] &= 0xFFFFFF00u;                         /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                   /* 0x0ADFE8 bsr.b $ae008 */
    if (pb_0AE008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFEA movem.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ADFEE rts */
    return 0;
}

/* ROM 0x0AE0BE: Fetch static sprite pointer A1 and palette D2 from table 0x0C80DC. */
static int pb_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int16_t d2w = (int16_t)(r->d[2] & 0xFFFFu);
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)d2w * 4)); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2 = rd16(m, a1);                      /* 0x0AE0C8 move.w (a1), d2 */
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE0CA */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x108u); /* 0x0AE0D0..0x0AE0DA */
        r->d[2] = d2;
    }
    a1 += 4u;                                       /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                          /* 0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

static int pb_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0AE0E8 (no capture reaches it yet, not counted) */
    uint32_t a0 = r->a[0];
    r->a[7] -= 8u;                                  /* 0x0AE0E8 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));     /* 0x0AE0EC bclr.b #$2, (a0) */
    int16_t d2w = (int16_t)(r->d[2] & 0xFFFFu);
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)d2w * 4)); /* 0x0AE0F0..0x0AE0F6 */
    uint16_t d2 = rd16(m, a1);                      /* 0x0AE0FA */
    a1 += 2u;
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE0FC */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x108u);
        r->d[2] = d2;
    }
    uint8_t d0b = rd8(m, a1);                       /* 0x0AE110 move.b (a1)+, d0 */
    a1 += 1u;
    if (d0b == 0u) {                                /* 0x0AE112 (no capture reaches it yet, not counted) */
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[1] = a1;
    } else {
        uint8_t d1b = rd8(m, a1);                   /* 0x0AE114 move.b (a1)+, d1 */
        a1 += 1u;
        if (d1b != 0u && d1b > rd8(m, a0 + 7u)) {   /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        } else {
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE128 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {               /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE13A */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE13E */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE142 */
        }
        uint32_t idx = (uint32_t)rd8(m, a0 + 6u);   /* 0x0AE146..0x0AE148 */
        r->a[1] = rd32(m, a1 + idx * 4u);           /* 0x0AE14C */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE156 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0AC19E: Compute ceiling segment screen coordinates (D0, D1) with shake offset. */
static int pb_0AC19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a0 + 0x0Cu)); /* 0x0AC19E */
    uint16_t d1 = (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, a0 + 0x0Eu)); /* 0x0AC1A2 */

    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0AC1A6 */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {  /* 0x0AC1B0 */
            d0 = (uint16_t)(d0 - rd16(m, 0x0041F7B4u)); /* 0x0AC1BA */
        } else {
            d0 = (uint16_t)(d0 + rd16(m, 0x0041F7B4u)); /* 0x0AC1C2 */
        }
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                  /* 0x0AC1C8 rts */
    return 0;
}

/* ROM 0x0AC052: Draw top ceiling bar sprites across columns. */
static int pb_0AC052(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;                                 /* 0x0AC052 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0AC056 */
    r->a[0] = r->a[4];                              /* 0x0AC05E movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F788u)); /* 0x0AC060 */

    for (;;) {
        uint32_t a0 = r->a[0];
        r->a[7] -= 8u;                              /* 0x0AC066 movem.l d0/a0, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);

        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) == 0x20u) { /* 0x0AC06A..0x0AC078 */
            uint16_t f6e = rd16(m, 0x0041F76Eu);
            if (f6e == 0u || f6e == 1u || rd8(m, a0 + 5u) != 0u) { /* 0x0AC07C..0x0AC094 */
                if (rd16(m, 0x0041F772u) >= 6u &&
                    (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                    (uint8_t)(rd16(m, 0x0041F7BAu) & 0xFFu) >= rd8(m, a0 + 3u)) {
                    return -1;                      /* 0x0AC0B8..0x0AC0DA (no capture reaches it yet) */
                }
                r->a[1] = 0x0001F6A6u;              /* 0x0AC0DE */
                uint16_t d2;
                for (;;) {                          /* 0x0AC0E4..0x0AC10E */
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                    d2 = (uint16_t)(rd8(m, a0 + 6u) >> 1);
                    uint32_t tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu;
                    r->a[2] = tbl;
                    d2 = rd16(m, tbl + (uint32_t)d2 * 2u);
                    if ((int16_t)d2 >= 0) break;
                    wr8(m, a0 + 6u, 0u);
                }
                r->d[2] = d2;
                r->d[0] &= 0xFFFF0000u;             /* 0x0AC110 clr.w d0 */
                r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC112 move.w #$fff8, d1 */
                push_long(m, r, 0x000AC11Au);       /* 0x0AC116 bsr.w $ac19e */
                if (pb_0AC19E(m, r) < 0) return -1;
                push_long(m, r, 0x000AC120u);       /* 0x0AC11A jsr $adfe2.l */
                if (pb_0ADFE2(m, r) < 0) return -1;

                uint32_t tbl182 = 0x000AC182u;      /* 0x0AC120 */
                uint16_t idx = 0u;                  /* 0x0AC126 clr.w d0 */
                if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0AC128..0x0AC13C */
                    idx = (uint16_t)((rd16(m, 0x0041F782u) & 3u) + 1u);
                }
                r->a[1] = rd32(m, tbl182 + (uint32_t)idx * 4u); /* 0x0AC14C */
                uint16_t d2_pal = (rd8(m, a0 + 5u) != 0u) ? 0x017Fu : 0x01C0u; /* 0x0AC150..0x0AC15A */
                r->d[2] = set_word(r->d[2], d2_pal);
                r->d[0] &= 0xFFFF0000u;             /* 0x0AC15E clr.w d0 */
                r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC160 move.w #$fff8, d1 */
                push_long(m, r, 0x000AC168u);       /* 0x0AC164 bsr.w $ac19e */
                if (pb_0AC19E(m, r) < 0) return -1;
                push_long(m, r, 0x000AC16Eu);       /* 0x0AC168 jsr $adfe2.l */
                if (pb_0ADFE2(m, r) < 0) return -1;
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0AC16E movem.l (a7)+, d0/a0 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[0] += 0x10u;                           /* 0x0AC172 adda.l #$10, a0 */
        uint16_t cnt = (uint16_t)(r->d[0] & 0xFFFFu);
        r->d[0] = set_word(r->d[0], (uint16_t)(cnt - 1u));
        if (cnt == 0u) break;                       /* 0x0AC178 dbra d0, $ac066 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC17C movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AC180 rts */
    return 0;
}

/* ROM 0x0AC014: Flush accumulated bubble sprite run via 0x002C9C. */
static int pb_0AC014(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                       /* 0x0AC014 movem.l a0, -(a7) */
    uint16_t d1 = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);

    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0AC018 */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {  /* 0x0AC022 */
            d1 = (uint16_t)(d1 - rd16(m, 0x0041F7B4u)); /* 0x0AC02C */
        } else {
            d1 = (uint16_t)(d1 + rd16(m, 0x0041F7B4u)); /* 0x0AC034 */
        }
    }
    d1 = (uint16_t)(d1 + rd16(m, 0x0041F784u));     /* 0x0AC03A */
    d2 = (uint16_t)(d2 + rd16(m, 0x0041F786u));     /* 0x0AC040 */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);

    push_long(m, r, 0x000AC04Cu);                   /* 0x0AC046 jsr $2c9c.l */
    if (Pb_002C9C(m, r) < 0) return -1;

    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AC04C movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AC050 rts */
    return 0;
}

/* ROM 0x0AC20C: Select bubble sprite A1 and palette D1 for a playfield cell. */
static int pb_0AC20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AC20C..0x0AC214 (no capture reaches it yet) */
        return -1;
    }

    push_long(m, r, r->d[0]);                       /* 0x0AC218 movem.l d0, -(a7) */
    uint32_t d2;
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0AC21C..0x0AC224 */
        if ((rd8(m, a0 + 1u) & 0x20u) != 0u) {      /* 0x0AC228 */
            d2 = (uint32_t)rd8(m, a0 + 2u);
            if ((uint8_t)d2 < 9u) {                 /* 0x0AC236 */
                d2 = (uint32_t)(uint16_t)(d2 - 1u + 0x98u);
                r->d[2] = d2;
                push_long(m, r, 0x000AC24Au);       /* 0x0AC244 jsr $ae0e8.l */
                if (pb_0AE0E8(m, r) < 0) return -1;
                if ((rd8(m, a0) & 0x04u) != 0u) {   /* 0x0AC24A */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x20u));
                    wr8(m, a0 + 6u, 0u);
                    wr8(m, a0 + 7u, 0u);
                    goto after_anim;
                }
                goto check_0ac2d4;
            }
            goto branch_0ac2a8;
        }
        d2 = (uint32_t)rd8(m, a0 + 2u);             /* 0x0AC260..0x0AC266 */
        if ((uint8_t)d2 >= 9u) goto branch_0ac2a8;
        d2 = (uint32_t)(uint16_t)(d2 + 0x8Fu);      /* 0x0AC26C */
        r->d[2] = d2;
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {      /* 0x0AC270 */
            push_long(m, r, 0x000AC27Eu);           /* 0x0AC278 jsr $ae0e8.l */
            if (pb_0AE0E8(m, r) < 0) return -1;
            if ((rd8(m, a0) & 0x04u) != 0u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
            }
        } else {
            push_long(m, r, 0x000AC292u);           /* 0x0AC28C jsr $ae0be.l */
            if (pb_0AE0BE(m, r) < 0) return -1;
        }
        goto check_0ac2d4;
    }

branch_0ac2a8:
    d2 = (uint32_t)rd8(m, a0 + 2u);                 /* 0x0AC2A8..0x0AC2AA */
    if ((uint8_t)d2 < 9u) {                         /* 0x0AC2AE */
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 - 1u); /* 0x0AC2CA subi.b #$1, d2 */
    } else if ((uint8_t)d2 < 0x25u) {               /* 0x0AC2B4 */
        d2 = (uint32_t)(uint16_t)(d2 - 0x18u);      /* 0x0AC2C4 subi.w #$18, d2 */
    } else {
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 - 0x25u + 0xD8u); /* 0x0AC2BA..0x0AC2BE */
    }
    r->d[2] = d2;
    push_long(m, r, 0x000AC2D4u);                   /* 0x0AC2CE jsr $ae0e8.l */
    if (pb_0AE0E8(m, r) < 0) return -1;
    goto check_0ac2d4;

after_anim:
    d2 = (uint32_t)rd8(m, a0 + 2u);
    if ((uint8_t)d2 >= 9u) goto branch_0ac2a8;
    d2 = (uint32_t)(uint16_t)(d2 + 0x8Fu);
    r->d[2] = d2;
    if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {
        push_long(m, r, 0x000AC27Eu);
        if (pb_0AE0E8(m, r) < 0) return -1;
        if ((rd8(m, a0) & 0x04u) != 0u) {
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
        }
    } else {
        push_long(m, r, 0x000AC292u);
        if (pb_0AE0BE(m, r) < 0) return -1;
    }

check_0ac2d4:;
    uint8_t b2 = rd8(m, a0 + 2u);                   /* 0x0AC2D4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 < 9u || b2 < 0x30u) {                    /* 0x0AC2D8..0x0AC2E2 */
        if ((rd8(m, a0 + 1u) & 0x01u) != 0u && (rd8(m, 0x0041F84Cu) & 0x02u) != 0u) {
            r->d[2] = set_word(r->d[2], 0x014Fu);   /* 0x0AC2F6 */
        }
        if (rd16(m, 0x0041F772u) >= 6u) {           /* 0x0AC2FA */
            uint16_t fba = rd16(m, 0x0041F7BAu);
            r->d[0] = set_word(r->d[0], fba);
            if ((uint8_t)(fba & 0xFFu) >= rd8(m, a0 + 3u)) { /* 0x0AC30A */
                return -1;                          /* 0x0AC310 bsr.w $ac320 */
            }
        }
    }

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[2] & 0x00FFu)); /* 0x0AC314..0x0AC316 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0AC31A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AC31E rts */
    return 0;
}

int Pb_0ABDAE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;                                 /* 0x0ABDAE movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000ABDB6u);                   /* 0x0ABDB2 bsr.w $ac052 */
    if (pb_0AC052(m, r) < 0) return -1;

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ABDB6 */
    r->a[0] = r->a[4];                              /* 0x0ABDBE movea.l a4, a0 */
    r->d[2] = set_word(r->d[2], 0x000Eu);           /* 0x0ABDC0 move.w #$e, d2 */

    for (;;) {
        push_long(m, r, r->d[2]);                   /* 0x0ABDC4 movem.l d2, -(a7) */
        uint32_t d3 = (uint32_t)rd8(m, 0x0041F828u); /* 0x0ABDC8..0x0ABDCA */
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x0ABDD0 */
            r->d[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            break;
        }
        d3 = (uint32_t)(uint16_t)(d3 - 1u);         /* 0x0ABDDC subi.w #$1, d3 */
        r->d[3] = d3;
        r->d[0] &= 0xFFFF0000u;                     /* 0x0ABDE0 clr.w d0 */

        for (;;) {
            uint32_t a0 = r->a[0];
            r->a[7] -= 8u;                          /* 0x0ABDE2 movem.l d3/a0, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[3]);
            wr32(m, r->a[7] + 4u, r->a[0]);

            int do_0abfa2 = 0;
            int do_0abf7a = 0;
            if ((rd8(m, a0) & 0x80u) == 0u) {       /* 0x0ABDE6 */
                do_0abf7a = 1;
            } else {
                if (rd16(m, 0x0041F76Cu) != 1u && rd16(m, 0x0041F772u) == 1u) { /* 0x0ABDEE..0x0ABE02 */
                    return -1;                      /* 0x0ABE06 (no capture reaches it yet) */
                }
                uint8_t b2 = rd8(m, a0 + 2u);
                if (b2 == 0u || b2 == 0xFFu || b2 == 0x20u) { /* 0x0ABEE6..0x0ABF00 */
                    do_0abf7a = 1;
                } else if (rd16(m, 0x0041F772u) >= 6u &&
                           (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                           (uint8_t)(rd16(m, 0x0041F7BAu) & 0xFFu) >= rd8(m, a0 + 3u)) {
                    return -1;                      /* 0x0ABF2A..0x0ABF74 (no capture reaches it yet) */
                } else {
                    do_0abfa2 = 1;
                }
            }

            if (do_0abf7a) {                        /* 0x0ABF7A */
                uint16_t f6e = rd16(m, 0x0041F76Eu);
                if ((f6e == 0u || f6e == 1u || rd8(m, a0 + 5u) != 0u) &&
                    (r->d[0] & 0xFFFFu) != 0u) {    /* 0x0ABF94 */
                    push_long(m, r, 0x000ABF9Cu);   /* 0x0ABF98 bsr.w $ac014 */
                    if (pb_0AC014(m, r) < 0) return -1;
                    r->d[0] &= 0xFFFF0000u;         /* 0x0ABF9C clr.w d0 */
                }
            } else if (do_0abfa2) {                 /* 0x0ABFA2 */
                uint16_t f6e = rd16(m, 0x0041F76Eu);
                if (f6e == 0u || f6e == 1u || rd8(m, a0 + 5u) != 0u) {
                    if ((r->d[0] & 0xFFFFu) == 0u) { /* 0x0ABFBC */
                        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Cu));
                        r->d[2] = set_word(r->d[2], rd16(m, a0 + 0x0Eu));
                    }
                    r->a[7] -= 8u;                  /* 0x0ABFC8 movem.l d1-d2, -(a7) */
                    wr32(m, r->a[7] + 0u, r->d[1]);
                    wr32(m, r->a[7] + 4u, r->d[2]);
                    push_long(m, r, 0x000ABFD0u);   /* 0x0ABFCC bsr.w $ac20c */
                    if (pb_0AC20C(m, r) < 0) return -1;

                    push_long(m, r, r->a[0]);       /* 0x0ABFD0 movem.l a0, -(a7) */
                    r->a[0] = r->a[1];              /* 0x0ABFD4 movea.l a1, a0 */
                    push_long(m, r, r->d[0]);       /* 0x0ABFD6 movem.l d0, -(a7) */
                    push_long(m, r, 0x000ABFE0u);   /* 0x0ABFDA jsr $2c7e.l */
                    if (Pb_002C7E(m, r) < 0) return -1;
                    r->d[0] = rd32(m, r->a[7]);     /* 0x0ABFE0 movem.l (a7)+, d0 */
                    r->a[7] += 4u;
                    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0ABFE4 */
                    r->a[0] = rd32(m, r->a[7]);     /* 0x0ABFE8 movem.l (a7)+, a0 */
                    r->a[7] += 4u;
                    r->d[1] = rd32(m, r->a[7] + 0u); /* 0x0ABFEC movem.l (a7)+, d1-d2 */
                    r->d[2] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                }
            }

            r->d[3] = rd32(m, r->a[7] + 0u);        /* 0x0ABFF0 movem.l (a7)+, d3/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                       /* 0x0ABFF4 adda.l #$10, a0 */
            uint16_t c3 = (uint16_t)(r->d[3] & 0xFFFFu);
            r->d[3] = set_word(r->d[3], (uint16_t)(c3 - 1u));
            if (c3 == 0u) break;                    /* 0x0ABFFA dbra d3, $abde2 */
        }

        if ((r->d[0] & 0xFFFFu) != 0u) {            /* 0x0ABFFE */
            push_long(m, r, 0x000AC006u);           /* 0x0AC002 bsr.w $ac014 */
            if (pb_0AC014(m, r) < 0) return -1;
        }
        r->d[2] = rd32(m, r->a[7]);                 /* 0x0AC006 movem.l (a7)+, d2 */
        r->a[7] += 4u;
        uint16_t c2 = (uint16_t)(r->d[2] & 0xFFFFu);
        r->d[2] = set_word(r->d[2], (uint16_t)(c2 - 1u));
        if (c2 == 0u) break;                        /* 0x0AC00A dbra d2, $abdc4 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC00E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AC012 rts */
    return 0;
}
