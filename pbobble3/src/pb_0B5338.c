/* ROM 0x0B5338: filter/dedup AI trajectory candidates from A0+0xA8 to A0+0xAC and flood-fill matching color clusters via 0x0B1518 (exits at 0x0B50F4). */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];         /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];         /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);               /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                       /* 0x0B4CBE movem.l d5, -(a7) */
    idx = (uint16_t)(((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                     /* 0x0B4CD2 lsl.w #4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell A2 in direction D0.w around A1, returning type byte in D1.b (0xFF if OOB). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t col, row;

    push_long(m, r, r->a[1]);                       /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498..0x0B14A0 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                 /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    col = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u));
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && col >= 0 && (uint8_t)col < rd8(m, 0x0041F828u)) {
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* ROM 0x0B160E: mark unvisited grid neighbors of A1 matching A2+2 color with bit 6 of +1. */
static int sub_0B160E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 24u;
    uint16_t d0w = 5u;

    r->a[7] = save_sp;                              /* 0x0B160E movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);

    r->d[0] = set_word(r->d[0], d0w);               /* 0x0B1612 move.w #$5, d0 */
    for (;;) {
        uint8_t d1b;
        push_long(m, r, 0x000B161Au);               /* 0x0B1616 bsr.w $b1494 */
        sub_0B1494(m, r);
        d1b = (uint8_t)r->d[1];
        if (d1b != 0u && d1b < 0x10u && d1b == rd8(m, r->a[2] + 2u) && (rd8(m, r->a[2] + 1u) & 0x80u) == 0u) {
            wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) | 0x40u)); /* 0x0B1632 */
        }
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B1638 dbra d0, $b1616 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B163C movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[7] = save_sp + 24u + 4u;                   /* 0x0B1640 rts */
    return 0;
}

/* ROM 0x0B1518: flood-fill connected same-color bubbles from A2 in grid A4, counting cluster size in 0x41F826. */
static int sub_0B1518(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d0w;

    r->a[7] = save_sp;                              /* 0x0B1518 movem.l a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    a1 = a4;                                        /* 0x0B151C */
    d0w = rd16(m, 0x0041F788u);                     /* 0x0B151E */
    do {                                            /* 0x0B1524..0x0B1536 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    a1 = r->a[2];                                   /* 0x0B153A */
    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u));      /* 0x0B153C */
    wr8(m, a1 + 6u, 0u);                            /* 0x0B1540 */
    wr8(m, a1 + 7u, 0u);                            /* 0x0B1544 */
    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1548 */
    wr8(m, 0x0041F826u, 1u);                        /* 0x0B154E */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x000B155Au);                   /* 0x0B1556 bsr.w $b160e */
    sub_0B160E(m, r);

    for (;;) {
        int any = 0;
        a1 = a4;                                    /* 0x0B155A */
        d0w = rd16(m, 0x0041F788u);                 /* 0x0B155C */
        do {                                        /* 0x0B1562..0x0B1578 */
            uint8_t f = rd8(m, a1 + 1u);
            if ((f & 0x80u) == 0u && (f & 0x40u) != 0u) {
                any = 1;
                break;
            }
            a1 += 0x10u;
            d0w = (uint16_t)(d0w - 1u);
        } while (d0w != 0xFFFFu);
        if (!any) {                                 /* 0x0B157C */
            break;
        }
        wr8(m, 0x0041F827u, rd8(m, 0x0041F826u));   /* 0x0B157E */
        a1 = a4;                                    /* 0x0B1588 */
        d0w = rd16(m, 0x0041F788u);                 /* 0x0B158A */
        {
            uint8_t c = rd8(m, r->a[0] + 2u);       /* 0x0B1590 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
            do {                                    /* 0x0B1594..0x0B15D2 */
                uint8_t f = rd8(m, a1 + 1u);
                if ((f & 0x80u) == 0u && (f & 0x40u) != 0u && rd8(m, a1 + 2u) == c) {
                    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u)); /* 0x0B15AA */
                    wr8(m, a1 + 6u, 0u);
                    wr8(m, a1 + 7u, 0u);
                    wr8(m, a1 + 1u, (uint8_t)((f | 0x80u) & 0xBFu)); /* 0x0B15B6..0x0B15BC */
                    wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B15C2 */
                    r->a[1] = a1;
                    r->d[0] = set_word(r->d[0], d0w);
                    push_long(m, r, 0x000B15CCu);   /* 0x0B15C8 bsr.w $b160e */
                    sub_0B160E(m, r);
                }
                a1 += 0x10u;
                d0w = (uint16_t)(d0w - 1u);
            } while (d0w != 0xFFFFu);
        }
        if (rd8(m, 0x0041F826u) == rd8(m, 0x0041F827u)) { /* 0x0B15D6..0x0B15E2 */
            break;
        }
    }

    a1 = a4;                                        /* 0x0B15E6 */
    d0w = rd16(m, 0x0041F788u);                     /* 0x0B15E8 */
    do {                                            /* 0x0B15EE..0x0B1604 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0B1608 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u + 4u;                   /* 0x0B160C rts */
    return 0;
}

int Pb_0B5338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1, a2, a3;
    uint16_t d0w, d1w, d2w;

    if (rd16(m, a0 + 0xA2u) == 0u) {                /* 0x0B5338..0x0B533C */
        a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041DFF0u : 0x0041CFF0u; /* 0x0B5340..0x0B5360 */
        a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
        wr32(m, a0 + 0xA8u, a1);                    /* 0x0B5362 */
        wr32(m, a0 + 0xACu, a2);                    /* 0x0B5366 */
        wr16(m, a0 + 0xB0u, 0x007Fu);                /* 0x0B536A */
        wr16(m, a0 + 0xA6u, 0u);                     /* 0x0B5370 */
        wr16(m, a0 + 0xA4u, 0u);                     /* 0x0B5374 */
        wr8(m, a0 + 0xD9u, 0u);                      /* 0x0B5378 */
        wr8(m, a0 + 0xDAu, 0x40u);                   /* 0x0B537C */
        wr16(m, a0 + 0xA2u, (uint16_t)(rd16(m, a0 + 0xA2u) + 1u)); /* 0x0B5382 */
        r->a[1] = a1;
        r->a[2] = a2;
        /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
        return 0;                                   /* 0x0B5388 bra.w $b50f4 */
    }

    wr16(m, a0 + 0xB2u, 0u);                        /* 0x0B538C */
    a1 = rd32(m, a0 + 0xA8u);                       /* 0x0B5390 */
    a2 = rd32(m, a0 + 0xACu);                       /* 0x0B5394 */
    a3 = r->a[3];
    d0w = rd16(m, a0 + 0xB0u);                      /* 0x0B5398 */
    d2w = (uint16_t)r->d[2];

    for (;;) {
        d1w = 0u;                                   /* 0x0B539C clr.w d1 */
        if (rd8(m, a1 + 1u) == 0u) {                /* 0x0B539E, 0x0B53A4 */
            goto advance_outer;
        }
        if (rd32(m, a1 + 4u) == 0u) {               /* 0x0B53A8, 0x0B53AC */
            if (rd32(m, a1 + 8u) == 0u) {           /* 0x0B53AE, 0x0B53B2 */
                goto advance_outer;
            }
        }
        d1w = 1u;                                   /* 0x0B53B4 */
        if (rd8(m, a0 + 0xD7u) == 0u) {             /* 0x0B53B8, 0x0B53BE */
            d2w = (d2w & 0xFF00u) | rd8(m, a1 + 5u); /* 0x0B53C0, 0x0B53C4 */
        } else if (rd8(m, a0 + 0xD7u) == 1u) {      /* 0x0B53C6, 0x0B53CC */
            d2w = (d2w & 0xFF00u) | rd8(m, a1 + 4u); /* 0x0B53CE, 0x0B53D2 */
        } else {
            d2w = rd16(m, a1 + 4u);                 /* 0x0B53D4 */
        }
        a3 = a1;                                    /* 0x0B53D8 */

    advance_outer:
        a1 += 0x10u;                                /* 0x0B53DA */
        if (d0w == 0u) {                            /* 0x0B53E0..0x0B53E4 */
            d0w = 0xFFFFu;
            wr16(m, a0 + 0xA2u, 0u);                /* 0x0B5548 -> 0x0B50EA */
            wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        {
            uint16_t b2 = (uint16_t)(rd16(m, a0 + 0xB2u) + 1u); /* 0x0B53E8 */
            wr16(m, a0 + 0xB2u, b2);
            d2w = b2;                               /* 0x0B53EE */
            if (d2w >= rd16(m, a0 + 0xB4u)) {       /* 0x0B53F2..0x0B53F6 */
                wr32(m, a0 + 0xA8u, a1);            /* 0x0B53F8 */
                wr32(m, a0 + 0xACu, a2);            /* 0x0B53FC */
                wr16(m, a0 + 0xB0u, d0w);           /* 0x0B5400 */
                break;                              /* 0x0B5404 bra.w $b50f4 */
            }
        }
        if (d1w == 0u) {                            /* 0x0B5408..0x0B540A */
            continue;
        }
        if (rd8(m, a1 + 1u) == 0u) {                /* 0x0B540C, 0x0B5412 */
            goto L_0B544E;
        }
        if (rd32(m, a1 + 4u) == 0u) {               /* 0x0B5416, 0x0B541A */
            if (rd32(m, a1 + 8u) == 0u) {           /* 0x0B541C, 0x0B5420 */
                goto L_0B544E;
            }
        }
        if (rd8(m, a0 + 0xD7u) == 0u) {             /* 0x0B5422, 0x0B5428 */
            if (rd8(m, a1 + 5u) != (uint8_t)d2w) {  /* 0x0B542A, 0x0B542E */
                goto L_0B546C;
            }
            goto L_0B5448;                          /* 0x0B5430 bra.b $b5448 */
        }
        if (rd8(m, a0 + 0xD7u) == 1u) {             /* 0x0B5432, 0x0B5438 */
            if (rd8(m, a1 + 4u) != (uint8_t)d2w) {  /* 0x0B543A, 0x0B543E */
                goto L_0B546C;
            }
            goto L_0B5448;                          /* 0x0B5440 bra.b $b5448 */
        }
        if (rd16(m, a1 + 4u) != d2w) {              /* 0x0B5442, 0x0B5446 */
            goto L_0B546C;
        }
    L_0B5448:
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B5448 */
        goto advance_outer;                         /* 0x0B544C bra.b $b53da */

    L_0B544E:
        a1 += 0x10u;                                /* 0x0B544E */
        if (d0w == 0u) {                            /* 0x0B5454..0x0B5458 */
            d0w = 0xFFFFu;
            wr16(m, a0 + 0xA2u, 0u);
            wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        {
            uint16_t b2 = (uint16_t)(rd16(m, a0 + 0xB2u) + 1u); /* 0x0B545C */
            wr16(m, a0 + 0xB2u, b2);
            d2w = b2;                               /* 0x0B5462 */
            if (d2w >= rd16(m, a0 + 0xB4u)) {       /* 0x0B5466..0x0B546A */
                wr32(m, a0 + 0xA8u, a1);
                wr32(m, a0 + 0xACu, a2);
                wr16(m, a0 + 0xB0u, d0w);
                break;
            }
        }

    L_0B546C:
        d1w = (uint16_t)((d1w >> 1) << 4);          /* 0x0B546C..0x0B546E */
        a3 += (uint32_t)(int32_t)(int16_t)d1w;      /* 0x0B5470 */
        if (rd8(m, a3 + 1u) == 0u) {                /* 0x0B5472..0x0B5478 */
            continue;
        }
        if (rd8(m, a3 + 1u) == 1u) {                /* 0x0B547C..0x0B5482 */
            wr16(m, a0 + 0xA4u, (uint16_t)(rd16(m, a0 + 0xA4u) + 1u)); /* 0x0B5484 */
        }
        wr32(m, a2 + 0u, rd32(m, a3 + 0u));         /* 0x0B548A..0x0B5498 */
        wr32(m, a2 + 4u, rd32(m, a3 + 4u));
        wr32(m, a2 + 8u, rd32(m, a3 + 8u));
        wr32(m, a2 + 12u, rd32(m, a3 + 12u));

        if (rd8(m, a3 + 1u) == 3u) {                /* 0x0B549E..0x0B54A4 */
            uint8_t cand = rd8(m, a3);              /* 0x0B54B0 */
            uint8_t cur = rd8(m, a0 + 0xDAu);       /* 0x0B54B2 */
            uint8_t a1b = cand, a2b = cur;
            uint32_t d1_save = set_word(r->d[1], d1w);
            uint32_t d2_save = set_word(r->d[2], d2w);
            wr8(m, a0 + 0xD9u, (uint8_t)(rd8(m, a0 + 0xD9u) + 1u)); /* 0x0B54A6 */
            wr32(m, r->a[7] - 8u, d1_save);         /* 0x0B54AC movem.l d1-d2, -(a7) */
            wr32(m, r->a[7] - 4u, d2_save);
            wr32(m, r->a[7] - 12u, (d1_save & 0xFFFFFF00u) | a1b); /* 0x0B54B6 movem.l d1, -(a7) */
            if (cur != 0x40u) {                     /* 0x0B54BA..0x0B54BE */
                if ((a1b & 0x80u) == 0u) {          /* 0x0B54C0..0x0B54C2 */
                    if ((a2b & 0x80u) != 0u) {
                        a2b = (uint8_t)(-a2b);      /* 0x0B54C4..0x0B54CE */
                    }
                } else if ((a2b & 0x80u) != 0u) {   /* 0x0B54D8..0x0B54EC */
                    a1b = (uint8_t)(-a1b);
                    a2b = (uint8_t)(-a2b);
                } else {
                    a1b = (uint8_t)(-a1b);          /* 0x0B54EE..0x0B54F6 */
                }
                if (a1b < a2b) {                    /* 0x0B54D2..0x0B54D4 */
                    wr8(m, a0 + 0xDAu, cand);       /* 0x0B54FE..0x0B5502 */
                } else {
                    (void)0;                        /* 0x0B54D6 bra.b $b54f8 */
                }
            } else {
                wr8(m, a0 + 0xDAu, cand);           /* 0x0B54FE..0x0B5502 */
            }
            /* 0x0B54F8..0x0B54FC, 0x0B5506..0x0B550A */
            wr8(m, a2 + 2u, 0u);                    /* 0x0B5514 */
        } else if (rd8(m, a3 + 1u) == 1u) {         /* 0x0B550C..0x0B5512 */
            uint32_t sp_f = r->a[7] - 24u;          /* 0x0B551A movem.l d0/a0-a4, -(a7) */
            uint16_t slot_off;
            r->a[7] = sp_f;
            wr32(m, sp_f + 0u, set_word(r->d[0], d0w));
            wr32(m, sp_f + 4u, a0);
            wr32(m, sp_f + 8u, a1);
            wr32(m, sp_f + 12u, a2);
            wr32(m, sp_f + 16u, a3);
            wr32(m, sp_f + 20u, a4);

            slot_off = rd16(m, a2 + 0x0Au);         /* 0x0B551E */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], slot_off);
            r->d[2] = set_word(r->d[2], d2w);
            r->a[2] = a4 + (uint32_t)(int32_t)(int16_t)slot_off; /* 0x0B5522..0x0B5524 */
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[3] = a3;
            r->a[4] = a4;
            push_long(m, r, 0x000B552Cu);           /* 0x0B5526 jsr $b1518.l */
            sub_0B1518(m, r);

            r->d[0] = rd32(m, sp_f + 0u);           /* 0x0B552C movem.l (a7)+, d0/a0-a4 */
            a0 = rd32(m, sp_f + 4u);
            a1 = rd32(m, sp_f + 8u);
            a2 = rd32(m, sp_f + 12u);
            a3 = rd32(m, sp_f + 16u);
            a4 = rd32(m, sp_f + 20u);
            r->a[7] = sp_f + 24u;
            wr8(m, a2 + 2u, rd8(m, 0x0041F826u));   /* 0x0B5530 */
        } else {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B5514..0x0B5518 */
        }
        a2 += 0x10u;                                /* 0x0B5538 */
        wr16(m, a0 + 0xA6u, (uint16_t)(rd16(m, a0 + 0xA6u) + 1u)); /* 0x0B553E */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
