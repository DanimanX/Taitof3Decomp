/* ROM 0x0AA012: draw phase-specific HUD overlays (READY/stage banners,
 * clear/continue/countdown/ranking-bonus messages) based on 0x41F772. */
#include "pb_auto.h"

/* ROM 0x0A9326: resolve ASCII character D0.b in font D1.b (0..4) to sprite
 * table entry pointer A1 (or fallback 0x017E24). */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    int16_t d1w;
    int16_t d0w;
    uint32_t tbl;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d1w = (int16_t)(int8_t)d1b;                     /* 0x0A932E ext.w d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1w;
    tbl = rd32(m, 0x0A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */
    r->a[1] = tbl;

    if (d1b == 3u) {                                /* 0x0A9338..0x0A933C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A933E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 0x0Au) {                         /* 0x0A9342..0x0A934A */
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;                          /* 0x0A9412 rts */
            return 0;
        }
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A935E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Eu) {                      /* 0x0A937E */
        d0b = 0x25u;                                /* 0x0A9384 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Cu) {                      /* 0x0A938A */
        d0b = 0x24u;                                /* 0x0A9390 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x26u) {                      /* 0x0A9396 */
        d0b = 0x26u;                                /* 0x0A939C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x3Cu) {                      /* 0x0A93A8 */
        if (d1b != 0u) {                            /* 0x0A93AE..0x0A93B0 */
            d0b = 0x27u;                            /* 0x0A93A2 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        }
    } else if (d0b == 0x27u && d1b == 0u) {         /* 0x0A93B4..0x0A93BC */
        d0b = 0x27u;                                /* 0x0A93BE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x22u) {                      /* 0x0A93C4 */
        d0b = 0x27u;                                /* 0x0A93CA */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Du) {                      /* 0x0A93D0 */
        d0b = 0x2Au;                                /* 0x0A93D6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x28u) {                      /* 0x0A93DC */
        d0b = 0x28u;                                /* 0x0A93E2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x29u) {                      /* 0x0A93E8 */
        d0b = 0x29u;                                /* 0x0A93EE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else {
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d0w = (int16_t)(int8_t)d0b;                     /* 0x0A9404 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0w;
    r->a[1] = rd32(m, tbl + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

int Pb_0AA012(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w76c = rd16(m, 0x41F76Cu);
    uint16_t w772 = rd16(m, 0x41F772u);

    r->a[7] -= 20u;                                 /* 0x0AA012 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (w76c != 1u && w772 == 8u && rd16(m, 0x41F774u) != 0u) { /* 0x0AA016..0x0AA030 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (w772 == 0x21u || w772 == 0x1Eu || w772 == 0x0Cu
        || w772 == 0x0Au || w772 == 5u
        || (w772 == 4u && rd16(m, 0x41F774u) != 0u)) { /* 0x0AA040..0x0AA098 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (w772 == 1u) {                               /* 0x0AA058..0x0AA060 beq $aabd4 */
        uint16_t d0w = 5u;
        uint16_t d1w = 0u;
        uint8_t d0b;

        r->a[0] = 0x0041CDF0u;                      /* 0x0AABD4 lea $41cdf0,a0 */
        r->d[0] = set_word(r->d[0], d0w);           /* 0x0AABDA */
        r->d[1] = set_word(r->d[1], d1w);           /* 0x0AABDE */

        for (;;) {
            r->a[7] -= 8u;                          /* 0x0AABE0 movem.l d0-d1,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            if (d1w == 0u) {                        /* 0x0AABE4..0x0AABE6 */
                uint32_t ptr = rd32(m, r->a[0] + 8u); /* 0x0AABE8 */
                if (ptr != 0u) {                    /* 0x0AABEC */
                    r->a[1] = ptr;                  /* 0x0AABEE */
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AABF2 */
                    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AABF6 */
                    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AABFA */
                    push_word(m, r, 0x0000u);       /* 0x0AABFE */
                    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC02 */
                    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC04 */
                    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC06 */
                    push_word(m, r, 0x0000u);       /* 0x0AAC08 */
                    push_long(m, r, r->a[1]);       /* 0x0AAC0C */
                    push_long(m, r, 0x0AAC14u);     /* 0x0AAC0E jsr $2a70 */
                    Pb_002A70(m, r);
                    r->a[7] += 14u;                 /* 0x0AAC14 lea $e(a7),a7 */
                }
            } else {                                /* 0x0AAC1A */
                r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AAC1A */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AAC1E */
                r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AAC22 */
                r->a[7] -= 12u;                     /* 0x0AAC26 movem.l d0-d2,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0AAC2A */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AAC2C */
                push_long(m, r, 0x0AAC34u);         /* 0x0AAC30 bsr.w $a9326 */
                sub_0A9326(m, r);
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0AAC34 movem.l (a7)+,d0-d2 */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;

                push_word(m, r, 0x0000u);           /* 0x0AAC38 */
                push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC3C */
                push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC3E */
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC40 */
                push_word(m, r, 0x0000u);           /* 0x0AAC42 */
                push_long(m, r, r->a[1]);           /* 0x0AAC46 */
                push_long(m, r, 0x0AAC4Eu);         /* 0x0AAC48 jsr $2a70 */
                Pb_002A70(m, r);
                r->a[7] += 14u;                     /* 0x0AAC4E lea $e(a7),a7 */
            }

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AAC52 movem.l (a7)+,d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d1w = (uint16_t)((r->d[1] & 0xFFFFu) + 1u); /* 0x0AAC56 */
            r->d[1] = set_word(r->d[1], d1w);
            r->a[0] += 0x10u;                       /* 0x0AAC5A */
            if (d0w == 0u) {                        /* 0x0AAC60 dbra d0,$aabe0 */
                d0w = 0xFFFFu;
                r->d[0] = set_word(r->d[0], d0w);
                break;
            }
            d0w--;
            r->d[0] = set_word(r->d[0], d0w);
        }

        d0b = (uint8_t)(rd8(m, 0x41F877u) & 0xFCu); /* 0x0AAC64..0x0AAC6A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                            /* 0x0AAC6E (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AA010 rts */
    return 0;
}
