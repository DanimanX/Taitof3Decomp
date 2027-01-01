/* ROM 0x0B5096: alternate entry to CPU opponent AI state machine (checks 0x40AFE5==2 or mode 3 & side 1, then runs 0x0B50BE / Pb_0B04CA). */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;          /* 0x000F1E */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                          /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);          /* 0x000F30 swap d0 */
    r->a[7] += 4u;                              /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0B4CBE: compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];     /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];     /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);           /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                   /* 0x0B4CBE movem.l d5, -(a7) */
    idx = (uint16_t)(((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                 /* 0x0B4CD2 lsl.w #4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                 /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell A2 in direction D0.w around A1, returning type byte in D1.b (0xFF if OOB). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t col, row;

    push_long(m, r, r->a[1]);                   /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {  /* 0x0B1498..0x0B14A0 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];             /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    col = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u));
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && col >= 0 && (uint8_t)col < rd8(m, 0x0041F828u)) {
        push_long(m, r, 0x000B14EEu);           /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                      /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu; /* 0x0B14F6 move.b #$ff, d1 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                              /* 0x0B14FE rts */
    return 0;
}

/* ROM 0x0B160E: mark unvisited grid neighbors of A1 matching A2+2 color with bit 6 of +1. */
static int sub_0B160E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 24u;
    uint16_t d0w = 5u;

    r->a[7] = save_sp;                          /* 0x0B160E movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);

    r->d[0] = set_word(r->d[0], d0w);           /* 0x0B1612 move.w #$5, d0 */
    for (;;) {
        uint8_t d1b;
        push_long(m, r, 0x000B161Au);           /* 0x0B1616 bsr.w $b1494 */
        sub_0B1494(m, r);
        d1b = (uint8_t)r->d[1];
        if (d1b != 0u) {                        /* 0x0B161A, 0x0B161C */
            if (d1b < 0x10u) {                  /* 0x0B161E, 0x0B1622 */
                if (d1b == rd8(m, r->a[2] + 2u)) { /* 0x0B1624, 0x0B1628 */
                    if ((rd8(m, r->a[2] + 1u) & 0x80u) == 0u) { /* 0x0B162A, 0x0B1630 */
                        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) | 0x40u)); /* 0x0B1632 */
                    }
                }
            }
        }
        d0w = (uint16_t)(d0w - 1u);             /* 0x0B1638 dbra d0, $b1616 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x0B163C movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[7] = save_sp + 24u + 4u;               /* 0x0B1640 rts */
    return 0;
}

/* ROM 0x0B1518: flood-fill connected same-color bubbles from A2 in grid A4, counting cluster size in 0x41F826. */
static int sub_0B1518(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d0w;

    r->a[7] = save_sp;                          /* 0x0B1518 movem.l a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    a1 = a4;                                    /* 0x0B151C movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                 /* 0x0B151E move.w $41f788.l, d0 */
    do {                                        /* 0x0B1524..0x0B1536 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    a1 = r->a[2];                               /* 0x0B153A movea.l a2, a1 */
    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u));  /* 0x0B153C */
    wr8(m, a1 + 6u, 0u);                        /* 0x0B1540 */
    wr8(m, a1 + 7u, 0u);                        /* 0x0B1544 */
    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1548 */
    wr8(m, 0x0041F826u, 1u);                    /* 0x0B154E */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x000B155Au);               /* 0x0B1556 bsr.w $b160e */
    sub_0B160E(m, r);

    for (;;) {
        int any = 0;
        a1 = a4;                                /* 0x0B155A */
        d0w = rd16(m, 0x0041F788u);             /* 0x0B155C */
        do {
            uint8_t f = rd8(m, a1 + 1u);
            if ((f & 0x80u) == 0u) {            /* 0x0B1562, 0x0B1568 */
                if ((f & 0x40u) != 0u) {        /* 0x0B156A, 0x0B1570 */
                    any = 1;
                    break;
                }
            }
            a1 += 0x10u;                        /* 0x0B1572 */
            d0w = (uint16_t)(d0w - 1u);         /* 0x0B1578 */
        } while (d0w != 0xFFFFu);
        if (!any) {                             /* 0x0B157C bra.b $b15e6 */
            break;
        }
        wr8(m, 0x0041F827u, rd8(m, 0x0041F826u)); /* 0x0B157E */
        a1 = a4;                                /* 0x0B1588 */
        d0w = rd16(m, 0x0041F788u);             /* 0x0B158A */
        {
            uint8_t c = rd8(m, r->a[0] + 2u);   /* 0x0B1590 move.b $2(a0), d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
            do {
                uint8_t f = rd8(m, a1 + 1u);
                if ((f & 0x80u) == 0u) {        /* 0x0B1594, 0x0B159A */
                    if ((f & 0x40u) != 0u) {    /* 0x0B159C, 0x0B15A2 */
                        if (rd8(m, a1 + 2u) == c) { /* 0x0B15A4, 0x0B15A8 */
                            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u)); /* 0x0B15AA */
                            wr8(m, a1 + 6u, 0u); /* 0x0B15AE */
                            wr8(m, a1 + 7u, 0u); /* 0x0B15B2 */
                            wr8(m, a1 + 1u, (uint8_t)((f | 0x80u) & 0xBFu)); /* 0x0B15B6, 0x0B15BC */
                            wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B15C2 */
                            r->a[1] = a1;
                            r->d[0] = set_word(r->d[0], d0w);
                            push_long(m, r, 0x000B15CCu); /* 0x0B15C8 bsr.w $b160e */
                            sub_0B160E(m, r);
                        }
                    }
                }
                a1 += 0x10u;                    /* 0x0B15CC */
                d0w = (uint16_t)(d0w - 1u);     /* 0x0B15D2 */
            } while (d0w != 0xFFFFu);
        }
        if (rd8(m, 0x0041F826u) == rd8(m, 0x0041F827u)) { /* 0x0B15D6..0x0B15E2 */
            break;
        }
    }

    a1 = a4;                                    /* 0x0B15E6 */
    d0w = rd16(m, 0x0041F788u);                 /* 0x0B15E8 */
    do {                                        /* 0x0B15EE..0x0B1604 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu));
        wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu));
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, save_sp + 0u);            /* 0x0B1608 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u + 4u;               /* 0x0B160C rts */
    return 0;
}

/* ROM 0x0B58AC: load AI behavior profile bytes into A0+0xD0..0xD7 from ROM 0x0B591C. */
static int sub_0B58AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint16_t d0w;
    uint32_t a1, a2;

    if (rd8(m, 0x0040AFE5u) == 1u) {            /* 0x0B58AC..0x0B58B4 */
        d0 = set_word(d0, 5u);                  /* 0x0B58B6..0x0B58BA */
    } else if (rd8(m, 0x0040AFE5u) == 2u) {     /* 0x0B58BC, 0x0B58C4 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) { /* 0x0B58C6, 0x0B58CE */
            d0 = set_word(d0, 3u);              /* 0x0B58D0, 0x0B58D4 */
        } else {
            d0 = set_word(d0, 4u);              /* 0x0B58D6, 0x0B58DA */
        }
    } else {
        d0 = (uint32_t)rd8(m, a0 + 0x3Fu);      /* 0x0B58DC..0x0B58DE */
    }

    d0w = (uint16_t)((uint16_t)d0 << 4);        /* 0x0B58E2 lsl.w #4, d0 */
    a1 = rd32(m, 0x000B591Cu + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B58E4..0x0B58EA */
    a2 = a0 + 0xD0u;                            /* 0x0B58EE..0x0B58F0 */
    d0w = 0u;                                   /* 0x0B58F6 clr.w d0 */
    if ((rd8(m, 0x0041F844u) & 0x20u) != 0u) {  /* 0x0B58F8..0x0B5900 */
        d0w = (uint16_t)(d0w + 8u);             /* 0x0B5902 */
    }
    if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) {  /* 0x0B5906..0x0B590E */
        d0w = (uint16_t)(d0w + 8u);             /* 0x0B5910 */
    }
    a1 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0B5914 adda.w d0, a1 */
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));         /* 0x0B5916 */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));         /* 0x0B5918 */

    r->d[0] = set_word(d0, d0w);
    r->a[1] = a1 + 8u;
    r->a[2] = a2 + 8u;
    r->a[7] += 4u;                              /* 0x0B591A rts */
    return 0;
}

/* ROM 0x0B5614: choose target angle from matching cluster candidates with lowest grid row and shortest distance. */
static int sub_0B5614(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
    uint16_t cnt = rd16(m, a0 + 0xA6u);
    uint16_t d0w, d1w, d2w = (uint16_t)r->d[2];
    uint8_t d3b = (uint8_t)r->d[3];

    if (cnt == 0u) {                            /* 0x0B562A..0x0B562E */
        r->d[0] = set_word(r->d[0], cnt);
        r->a[1] = a1;
        wr8(m, a0 + 0xA6u, 0u);                 /* 0x0B5698 */
        r->a[7] += 4u;                          /* 0x0B569C rts */
        return 0;
    }

    d0w = (uint16_t)(cnt - 1u);                 /* 0x0B5632 */
    d3b = rd8(m, a1 + 2u);                      /* 0x0B5636 -> 0x0B5640 */
    a1 += 0x10u;                                /* 0x0B5644 */
    while (d0w != 0u) {                         /* 0x0B564A dbra d0, $b5638 */
        d0w = (uint16_t)(d0w - 1u);
        d2w = (d2w & 0xFF00u) | rd8(m, a1 + 2u); /* 0x0B5638 */
        if ((uint8_t)d2w > d3b) {               /* 0x0B563C..0x0B563E cmp.b d2, d3 ; bcc.b $b5644 */
            d3b = (uint8_t)d2w;                 /* 0x0B5640 */
        }
        a1 += 0x10u;
    }

    a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B564E..0x0B565E */
    d0w = (uint16_t)(rd16(m, a0 + 0xA6u) - 1u); /* 0x0B5664..0x0B5668 */
    d1w = 0x1000u;                              /* 0x0B566C */
    do {
        d2w = (d2w & 0xFF00u) | rd8(m, a1 + 2u); /* 0x0B5670 */
        if ((uint8_t)d2w == d3b) {              /* 0x0B5674, 0x0B5676 */
            d2w = rd16(m, a1 + 6u);             /* 0x0B5678 move.w $6(a1), d2 */
            if (d2w < d1w) {                    /* 0x0B567C, 0x0B567E */
                d1w = d2w;                      /* 0x0B5680 */
                wr8(m, a0 + 0xA6u, rd8(m, a1)); /* 0x0B5684 */
            }
        }
        a1 += 0x10u;                            /* 0x0B5688 */
        d0w = (uint16_t)(d0w - 1u);             /* 0x0B568E */
    } while (d0w != 0xFFFFu);

    if (d1w == 0x1000u) {                       /* 0x0B5692..0x0B5696 */
        wr8(m, a0 + 0xA6u, 0u);                 /* 0x0B5698 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0B569C rts */
    return 0;
}

/* ROM 0x0B56CC: scan candidate list forward for highest/lowest row matching group. */
static int sub_0B56CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B56CC..0x0B56DC */
    uint16_t d0w = rd16(m, a0 + 0xA6u);
    uint8_t d1b = (uint8_t)r->d[1];
    uint8_t d3b = (uint8_t)r->d[3];
    uint32_t d2 = r->d[2];

    if (entry_pc == 0x000B5700u || entry_pc == 0x000B570Cu) {
        a1 = r->a[1];
        d0w = (uint16_t)r->d[0];
        if (entry_pc == 0x000B5700u) {
            goto L_0B5700;
        }
        goto L_0B570C;
    }

    r->a[1] = a1;
    if (d0w == 0u) {                            /* 0x0B56E2..0x0B56E6 */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[7] += 4u;
        return 0;
    }
    d0w = (uint16_t)(d0w - 1u);                 /* 0x0B56E8 */
    do {
        if ((rd8(m, a1) & 0x80u) == 0u) {       /* 0x0B56EC..0x0B56F0 btst.b #7, (a1) ; beq $b5724 */
            break;
        }
        d2 = (uint32_t)(rd8(m, a1 + 5u) >> 4);  /* 0x0B56F2..0x0B56F8 */
        if (rd8(m, a0 + 0xD5u) != 0u) {         /* 0x0B56FA..0x0B56FE tst.b $d5(a0) ; beq.b $b5706 */
        L_0B5700:
            if (d1b < (uint8_t)d2) {            /* 0x0B5700..0x0B5704 cmp.b d2, d1 ; bcc.b $b571a ; bra.b $b5716 */
                goto L_0B5716;
            }
            goto L_0B571A;
        }
        if (rd8(m, a0 + 0xD5u) != 0u) {         /* 0x0B5706..0x0B570A tst.b $d5(a0) ; beq.b $b5712 */
        L_0B570C:
            if (d1b < (uint8_t)d2) {            /* 0x0B570C..0x0B5710 cmp.b d2, d1 ; bcc.b $b571a ; bra.b $b5716 */
                goto L_0B5716;
            }
            goto L_0B571A;
        }
        if (d1b >= (uint8_t)d2) {               /* 0x0B5712..0x0B5714 cmp.b d2, d1 ; bcs.b $b571a */
        L_0B5716:
            d1b = (uint8_t)d2;                  /* 0x0B5716 */
            d3b = rd8(m, a1);                   /* 0x0B5718 */
        }
    L_0B571A:
        r->d[2] = d2;
        a1 += 0x10u;                            /* 0x0B571A */
        d0w = (uint16_t)(d0w - 1u);             /* 0x0B5720 dbra */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    if (entry_pc == 0x000B5700u || entry_pc == 0x000B570Cu) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                              /* 0x0B5724 rts */
    return 0;
}

/* ROM 0x0B5726: scan candidate list backward for highest/lowest row in negative-angle half. */
static int sub_0B5726(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B5726..0x0B5736 */
    uint16_t d0w = rd16(m, a0 + 0xA6u);
    uint8_t d1b = (uint8_t)r->d[1];
    uint8_t d3b = (uint8_t)r->d[3];
    uint32_t d2 = r->d[2];

    if (entry_pc == 0x000B5768u || entry_pc == 0x000B5774u) {
        a1 = r->a[1];
        d0w = (uint16_t)r->d[0];
        if (entry_pc == 0x000B5768u) {
            goto L_0B5768;
        }
        goto L_0B5774;
    }

    if (d0w == 0u) {                            /* 0x0B573C..0x0B5740 */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }
    a1 += (uint32_t)(int32_t)(int16_t)((uint16_t)(d0w - 1u) << 4); /* 0x0B5744..0x0B574A */
    d0w = (uint16_t)(rd16(m, a0 + 0xA6u) - 1u); /* 0x0B574C..0x0B5750 */
    do {
        if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x0B5754..0x0B5758 btst.b #7, (a1) ; bne $b578c */
            break;
        }
        d2 = (uint32_t)(rd8(m, a1 + 5u) >> 4);  /* 0x0B575A..0x0B5760 */
        if (rd8(m, a0 + 0xD5u) != 0u) {         /* 0x0B5762..0x0B5766 tst.b $d5(a0) ; beq.b $b576e */
        L_0B5768:
            if (d1b < (uint8_t)d2) {            /* 0x0B5768..0x0B576C cmp.b d2, d1 ; bcc.b $b5782 ; bra.b $b577e */
                goto L_0B577E;
            }
            goto L_0B5782;
        }
        if (rd8(m, a0 + 0xD5u) != 0u) {         /* 0x0B576E..0x0B5772 tst.b $d5(a0) ; beq.b $b577a */
        L_0B5774:
            if (d1b < (uint8_t)d2) {            /* 0x0B5774..0x0B5778 cmp.b d2, d1 ; bcc.b $b5782 ; bra.b $b577e */
                goto L_0B577E;
            }
            goto L_0B5782;
        }
        if (d1b >= (uint8_t)d2) {               /* 0x0B577A..0x0B577C cmp.b d2, d1 ; bcs.b $b5782 */
        L_0B577E:
            d1b = (uint8_t)d2;                  /* 0x0B577E */
            d3b = rd8(m, a1);                   /* 0x0B5780 */
        }
    L_0B5782:
        r->d[2] = d2;
        a1 -= 0x10u;                            /* 0x0B5782 */
        d0w = (uint16_t)(d0w - 1u);             /* 0x0B5788 dbra */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    if (entry_pc == 0x000B5768u || entry_pc == 0x000B5774u) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                              /* 0x0B578C rts */
    return 0;
}

/* ROM 0x0B569E: pick fallback aim angle from forward/backward candidate scans. */
static int sub_0B569E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;  /* 0x0B569E move.b #$20, d1 */
    if (rd8(m, a0 + 0xD2u) == 0u) {             /* 0x0B56A2..0x0B56A6 */
        push_long(m, r, 0x000B56ACu);           /* 0x0B56A8 bsr.w $b56cc */
        sub_0B56CC(m, r);
        push_long(m, r, 0x000B56B0u);           /* 0x0B56AC bsr.w $b5726 */
        sub_0B5726(m, r);                       /* 0x0B56B0 bra.b $b56ba */
    } else {
        push_long(m, r, 0x000B56B6u);           /* 0x0B56B2 bsr.w $b5726 */
        sub_0B5726(m, r);
        push_long(m, r, 0x000B56BAu);           /* 0x0B56B6 bsr.w $b56cc */
        sub_0B56CC(m, r);
    }
    if ((uint8_t)r->d[1] == 0x20u) {            /* 0x0B56BA..0x0B56BE */
        wr8(m, a0 + 0xA6u, 0u);                 /* 0x0B56C0..0x0B56C4 */
    } else {
        wr8(m, a0 + 0xA6u, (uint8_t)r->d[3]);   /* 0x0B56C6 */
    }
    r->a[7] += 4u;                              /* 0x0B56CA rts */
    return 0;
}

/* ROM 0x0B578E: apply random angular jitter A0+0xD1 to target angle A0+0xA6 clamped to [-0x3C, +0x3C] when 0x40AFE5==0. */
static int sub_0B578E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d3b, d1b;

    if (rd8(m, 0x0040AFE5u) != 0u) {            /* 0x0B578E..0x0B5794 */
        r->a[7] += 4u;
        return 0;
    }
    d3b = rd8(m, a0 + 0xA6u);                   /* 0x0B5798 */
    if (d3b != 0u) {                            /* 0x0B579C beq.b $b57d8 */
        push_long(m, r, 0x000B57A4u);           /* 0x0B579E jsr $f1e.l */
        sub_000F1E(m, r);
        d1b = rd8(m, a0 + 0xD1u);               /* 0x0B57A4 */
        if (d1b == 0u) {                        /* 0x0B57A8 beq.w $b57dc */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            r->a[7] += 4u;
            return 0;
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if ((r->d[0] & 0x01u) == 0u) {          /* 0x0B57AC */
            d3b = (uint8_t)(d3b + d1b);         /* 0x0B57B2 */
            if ((d3b & 0x80u) == 0u && d3b >= 0x3Cu) { /* 0x0B57B4..0x0B57BE */
                d3b = 0x3Cu;                    /* 0x0B57C0..0x0B57C4 */
            }
        } else {
            d3b = (uint8_t)(d3b - d1b);         /* 0x0B57C6 */
            if ((d3b & 0x80u) != 0u && d3b < 0xC4u) { /* 0x0B57C8..0x0B57D2 */
                d3b = 0xC4u;                    /* 0x0B57D4 */
            }
        }
    }
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    wr8(m, a0 + 0xA6u, d3b);                    /* 0x0B57D8 */
    r->a[7] += 4u;                              /* 0x0B57DC rts */
    return 0;
}

/* ROM 0x0B57DE: compute random post-aim delay A0+0xD8 based on AI difficulty A0+0xD3. */
static int sub_0B57DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint8_t d3b = rd8(m, a0 + 0xD3u);
    uint8_t d0b;

    if (entry_pc == 0x000B5810u) {
        d0b = (uint8_t)r->d[0];
        goto L_0B5810;
    }

    push_long(m, r, 0x000B57E4u);               /* 0x0B57DE jsr $f1e.l */
    sub_000F1E(m, r);
    d0b = (uint8_t)r->d[0];

    if (d3b == 0u) {                            /* 0x0B57E4, 0x0B57EA */
        while (d0b >= 0x1Eu) {                  /* 0x0B5828, 0x0B582C */
            d0b = (uint8_t)(d0b - 0x1Eu);       /* 0x0B582E, 0x0B5832 */
        }
        d0b = (uint8_t)(d0b + 0u);              /* 0x0B5834 bra.b $b5858 */
    } else if (d3b == 1u) {                     /* 0x0B57EC, 0x0B57F2 */
        while (d0b >= 0x28u) {                  /* 0x0B5836, 0x0B583A */
            d0b = (uint8_t)(d0b - 0x28u);       /* 0x0B583C, 0x0B5840 */
        }
        d0b = (uint8_t)(d0b + 0x14u);           /* 0x0B5842, 0x0B5846 */
    } else if (d3b == 2u) {                     /* 0x0B57F4, 0x0B57FA */
        while (d0b >= 0x32u) {                  /* 0x0B5848, 0x0B584C */
            d0b = (uint8_t)(d0b - 0x32u);       /* 0x0B584E, 0x0B5852 */
        }
        d0b = (uint8_t)(d0b + 0x1Eu);           /* 0x0B5854 */
    } else if (d3b == 3u) {                     /* 0x0B57FC, 0x0B5802 */
        while (d0b >= 0x3Cu) {                  /* 0x0B5816, 0x0B581A */
            d0b = (uint8_t)(d0b - 0x3Cu);       /* 0x0B581C, 0x0B5820 */
        }
        d0b = (uint8_t)(d0b + 0x3Cu);           /* 0x0B5822, 0x0B5826 */
    } else {
        if (d0b >= 0x5Au) {                     /* 0x0B5804, 0x0B5808 */
            d0b = (uint8_t)(d0b - 0x5Au);       /* 0x0B580A, 0x0B580E */
            while (d0b >= 0x3Cu) {              /* 0x0B5816, 0x0B581A */
                d0b = (uint8_t)(d0b - 0x3Cu);   /* 0x0B581C, 0x0B5820 */
            }
        }
        d0b = (uint8_t)(d0b + 0x3Cu);           /* 0x0B5822, 0x0B5826 */
    }
    goto done_57de;

L_0B5810:
    /* Dead code at 0x0B5810..0x0B5814 behind 0x0B580E bra.b $b5816; reachable only via MODE=seg injection. */
    d0b = (uint8_t)(d0b + 0x3Cu);               /* 0x0B5810, 0x0B5814 */

done_57de:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    wr8(m, a0 + 0xD8u, d0b);                    /* 0x0B5858 move.b d0, $d8(a0) */
    if (entry_pc == 0x000B5810u) {
        r->pc = 0x000B585Cu;
        return 0;
    }
    r->a[7] += 4u;                              /* 0x0B585C rts */
    return 0;
}

int Pb_0B5096(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0, a4;
    uint16_t state;
    int cpu_active = 0;
    int rc;

    if (r->pc == 0x000B5700u || r->pc == 0x000B570Cu) {
        return sub_0B56CC(m, r);
    }
    if (r->pc == 0x000B5768u || r->pc == 0x000B5774u) {
        return sub_0B5726(m, r);
    }
    if (r->pc == 0x000B5810u) {
        return sub_0B57DE(m, r);
    }

    if (rd8(m, 0x0040AFE5u) == 2u) {            /* 0x0B5096..0x0B509E */
        cpu_active = 1;
    } else if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 1u) { /* 0x0B50A2..0x0B50B6 */
        cpu_active = 1;
    }
    if (!cpu_active) {                          /* 0x0B50B8 jmp $b04ca.l */
        return Pb_0B04CA(m, r);
    }

    wr8(m, 0x0041F831u, 0u);                    /* 0x0B50BE clr.b $41f831.l */
    wr8(m, 0x0041F832u, 0u);                    /* 0x0B50C4 clr.b $41f832.l */
    if (rd16(m, 0x0041F772u) != 2u) {           /* 0x0B50CA..0x0B50D2 */
        return Pb_0B04CA(m, r);
    }

    save_sp = r->a[7] - 20u;                    /* 0x0B50D4 movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    a0 = r->a[0];
    a4 = r->a[4];

    push_long(m, r, 0x000B50DCu);               /* 0x0B50D8 bsr.w $b58ac */
    sub_0B58AC(m, r);

    state = rd16(m, a0 + 0xA0u);                /* 0x0B50DC move.w $a0(a0), d0 */
    r->d[0] = set_word(r->d[0], state);
    r->a[1] = rd32(m, 0x000B50FAu + (uint32_t)(int32_t)(int16_t)state * 4u); /* 0x0B50E0 */

    switch (r->a[1]) {                          /* 0x0B50E4..0x0B50E8 nop ; nop ; jmp (a1) */
    case 0x000B510Eu: {
        uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041DFF0u : 0x0041CFF0u;
        uint32_t a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
        uint16_t d0w = 0x007Fu;                 /* 0x0B5132 move.w #$7f, d0 */
        do {                                    /* 0x0B5136..0x0B5146 */
            wr32(m, a1 + 0u, 0u); wr32(m, a1 + 4u, 0u); wr32(m, a1 + 8u, 0u); wr32(m, a1 + 12u, 0u);
            wr32(m, a2 + 0u, 0u); wr32(m, a2 + 4u, 0u); wr32(m, a2 + 8u, 0u); wr32(m, a2 + 12u, 0u);
            a1 += 16u;
            a2 += 16u;
            d0w = (uint16_t)(d0w - 1u);
        } while (d0w != 0xFFFFu);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[1] = a1;
        r->a[2] = a2;
        wr16(m, a0 + 0xA2u, 0u);                /* 0x0B50EA */
        wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u)); /* 0x0B50EE */
        break;
    }
    case 0x000B514Cu: {
        uint16_t mode = rd16(m, 0x0041F76Eu);
        int flip = ((rd8(m, 0x0041F838u) & 0x02u) != 0u);
        uint32_t a2, a3, a1;
        uint16_t d1w, d3w;
        uint8_t d0b, d2b;

        if (mode == 0u) {
            a2 = flip ? 0x001170C0u : 0x001172BCu;
        } else if (mode == 1u) {
            a2 = flip ? 0x00180404u : 0x00180600u;
        } else {
            a2 = flip ? 0x001540E4u : 0x001542E0u;
        }

        a3 = rd32(m, 0x000B5AACu + (uint32_t)rd8(m, a0 + 0xD6u) * 4u); /* 0x0B51AC..0x0B51B8 */
        a3 = rd32(m, a3 + (uint32_t)rd8(m, a0 + 0xD0u) * 4u); /* 0x0B51BC..0x0B51C2 */
        d1w = rd8(m, a3++);                     /* 0x0B51C6..0x0B51C8 */
        d2b = rd8(m, a3++);                     /* 0x0B51CA */
        wr16(m, a0 + 0xB4u, (uint16_t)rd8(m, a3++)); /* 0x0B51CC..0x0B51D0 */
        d0b = rd8(m, a3++);                     /* 0x0B51D4 */
        d3w = rd16(m, a0 + 0xA2u);              /* 0x0B51D6 */
        if (d3w == d1w) {                       /* 0x0B51DA..0x0B51DC */
            r->d[0] = (uint32_t)d0b;
            r->d[1] = (uint32_t)d1w;
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            r->d[3] = set_word(r->d[3], d3w);
            r->a[2] = a2;
            r->a[3] = a3;
            wr16(m, a0 + 0xA2u, 0u);            /* 0x0B50EA */
            wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
            break;
        }
        d0b = rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d3w * 2u); /* 0x0B51E0 */
        {
            int16_t off = (int16_t)((int16_t)(int8_t)(d0b + 0x3Cu) << 4); /* 0x0B51E4..0x0B51EC */
            a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041DFF0u : 0x0041CFF0u;
            a1 += (uint32_t)(int32_t)off;       /* 0x0B5204 */
        }
        d1w = (uint16_t)(rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d3w * 2u + 1u) - 1u); /* 0x0B5206..0x0B520C */
        r->d[0] = (uint32_t)d0b;
        r->d[1] = (uint32_t)d1w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->d[3] = set_word(r->d[3], d3w);
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[3] = a3;

        do {
            uint32_t save_inner = r->a[7] - 20u; /* 0x0B5210 movem.l d0-d2/a1-a2, -(a7) */
            uint32_t ray;
            uint16_t step = 0u;
            int hit = 0;

            r->a[7] = save_inner;
            wr32(m, save_inner + 0u, r->d[0]);
            wr32(m, save_inner + 4u, r->d[1]);
            wr32(m, save_inner + 8u, r->d[2]);
            wr32(m, save_inner + 12u, a1);
            wr32(m, save_inner + 16u, a2);

            wr8(m, a1, (uint8_t)r->d[0]);       /* 0x0B5214 */
            ray = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(int8_t)r->d[0] * 4u); /* 0x0B5216..0x0B521C */
            for (;;) {
                uint16_t cell_off = rd16(m, ray); /* 0x0B5220 */
                if ((int16_t)cell_off < 0) {    /* 0x0B5222 bmi.w $b5320 */
                    break;
                }
                a3 = a4 + (uint32_t)(int32_t)(int16_t)cell_off; /* 0x0B5226..0x0B5228 */
                if ((rd8(m, a3) & 0x80u) != 0u) { /* 0x0B522A */
                    hit = 1;
                    break;
                }
                step = (uint16_t)(step + 1u);   /* 0x0B5230 */
                ray += 8u;                      /* 0x0B5234 */
            }
            if (!hit) {                         /* 0x0B5320..0x0B5336 */
                wr8(m, a1 + 1u, 0u);
                wr16(m, a1 + 2u, 0u);
                wr32(m, a1 + 4u, 0u);
                wr32(m, a1 + 8u, 0u);
                wr32(m, a1 + 12u, 0u);
            } else {
                uint8_t target_col = rd8(m, a3 + 2u);
                uint16_t slot_off;
                uint32_t a2b;
                if (target_col == 0x21u) {      /* 0x0B523C..0x0B524A */
                    wr8(m, a1 + 1u, 3u);
                } else if (rd8(m, a0 + 2u) != target_col) { /* 0x0B524C..0x0B525C */
                    wr8(m, a1 + 1u, 2u);
                } else {
                    wr8(m, a1 + 1u, 1u);        /* 0x0B525E */
                }
                wr16(m, a1 + 6u, rd16(m, ray + 6u)); /* 0x0B5264 */
                wr16(m, a1 + 8u, rd16(m, ray)); /* 0x0B526A */
                wr8(m, a1 + 4u, (uint8_t)((((uint16_t)rd8(m, a3 + 5u) << 4) + rd8(m, a3 + 4u)) & 0xFFu)); /* 0x0B526E..0x0B5278 */

                if (mode == 0u) {               /* 0x0B527C..0x0B52DC */
                    a2b = flip ? 0x00132308u : 0x00132504u;
                } else if (mode == 1u) {
                    a2b = flip ? 0x001A4DDCu : 0x001A4FD8u;
                } else {
                    a2b = flip ? 0x00167B9Cu : 0x00167D98u;
                }
                a2b = rd32(m, a2b + (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a1) * 4u); /* 0x0B52DC..0x0B52E4 */
                a2b += (uint32_t)(int32_t)(int16_t)(10u * step); /* 0x0B52E6..0x0B52EC */
                slot_off = rd16(m, a2b);        /* 0x0B52EE..0x0B52F2 */
                wr16(m, a1 + 10u, slot_off);
                a2b = a4 + (uint32_t)(int32_t)(int16_t)slot_off; /* 0x0B52F4..0x0B52F6 */
                wr8(m, a1 + 5u, (uint8_t)((((uint16_t)rd8(m, a2b + 5u) << 4) + rd8(m, a2b + 4u)) & 0xFFu)); /* 0x0B52F8..0x0B5302 */
            }

            r->d[0] = rd32(m, save_inner + 0u); /* 0x0B5306 movem.l (a7)+, d0-d2/a1-a2 */
            r->d[1] = rd32(m, save_inner + 4u);
            r->d[2] = rd32(m, save_inner + 8u);
            a1 = rd32(m, save_inner + 12u);
            a2 = rd32(m, save_inner + 16u);
            r->a[7] = save_inner + 20u;

            a1 += 0x10u;                        /* 0x0B530A */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[2]); /* 0x0B5310 add.b d2, d0 */
            d1w = (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0B5312 dbra d1, $b5210 */
            r->d[1] = set_word(r->d[1], d1w);
        } while (d1w != 0xFFFFu);

        r->a[3] = a3;
        wr16(m, a0 + 0xA2u, (uint16_t)(rd16(m, a0 + 0xA2u) + 1u)); /* 0x0B5316 */
        break;
    }
    case 0x000B5338u: {
        if (rd16(m, a0 + 0xA2u) == 0u) {       /* 0x0B5338..0x0B533C */
            uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041DFF0u : 0x0041CFF0u;
            uint32_t a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
            wr32(m, a0 + 0xA8u, a1);           /* 0x0B5362 */
            wr32(m, a0 + 0xACu, a2);           /* 0x0B5366 */
            wr16(m, a0 + 0xB0u, 0x007Fu);       /* 0x0B536A */
            wr16(m, a0 + 0xA6u, 0u);            /* 0x0B5370 */
            wr16(m, a0 + 0xA4u, 0u);            /* 0x0B5374 */
            wr8(m, a0 + 0xD9u, 0u);             /* 0x0B5378 */
            wr8(m, a0 + 0xDAu, 0x40u);          /* 0x0B537C */
            wr16(m, a0 + 0xA2u, (uint16_t)(rd16(m, a0 + 0xA2u) + 1u)); /* 0x0B5382 */
            r->a[1] = a1;
            r->a[2] = a2;
            break;
        }
        wr16(m, a0 + 0xB2u, 0u);                /* 0x0B538C */
        {
            uint32_t a1 = rd32(m, a0 + 0xA8u);  /* 0x0B5390 */
            uint32_t a2 = rd32(m, a0 + 0xACu);  /* 0x0B5394 */
            uint32_t a3 = r->a[3];
            uint16_t d0w = rd16(m, a0 + 0xB0u); /* 0x0B5398 */
            uint16_t d1w;
            uint16_t d2w = (uint16_t)r->d[2];

            for (;;) {
                d1w = 0u;                       /* 0x0B539C clr.w d1 */
                if (rd8(m, a1 + 1u) != 0u && (rd32(m, a1 + 4u) != 0u || rd32(m, a1 + 8u) != 0u)) {
                    d1w = 1u;                   /* 0x0B53B4 */
                    if (rd8(m, a0 + 0xD7u) == 0u) { /* 0x0B53B8..0x0B53D4 */
                        d2w = (d2w & 0xFF00u) | rd8(m, a1 + 5u);
                    } else if (rd8(m, a0 + 0xD7u) == 1u) {
                        d2w = (d2w & 0xFF00u) | rd8(m, a1 + 4u);
                    } else {
                        d2w = rd16(m, a1 + 4u);
                    }
                    a3 = a1;                    /* 0x0B53D8 */
                }
            advance_outer:
                a1 += 0x10u;                    /* 0x0B53DA */
                if (d0w == 0u) {                /* 0x0B53E0..0x0B53E4 subi.w #1, d0 ; bcs $b5548 */
                    d0w = 0xFFFFu;
                    wr16(m, a0 + 0xA2u, 0u);    /* 0x0B5548 -> 0x0B50EA */
                    wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
                    break;
                }
                d0w = (uint16_t)(d0w - 1u);
                {
                    uint16_t b2 = (uint16_t)(rd16(m, a0 + 0xB2u) + 1u); /* 0x0B53E8 */
                    wr16(m, a0 + 0xB2u, b2);
                    d2w = b2;                   /* 0x0B53EE move.w $b2(a0), d2 */
                    if (d2w >= rd16(m, a0 + 0xB4u)) { /* 0x0B53F2..0x0B53F6 */
                        wr32(m, a0 + 0xA8u, a1); /* 0x0B53F8 */
                        wr32(m, a0 + 0xACu, a2); /* 0x0B53FC */
                        wr16(m, a0 + 0xB0u, d0w); /* 0x0B5400 */
                        break;
                    }
                }
                if (d1w == 0u) {                /* 0x0B5408 */
                    continue;
                }
                if (rd8(m, a1 + 1u) == 0u || (rd32(m, a1 + 4u) == 0u && rd32(m, a1 + 8u) == 0u)) {
                    a1 += 0x10u;                /* 0x0B544E */
                    if (d0w == 0u) {            /* 0x0B5454..0x0B5458 */
                        d0w = 0xFFFFu;
                        wr16(m, a0 + 0xA2u, 0u);
                        wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
                        break;
                    }
                    d0w = (uint16_t)(d0w - 1u);
                    {
                        uint16_t b2 = (uint16_t)(rd16(m, a0 + 0xB2u) + 1u); /* 0x0B545C */
                        wr16(m, a0 + 0xB2u, b2);
                        d2w = b2;               /* 0x0B5462 */
                        if (d2w >= rd16(m, a0 + 0xB4u)) { /* 0x0B5466..0x0B546A */
                            wr32(m, a0 + 0xA8u, a1);
                            wr32(m, a0 + 0xACu, a2);
                            wr16(m, a0 + 0xB0u, d0w);
                            break;
                        }
                    }
                } else {
                    int same = 0;
                    if (rd8(m, a0 + 0xD7u) == 0u) { /* 0x0B5422..0x0B5446 */
                        same = (rd8(m, a1 + 5u) == (uint8_t)d2w);
                    } else if (rd8(m, a0 + 0xD7u) == 1u) {
                        same = (rd8(m, a1 + 4u) == (uint8_t)d2w);
                    } else {
                        same = (rd16(m, a1 + 4u) == d2w);
                    }
                    if (same) {
                        d1w = (uint16_t)(d1w + 1u); /* 0x0B5448 */
                        goto advance_outer;
                    }
                }

                d1w = (uint16_t)((d1w >> 1) << 4); /* 0x0B546C..0x0B546E */
                a3 += (uint32_t)(int32_t)(int16_t)d1w; /* 0x0B5470 */
                if (rd8(m, a3 + 1u) == 0u) {    /* 0x0B5472 */
                    continue;
                }
                if (rd8(m, a3 + 1u) == 1u) {    /* 0x0B547C */
                    wr16(m, a0 + 0xA4u, (uint16_t)(rd16(m, a0 + 0xA4u) + 1u)); /* 0x0B5484 */
                }
                wr32(m, a2 + 0u, rd32(m, a3 + 0u)); /* 0x0B548A..0x0B5498 */
                wr32(m, a2 + 4u, rd32(m, a3 + 4u));
                wr32(m, a2 + 8u, rd32(m, a3 + 8u));
                wr32(m, a2 + 12u, rd32(m, a3 + 12u));

                if (rd8(m, a3 + 1u) == 3u) {    /* 0x0B549E */
                    uint8_t cand = rd8(m, a3);  /* 0x0B54B0 */
                    uint8_t cur = rd8(m, a0 + 0xDAu); /* 0x0B54B2 */
                    uint8_t a1b = cand, a2b = cur;
                    wr8(m, a0 + 0xD9u, (uint8_t)(rd8(m, a0 + 0xD9u) + 1u)); /* 0x0B54A6 */
                    if (cur != 0x40u) {         /* 0x0B54BA */
                        if ((a1b & 0x80u) == 0u) { /* 0x0B54C0 */
                            if ((a2b & 0x80u) != 0u) a2b = (uint8_t)(-a2b);
                        } else if ((a2b & 0x80u) != 0u) { /* 0x0B54D8 */
                            a1b = (uint8_t)(-a1b);
                            a2b = (uint8_t)(-a2b);
                        } else {
                            a1b = (uint8_t)(-a1b);
                        }
                        if (a1b < a2b) {        /* 0x0B54D2..0x0B54D4 */
                            wr8(m, a0 + 0xDAu, cand); /* 0x0B5502 */
                        }
                    } else {
                        wr8(m, a0 + 0xDAu, cand); /* 0x0B5502 */
                    }
                    wr8(m, a2 + 2u, 0u);        /* 0x0B5514 */
                } else if (rd8(m, a3 + 1u) == 1u) { /* 0x0B550C */
                    uint32_t sp_f = r->a[7] - 24u; /* 0x0B551A movem.l d0/a0-a4, -(a7) */
                    uint16_t slot_off;
                    r->a[7] = sp_f;
                    wr32(m, sp_f + 0u, set_word(r->d[0], d0w));
                    wr32(m, sp_f + 4u, a0);
                    wr32(m, sp_f + 8u, a1);
                    wr32(m, sp_f + 12u, a2);
                    wr32(m, sp_f + 16u, a3);
                    wr32(m, sp_f + 20u, a4);

                    slot_off = rd16(m, a2 + 0x0Au); /* 0x0B551E */
                    r->d[0] = set_word(r->d[0], d0w);
                    r->d[1] = set_word(r->d[1], slot_off);
                    r->d[2] = set_word(r->d[2], d2w);
                    r->a[2] = a4 + (uint32_t)(int32_t)(int16_t)slot_off; /* 0x0B5522..0x0B5524 */
                    r->a[0] = a0;
                    r->a[1] = a1;
                    r->a[3] = a3;
                    r->a[4] = a4;
                    push_long(m, r, 0x000B552Cu); /* 0x0B5526 jsr $b1518.l */
                    sub_0B1518(m, r);

                    r->d[0] = rd32(m, sp_f + 0u); /* 0x0B552C movem.l (a7)+, d0/a0-a4 */
                    a0 = rd32(m, sp_f + 4u);
                    a1 = rd32(m, sp_f + 8u);
                    a2 = rd32(m, sp_f + 12u);
                    a3 = rd32(m, sp_f + 16u);
                    a4 = rd32(m, sp_f + 20u);
                    r->a[7] = sp_f + 24u;
                    wr8(m, a2 + 2u, rd8(m, 0x0041F826u)); /* 0x0B5530 */
                } else {
                    wr8(m, a2 + 2u, 0u);        /* 0x0B5514 */
                }
                a2 += 0x10u;                    /* 0x0B5538 */
                wr16(m, a0 + 0xA6u, (uint16_t)(rd16(m, a0 + 0xA6u) + 1u)); /* 0x0B553E */
            }
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->a[1] = a1;
            r->a[2] = a2;
            r->a[3] = a3;
        }
        break;
    }
    case 0x000B554Cu: {
        r->a[0] = a0;
        if (rd8(m, a0 + 0xD9u) != 0u) {        /* 0x0B554C..0x0B5550 */
            wr8(m, a0 + 0xA6u, rd8(m, a0 + 0xDAu)); /* 0x0B5552 */
        } else if (rd16(m, a0 + 0xA4u) != 0u) { /* 0x0B555A..0x0B555E */
            push_long(m, r, 0x000B5566u);       /* 0x0B5562 bsr.w $b5578 -> $b5614 */
            sub_0B5614(m, r);
        } else {
            push_long(m, r, 0x000B556Cu);       /* 0x0B5568 bsr.w $b569e */
            sub_0B569E(m, r);
        }
        push_long(m, r, 0x000B5570u);           /* 0x0B556C bsr.w $b578e */
        sub_0B578E(m, r);
        push_long(m, r, 0x000B5574u);           /* 0x0B5570 bsr.w $b57de */
        sub_0B57DE(m, r);
        wr16(m, a0 + 0xA2u, 0u);                /* 0x0B5574 -> 0x0B50EA */
        wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u));
        break;
    }
    case 0x000B5870u: {
        uint8_t cur = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u); /* 0x0B5870..0x0B5878 */
        uint8_t tgt = (uint8_t)(rd8(m, a0 + 0xA6u) + 0x40u); /* 0x0B5874..0x0B587C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | cur;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | tgt;
        if (cur == tgt) {                       /* 0x0B5880..0x0B5882 */
            wr8(m, 0x0041F832u, (uint8_t)(rd8(m, 0x0041F832u) | 0x10u)); /* 0x0B589A */
        } else if (cur < tgt) {                 /* 0x0B5884 */
            wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) | 0x08u)); /* 0x0B5890 */
        } else {
            wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) | 0x04u)); /* 0x0B5886 */
        }
        r->a[0] = a0;
        r->a[4] = a4;
        push_long(m, r, 0x000B58A8u);           /* 0x0B58A2 jsr $b04ca.l */
        if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
        break;
    }
    default:
        return -1;
    }

    r->a[0] = rd32(m, save_sp + 0u);            /* 0x0B50F4 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u + 4u;               /* 0x0B50F8 rts */
    return 0;
}
