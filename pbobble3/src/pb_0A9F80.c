/* partial 0x0A9F80: draw player character/gauge sprites and continue countdown
 * ("CONTINUE" + digit) for versus/continue/clear phases via 0x41F76C/0x41F772. */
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

/* Shared sprite-list drawer for 0x0AA390/0x0AA3B4 (is_4e8=0) and 0x0AA4E8 (is_4e8=1). */
static void draw_char_sprites_exact(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint8_t idx,
                                    int is_left, int is_4e8)
{
    uint32_t a2;
    int16_t cnt;
    uint16_t d3w, d4w;

    r->a[2] = tbl;
    r->d[0] = (uint32_t)idx;
    if (idx >= 8u) {
        r->a[7] += 4u;
        return;
    }

    a2 = rd32(m, tbl + (uint32_t)idx * 4u);
    r->a[2] = a2;
    cnt = (int16_t)rd16(m, a2);
    r->d[0] = set_word(r->d[0], (uint16_t)cnt);
    if (cnt < 0) {
        r->a[7] += 4u;
        return;
    }

    if (is_left) {
        d3w = rd16(m, a2 + 2u);
        d4w = 0u;
    } else {
        d3w = rd16(m, a2 + 4u);
        if (rd16(m, 0x41F76Cu) == 3u) {
            uint16_t w772 = rd16(m, 0x41F772u);
            if (w772 == 0x1Au || w772 == 0x0Au) {
                if (rd8(m, 0x41F87Cu) == 1u) {
                    d3w = rd16(m, a2 + 2u);
                }
            } else if (rd8(m, 0x41F85Eu) == 1u) {
                d3w = rd16(m, a2 + 2u);
            }
        }
        d4w = 2u;
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);

    a2 += 8u;
    r->a[2] = a2;
    for (;;) {
        uint16_t d1w, d2w, d5w;
        uint32_t ret_pc;
        push_long(m, r, r->d[0]);
        push_long(m, r, r->a[2]);
        r->a[2] += (uint32_t)(int32_t)(int16_t)d4w;
        d1w = rd16(m, r->a[2]);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[2] = rd32(m, r->a[7]);
        r->a[7] += 4u;

        d2w = rd16(m, r->a[2] + 4u);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = rd32(m, r->a[2] + 8u);
        d5w = rd16(m, r->a[2] + 6u);
        r->d[5] = set_word(r->d[5], d5w);

        if (is_4e8) {
            if (d5w != 0u) {
                ret_pc = is_left ? 0x0AA5B8u : 0x0AA5D4u;
            } else {
                ret_pc = is_left ? 0x0AA5FAu : 0x0AA616u;
            }
        } else {
            if (d5w != 0u) {
                ret_pc = is_left ? 0x0AA476u : 0x0AA492u;
            } else {
                ret_pc = is_left ? 0x0AA4B8u : 0x0AA4D4u;
            }
        }

        push_word(m, r, is_left ? 0x0000u : 0x0001u);
        push_word(m, r, (d5w != 0u) ? d5w : d3w);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0x0000u);
        push_long(m, r, r->a[1]);
        push_long(m, r, ret_pc);
        Pb_002A70(m, r);
        r->a[7] += 14u;

        r->a[2] += 0x0Cu;
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        {
            uint16_t cw = (uint16_t)(r->d[0] & 0xFFFFu);
            if (cw == 0u) {
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], (uint16_t)(cw - 1u));
        }
    }
    r->a[7] += 4u;                                  /* rts */
}

/* ROM 0x0AA390: draw player character sprites from 0x0AA640 or 0x0AA718. */
static int sub_0AA390_exact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl = (rd16(m, 0x41F76Cu) != 2u && rd8(m, 0x41F875u) != 0u)
                       ? 0x000AA718u : 0x000AA640u; /* 0x0AA390..0x0AA3B2 */
    uint8_t idx = rd8(m, r->a[0] + 0x3Fu);           /* 0x0AA3BC */
    int is_left = (rd8(m, 0x41F83Eu) & 0x80u) == 0u; /* 0x0AA3CC */
    draw_char_sprites_exact(m, r, tbl, idx, is_left, 0);
    return 0;
}

/* partial 0x0AA3B4: draw alternate player character sprites from 0x0AA844. */
static int sub_0AA3B4(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = rd8(m, r->a[0] + 0x3Fu);           /* 0x0AA3BC */
    int is_left = (rd8(m, 0x41F83Eu) & 0x80u) == 0u; /* 0x0AA3CC */
    draw_char_sprites_exact(m, r, 0x000AA844u, idx, is_left, 0);
    return 0;
}

/* partial 0x0AA4E8: draw continue-screen character sprites using 0x41F874/0x41F873. */
static int sub_0AA4E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl = (rd8(m, 0x41F875u) != 0u) ? 0x000AA718u : 0x000AA640u; /* 0x0AA4E8..0x0AA4F8 */
    uint8_t idx = rd8(m, 0x41F874u);                 /* 0x0AA500 */
    int is_left = (rd8(m, 0x41F873u) == 1u);         /* 0x0AA512 */
    draw_char_sprites_exact(m, r, tbl, idx, is_left, 1);
    return 0;
}

/* ROM 0x0AA226: select P1 (0x413410) or P2 (0x413510) and call 0x0AA390/0x0AA3B4. */
static int sub_0AA226(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b83e = rd8(m, 0x41F83Eu);
    r->a[0] = ((b83e & 0x80u) == 0u) ? 0x00413410u : 0x00413510u; /* 0x0AA226..0x0AA248 */
    if ((b83e & 0x10u) == 0u) {                     /* 0x0AA236 */
        push_long(m, r, 0x0AA24Eu);                 /* 0x0AA24A bsr.w $aa390 */
        sub_0AA390_exact(m, r);
    } else {
        push_long(m, r, 0x0AA254u);                 /* 0x0AA250 bsr.w $aa3b4 */
        sub_0AA3B4(m, r);
    }
    r->a[7] += 4u;                                  /* 0x0AA254 rts */
    return 0;
}

int Pb_0A9F80(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w76c = rd16(m, 0x41F76Cu);
    uint16_t w772 = rd16(m, 0x41F772u);
    uint16_t w774 = rd16(m, 0x41F774u);

    r->a[7] -= 20u;                                 /* 0x0A9F80 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (w76c != 1u && w772 == 8u && w774 != 0u) {   /* 0x0A9F84..0x0A9FE4 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (w772 == 0x0Au || w772 == 0x1Au) {           /* 0x0A9FE8..0x0A9FFC */
        /* 0x0AA256: */
        if (w76c == 3u) {                           /* 0x0AA256..0x0AA25E */
            if ((rd8(m, 0x41F83Eu) & 0x80u) != 0u) { /* 0x0AA28A..0x0AA292 */
                push_long(m, r, 0x0AA29Au);         /* 0x0AA296 bsr.w $aa4e8 */
                sub_0AA4E8(m, r);
                if (rd16(m, 0x41F772u) != 0x1Au) {  /* 0x0AA29A..0x0AA2A2 */
                    uint16_t d0w, d1w, d2w, d3w;
                    int8_t d0b;
                    uint8_t ch;
                    /* 0x1FFFFE is 0x0003 in ROM (!= 2) -> 0x0AA2D2 */
                    d0w = 0u;                       /* 0x0AA2D2 clr.w d0 */
                    d2w = 0x50u;                    /* 0x0AA2D4 */
                    d1w = (rd8(m, 0x41F873u) == 1u) ? 0xA8u : 0x18u; /* 0x0AA2D8..0x0AA2E8 */
                    d3w = 0x130u;                   /* 0x0AA2EA */
                    r->d[0] = set_word(r->d[0], d0w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = set_word(r->d[3], d3w);

                    while (d0w < 8u) {              /* 0x0AA2EE..0x0AA32E */
                        r->a[7] -= 16u;             /* 0x0AA2EE movem.l d0-d3,-(a7) */
                        wr32(m, r->a[7] + 0u, r->d[0]);
                        wr32(m, r->a[7] + 4u, r->d[1]);
                        wr32(m, r->a[7] + 8u, r->d[2]);
                        wr32(m, r->a[7] + 12u, r->d[3]);
                        r->a[1] = 0x000AA62Au;      /* 0x0AA2F2 */
                        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AA2F8 */
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AA2FC */
                        push_long(m, r, 0x0AA304u); /* 0x0AA300 bsr.w $a9326 */
                        sub_0A9326(m, r);
                        r->d[0] = rd32(m, r->a[7] + 0u); /* 0x0AA304 movem.l (a7)+,d0-d3 */
                        r->d[1] = rd32(m, r->a[7] + 4u);
                        r->d[2] = rd32(m, r->a[7] + 8u);
                        r->d[3] = rd32(m, r->a[7] + 12u);
                        r->a[7] += 16u;

                        push_word(m, r, 0x0000u);   /* 0x0AA308 */
                        push_word(m, r, d3w);       /* 0x0AA30C */
                        push_word(m, r, d2w);       /* 0x0AA30E */
                        push_word(m, r, d1w);       /* 0x0AA310 */
                        push_word(m, r, 0x0000u);   /* 0x0AA312 */
                        push_long(m, r, r->a[1]);   /* 0x0AA316 */
                        push_long(m, r, 0x0AA31Eu); /* 0x0AA318 jsr $2a70 */
                        Pb_002A70(m, r);
                        r->a[7] += 14u;             /* 0x0AA31E lea $e(a7),a7 */

                        d1w = (uint16_t)(d1w + 0x10u); /* 0x0AA322 */
                        d0w = (uint16_t)(d0w + 1u);    /* 0x0AA326 */
                        r->d[1] = set_word(r->d[1], d1w);
                        r->d[0] = set_word(r->d[0], d0w);
                    }

                    d2w = 0x78u;                    /* 0x0AA330 */
                    d1w = (rd8(m, 0x41F873u) == 1u) ? 0xD8u : 0x48u; /* 0x0AA334..0x0AA344 */
                    d3w = 0x124u;                   /* 0x0AA346 */
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->d[3] = set_word(r->d[3], d3w);

                    r->a[7] -= 12u;                 /* 0x0AA34A movem.l d1-d3,-(a7) */
                    wr32(m, r->a[7] + 0u, r->d[1]);
                    wr32(m, r->a[7] + 4u, r->d[2]);
                    wr32(m, r->a[7] + 8u, r->d[3]);
                    d0b = (int8_t)rd8(m, 0x41F85Bu); /* 0x0AA34E..0x0AA354 */
                    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)d0b);
                    r->a[1] = 0x000AA634u;          /* 0x0AA356 */
                    ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0b); /* 0x0AA35C */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u; /* 0x0AA360 */
                    push_long(m, r, 0x0AA368u);     /* 0x0AA364 bsr.w $a9326 */
                    sub_0A9326(m, r);
                    r->d[1] = rd32(m, r->a[7] + 0u); /* 0x0AA368 movem.l (a7)+,d1-d3 */
                    r->d[2] = rd32(m, r->a[7] + 4u);
                    r->d[3] = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;

                    push_word(m, r, 0x0000u);       /* 0x0AA36C */
                    push_word(m, r, d3w);           /* 0x0AA370 */
                    push_word(m, r, d2w);           /* 0x0AA372 */
                    push_word(m, r, d1w);           /* 0x0AA374 */
                    push_word(m, r, 0x0000u);       /* 0x0AA376 */
                    push_long(m, r, r->a[1]);       /* 0x0AA37A */
                    push_long(m, r, 0x0AA382u);     /* 0x0AA37C jsr $2a70 */
                    Pb_002A70(m, r);
                    r->a[7] += 14u;                 /* 0x0AA382 lea $e(a7),a7 */
                }
            }
        } else if (w76c == 2u) {                    /* 0x0AA260..0x0AA268 */
            push_long(m, r, 0x0AA26Eu);             /* 0x0AA26C bsr.b $aa226 */
            sub_0AA226(m, r);
        }
    } else if (w772 == 9u) {                        /* 0x0AA000..0x0AA008 */
        if (w76c == 2u) {                           /* 0x0AA1EC..0x0AA1F4 */
            push_long(m, r, 0x0AA1FCu);             /* 0x0AA1F8 bsr.w $aa226 */
            sub_0AA226(m, r);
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
