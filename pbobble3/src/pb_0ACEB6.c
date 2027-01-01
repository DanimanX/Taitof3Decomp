/* ROM 0x0ACEB6: animate and draw popping/burst bubble effect layer D2.w on object A0. */
#include "pb_auto.h"

/* ROM 0x0AE092: fetch frame pointer A1 (for frame D3.w) and base ID D2.w for animation index D2.w. */
static int sub_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    push_long(m, r, r->d[3]);
    r->d[3] &= 0xFFFFFF00u;
    push_long(m, r, 0x000ADFEAu);

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;

    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0ACEB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = (uint16_t)r->d[2];
    uint16_t d3w;

    if (mode == 1u) {                                   /* 0x0ACEB6, 0x0ACEBA */
        r->d[2] = set_word(r->d[2], 0x0083u);           /* 0x0ACF06 */
        d3w = rd8(m, a0 + 6u);                          /* 0x0ACF0A, 0x0ACF0C */
        if (d3w < 0x0Bu) {                              /* 0x0ACF10, 0x0ACF14 */
            d3w = 0u;                                   /* 0x0ACF24 */
        } else if (d3w >= 0x15u) {                      /* 0x0ACF16, 0x0ACF1A */
            r->d[3] = (uint32_t)d3w;
            goto L_0ACFA8;
        } else {
            d3w = (uint16_t)(d3w - 0x0Bu);              /* 0x0ACF1E, 0x0ACF22 */
        }
        r->d[3] = (uint32_t)d3w;

        push_long(m, r, r->a[1]);                       /* 0x0ACF26 movem.l a1,-(a7) */
        wr8(m, a0 + 0xAu, (uint8_t)(rd8(m, a0 + 0xAu) + 1u)); /* 0x0ACF2A */
        for (;;) {
            uint32_t d4 = (uint32_t)rd8(m, a0 + 0xAu); /* 0x0ACF30, 0x0ACF32 */
            uint32_t tbl;
            uint16_t d4w;

            d4 = set_word(d4, (uint16_t)((uint16_t)d4 >> 1)); /* 0x0ACF36 */
            tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu; /* 0x0ACF38, 0x0ACF3E, 0x0ACF42, 0x0ACF44 */
            d4w = rd16(m, tbl + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2)); /* 0x0ACF4A */
            d4 = set_word(d4, d4w);
            if ((int16_t)d4w >= 0) {                    /* 0x0ACF4E bpl.b $acf56 */
                r->d[4] = d4;
                break;
            }
            wr8(m, a0 + 0xAu, 0u);                      /* 0x0ACF50, 0x0ACF54 */
        }
        r->a[1] = rd32(m, r->a[7]);                     /* 0x0ACF56 movem.l (a7)+,a1 */
        r->a[7] += 4u;

        push_long(m, r, r->d[4]);                       /* 0x0ACF5A movem.l d4,-(a7) */
        push_long(m, r, 0x000ACF64u);                   /* 0x0ACF5E jsr $ae092 */
        sub_0AE092(m, r);
        r->d[2] = rd32(m, r->a[7]);                     /* 0x0ACF64 movem.l (a7)+,d2 */
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 0u);                /* 0x0ACF68 */
        r->d[1] = set_word(r->d[1], 0xFFF8u);           /* 0x0ACF6A, 0x0ACF6E */
    } else if (mode == 2u) {                            /* 0x0ACEBC, 0x0ACEC0 */
        r->d[2] = set_word(r->d[2], 0x0084u);           /* 0x0ACF70 */
        d3w = rd8(m, a0 + 6u);                          /* 0x0ACF74, 0x0ACF76 */
        if (d3w < 0x10u) {                              /* 0x0ACF7A, 0x0ACF7E */
            d3w = 0u;                                   /* 0x0ACF8C */
        } else if (d3w >= 0x18u) {                      /* 0x0ACF80, 0x0ACF84 */
            r->d[3] = (uint32_t)d3w;
            goto L_0ACFA8;
        } else {
            d3w = (uint16_t)(d3w - 0x10u);              /* 0x0ACF86, 0x0ACF8A */
        }
        r->d[3] = (uint32_t)d3w;
        push_long(m, r, 0x000ACF94u);                   /* 0x0ACF8E jsr $ae092 */
        sub_0AE092(m, r);
        r->d[0] = set_word(r->d[0], 0xFFF8u);           /* 0x0ACF94 */
        r->d[1] = set_word(r->d[1], 0xFFF8u);           /* 0x0ACF98 */
    } else {
        uint8_t t7 = (uint8_t)(rd8(m, a0 + 7u) + 1u);   /* 0x0ACEC4 */
        uint8_t t6;

        wr8(m, a0 + 7u, t7);
        if (t7 >= 2u) {                                 /* 0x0ACECA, 0x0ACED0 */
            wr8(m, a0 + 7u, 0u);                        /* 0x0ACED4 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0ACED8 */
        }
        t6 = rd8(m, a0 + 6u);
        if (t6 >= 0x0Cu || (t6 & 0x02u) != 0u) {        /* 0x0ACEDE, 0x0ACEE4, 0x0ACEE8, 0x0ACEEE */
            r->a[7] += 4u;                              /* 0x0ACFA6 rts */
            return 0;
        }
        r->a[1] = 0x0001F6A6u;                          /* 0x0ACEF2 */
        r->d[2] = set_word(r->d[2], 0x0180u);           /* 0x0ACEF8 */
        r->d[0] = set_word(r->d[0], 0u);                /* 0x0ACEFC */
        r->d[1] = set_word(r->d[1], 0xFFF8u);           /* 0x0ACEFE, 0x0ACF02 */
    }

    push_long(m, r, 0x000ACFA0u);                       /* 0x0ACF9C bsr.w $ac19e */
    if (Pb_0AC19E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ACFA6u);                       /* 0x0ACFA0 jsr $adfe2 */
    if (sub_0ADFE2(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                      /* 0x0ACFA6 rts */
    return 0;

L_0ACFA8:
    wr8(m, a0 + 0u, 0u);                                /* 0x0ACFA8 */
    wr8(m, a0 + 1u, 0u);                                /* 0x0ACFAA */
    wr8(m, a0 + 2u, 0u);                                /* 0x0ACFAE */
    r->a[7] += 4u;                                      /* 0x0ACFB4, 0x0ACFA6 rts */
    return 0;
}
