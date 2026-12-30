/* ROM 0x0AF2C4: update and draw character 6 lose-burst/star effect when A0+0x56 == 8 and A0+0x58 >= 0x18. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ADF38: adjust sprite coordinates (D0.w, D1.w) in mode 2 using character offset table 0x0ADF8E. */
static int sub_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w, d2w;
    uint32_t a1, a2;
    uint8_t ch;

    if (rd16(m, 0x0041F76Eu) != 2u) {                  /* 0x0ADF38..0x0ADF40 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 16u;                                     /* 0x0ADF42 movem.l d2-d3/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    ch = rd8(m, a0 + 0x3Fu);
    a2 = 0x000ADF8Eu + (uint32_t)((int16_t)((uint16_t)ch << 3));
    d2w = (uint16_t)(rd16(m, 0x0041F802u) + rd16(m, a2 + 4u));
    a1 = rd32(m, 0x000AF594u + (uint32_t)ch * 4u);
    d2w = (uint16_t)(d2w - rd16(m, a1 + 8u));
    d1w = (uint16_t)(r->d[1] + d2w);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = (uint16_t)(r->d[0] + rd16(m, a2));
    } else {
        d0w = (uint16_t)(r->d[0] + rd16(m, a2 + 2u));
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AE008: draw sprite A1 at (D0.w, D1.w) + playfield screen offsets with attr D2.w / D3.w. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                     /* 0x0AE008 movem.l d0-d3,-(a7) */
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
    return 0;
}

/* ROM 0x0ADFDE: adjust coords via sub_0ADF38 and draw sprite with D3.b=0. */
static int sub_0ADFDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ADFE2u);                       /* 0x0ADFDE bsr.w $adf38 */
    sub_0ADF38(m, r);

    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 movem.l d3,-(a7) */
    r->d[3] &= 0xFFFFFF00u;                             /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                       /* 0x0ADFE8 bsr.b $ae008 */
    if (sub_0AE008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA movem.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE rts */
    return 0;
}

int Pb_0AF2C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d0w, d1w, d3w;
    uint8_t c4, c5;

    r->a[7] -= 24u;                                     /* 0x0AF2C4 movem.l d0-d3/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);

    if (rd8(m, a0 + 0x3Fu) != 6u || rd8(m, a0 + 0x56u) != 8u) { /* 0x0AF2C8..0x0AF2D8 */
        wr8(m, a0 + 0xC4u, 0u);                         /* 0x0AF3BA */
        wr8(m, a0 + 0xC5u, 0u);                         /* 0x0AF3BE */
        goto done;
    }

    if (rd8(m, a0 + 0x58u) < 0x18u) {                   /* 0x0AF2DC..0x0AF2E2 */
        goto done;
    }

    c5 = (uint8_t)(rd8(m, a0 + 0xC5u) + 1u);            /* 0x0AF2E6 */
    wr8(m, a0 + 0xC5u, c5);
    if (c5 >= 6u) {                                     /* 0x0AF2EC..0x0AF2F2 */
        wr8(m, a0 + 0xC5u, 0u);                         /* 0x0AF2F4 */
        c4 = (uint8_t)(rd8(m, a0 + 0xC4u) + 1u);        /* 0x0AF2F8 */
        wr8(m, a0 + 0xC4u, c4);
        if (c4 >= 5u) {                                 /* 0x0AF2FE..0x0AF304 */
            wr8(m, a0 + 0xC4u, 5u);                     /* 0x0AF306 */
            a1 = 0x0041F510u;                           /* 0x0AF30C */
            d0w = 7u;                                   /* 0x0AF312 */
            for (;;) {
                r->d[0] = set_word(r->d[0], d0w);
                push_long(m, r, r->d[0]);               /* 0x0AF316 movem.l d0,-(a7) */
                if (rd8(m, a1) == 0u) {                 /* 0x0AF31A..0x0AF31C */
                    wr8(m, a1, 1u);                     /* 0x0AF31E */
                    push_long(m, r, 0x000AF328u);       /* 0x0AF322 jsr $f1e */
                    sub_000F1E(m, r);
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x3Fu); /* 0x0AF328 */
                    wr8(m, a1 + 3u, (uint8_t)r->d[0]);  /* 0x0AF32C */
                }
                r->d[0] = rd32(m, r->a[7]);             /* 0x0AF330 movem.l (a7)+,d0 */
                r->a[7] += 4u;
                a1 += 8u;                               /* 0x0AF334 */
                d0w = (uint16_t)(r->d[0] - 1u);         /* 0x0AF33A dbra d0,$af316 */
                if (d0w == 0xFFFFu)
                    break;
            }
            r->d[0] = set_word(r->d[0], d0w);
        }
    }

    c4 = rd8(m, a0 + 0xC4u);                            /* 0x0AF344..0x0AF346 */
    a1 = rd32(m, 0x000AF520u + (uint32_t)c4 * 4u);      /* 0x0AF33E..0x0AF34A */
    r->d[2] = set_word(r->d[2], 0x0136u);               /* 0x0AF34E */
    push_long(m, r, a1);                                /* 0x0AF352 movem.l a1,-(a7) */

    {
        uint32_t ch_ptr = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u); /* 0x0AF356..0x0AF362 */
        d1w = rd16(m, ch_ptr + 8u);                     /* 0x0AF366 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF36E..0x0AF376 */
            d0w = rd16(m, ch_ptr + 10u);                /* 0x0AF36A */
        } else {
            d0w = rd16(m, ch_ptr + 12u);                /* 0x0AF378 */
        }
        d0w = (uint16_t)(d0w - 0x0010u);                /* 0x0AF37C */
    }
    a1 = rd32(m, r->a[7]);                              /* 0x0AF380 movem.l (a7)+,a1 */
    r->a[7] += 4u;

    r->d[0] = (uint32_t)d0w;                            /* upper word 0 from moveq #0,d0 at 0AF35C */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    a2 = 0x000AF544u;                                   /* 0x0AF384 */
    d3w = 4u;                                           /* 0x0AF38A */
    for (;;) {
        r->d[3] = set_word(r->d[3], d3w);
        r->a[2] = a2;
        r->a[7] -= 24u;                                 /* 0x0AF38E movem.l d0-d3/a1-a2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->a[1]);
        wr32(m, r->a[7] + 20u, r->a[2]);

        d0w = (uint16_t)(r->d[0] + rd16(m, a2));        /* 0x0AF392 */
        d1w = (uint16_t)(r->d[1] + rd16(m, a2 + 2u));   /* 0x0AF394 */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0AF398..0x0AF3A0 */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0AF3A2 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x000AF3AAu);                   /* 0x0AF3A6 bsr.w $adfde */
        if (sub_0ADFDE(m, r) < 0)
            return -1;

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AF3AA movem.l (a7)+,d0-d3/a1-a2 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->a[1] = rd32(m, r->a[7] + 16u);
        r->a[2] = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;

        a2 += 4u;                                       /* 0x0AF3AE */
        d3w = (uint16_t)(d3w - 1u);                     /* 0x0AF3B4 dbra d3,$af38e */
        if (d3w == 0xFFFFu)
            break;
    }
    r->a[2] = a2;

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AF3C2 movem.l (a7)+,d0-d3/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                      /* 0x0AF3C6 rts */
    return 0;
}
