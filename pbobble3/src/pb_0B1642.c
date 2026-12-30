/* ROM 0x0B1642: flood-fill connected same-color bubbles starting at slot A2; if 3 or more match, mark them for popping (bit 5 of byte 0). */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];             /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];             /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);                   /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                           /* 0x0B4CBE movem.l d5, -(a7) */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                         /* 0x0B4CD2 lsl.w #4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                         /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell A2 in direction D0.w around A1, returning type byte in D1.b (0xFF if OOB). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t col, row;

    push_long(m, r, r->a[1]);                           /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B1498..0x0B14A0 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                     /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    col = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u)); /* 0x0B14C4, 0x0B14CC */
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u)); /* 0x0B14C8, 0x0B14D0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && col >= 0 && (uint8_t)col < rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        push_long(m, r, 0x000B14EEu);                   /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                              /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;      /* 0x0B14F6 move.b #$ff, d1 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0B14FE rts */
    return 0;
}

/* ROM 0x0B174C: mark unvisited same-color neighbors around bubble slot A1 with bit 6 of byte 1. */
static int sub_0B174C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w;

    r->a[7] = sp - 24u;                                 /* 0x0B174C movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    d0w = 5u;                                           /* 0x0B1750 move.w #$5, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        uint8_t d1b;
        push_long(m, r, 0x000B1758u);                   /* 0x0B1754 bsr.w $b1494 */
        sub_0B1494(m, r);
        d1b = (uint8_t)r->d[1];
        if (d1b != 0u && d1b < 0x10u) {                 /* 0x0B1758..0x0B1760 */
            if (rd8(m, r->a[2] + 2u) == d1b) {          /* 0x0B1762..0x0B1766 */
                if ((rd8(m, r->a[2] + 1u) & 0x80u) == 0u) { /* 0x0B1768..0x0B176E */
                    wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) | 0x40u)); /* 0x0B1770 bset #$6, $1(a2) */
                }
            }
        }
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B1776 dbra d0, $b1754 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B177A movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                  /* 0x0B177E rts */
    return 0;
}

int Pb_0B1642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t d0w;

    r->a[7] = sp - 12u;                                 /* 0x0B1642 movem.l a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    a1 = r->a[4];                                       /* 0x0B1646 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B1648 move.w $41f788.l, d0 */
    for (;;) {                                          /* 0x0B164E..0x0B1660 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & (uint8_t)~0x80u)); /* 0x0B164E bclr #7, $1(a1) */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & (uint8_t)~0x40u)); /* 0x0B1654 bclr #6, $1(a1) */
        a1 += 0x10u;                                    /* 0x0B165A adda.l #$10, a1 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B1660 dbra d0, $b164e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->d[0] = set_word(r->d[0], d0w);

    a1 = r->a[2];                                       /* 0x0B1664 movea.l a2, a1 */
    r->a[1] = a1;
    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u));          /* 0x0B1666 bset #1, (a1) */
    wr8(m, a1 + 6u, 0u);                                /* 0x0B166A clr.b $6(a1) */
    wr8(m, a1 + 7u, 0u);                                /* 0x0B166E clr.b $7(a1) */
    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1672 bset #7, $1(a1) */
    wr8(m, 0x0041F826u, 1u);                            /* 0x0B1678 move.b #1, $41f826.l */
    push_long(m, r, 0x000B1684u);                       /* 0x0B1680 bsr.w $b174c */
    sub_0B174C(m, r);

    for (;;) {                                          /* 0x0B1684..0x0B170C */
        int found = 0;
        a1 = r->a[4];                                   /* 0x0B1684 movea.l a4, a1 */
        d0w = rd16(m, 0x0041F788u);                     /* 0x0B1686 move.w $41f788.l, d0 */
        for (;;) {                                      /* 0x0B168C..0x0B16A2 */
            if ((rd8(m, a1 + 1u) & 0x80u) == 0u && (rd8(m, a1 + 1u) & 0x40u) != 0u) {
                found = 1;                              /* 0x0B169A bne.b $b16a8 */
                break;
            }
            a1 += 0x10u;                                /* 0x0B169C adda.l #$10, a1 */
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0B16A2 dbra d0, $b168c */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        if (!found) {
            break;                                      /* 0x0B16A6 bra.b $b1710 */
        }

        wr8(m, 0x0041F827u, rd8(m, 0x0041F826u));       /* 0x0B16A8 move.b $41f826, $41f827 */
        a1 = r->a[4];                                   /* 0x0B16B2 movea.l a4, a1 */
        d0w = rd16(m, 0x0041F788u);                     /* 0x0B16B4 move.w $41f788.l, d0 */
        {
            uint8_t d1b = rd8(m, r->a[0] + 2u);         /* 0x0B16BA move.b $2(a0), d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            for (;;) {                                  /* 0x0B16BE..0x0B16FC */
                if ((rd8(m, a1 + 1u) & 0x80u) == 0u     /* 0x0B16BE..0x0B16C4 */
                    && (rd8(m, a1 + 1u) & 0x40u) != 0u  /* 0x0B16C6..0x0B16CC */
                    && rd8(m, a1 + 2u) == d1b) {        /* 0x0B16CE..0x0B16D2 */
                    wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u)); /* 0x0B16D4 bset #1, (a1) */
                    wr8(m, a1 + 6u, 0u);                /* 0x0B16D8 clr.b $6(a1) */
                    wr8(m, a1 + 7u, 0u);                /* 0x0B16DC clr.b $7(a1) */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B16E0 bset #7, $1(a1) */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & (uint8_t)~0x40u)); /* 0x0B16E6 bclr #6, $1(a1) */
                    wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B16EC addq.b #1, $41f826 */
                    r->a[1] = a1;
                    r->d[0] = set_word(r->d[0], d0w);
                    push_long(m, r, 0x000B16F6u);       /* 0x0B16F2 bsr.w $b174c */
                    sub_0B174C(m, r);
                }
                a1 += 0x10u;                            /* 0x0B16F6 adda.l #$10, a1 */
                d0w = (uint16_t)(d0w - 1u);             /* 0x0B16FC dbra d0, $b16be */
                if (d0w == 0xFFFFu) {
                    break;
                }
            }
        }
        d0w = (uint16_t)((d0w & 0xFF00u) | rd8(m, 0x0041F826u)); /* 0x0B1700 move.b $41f826, d0 */
        if ((uint8_t)d0w == rd8(m, 0x0041F827u)) {      /* 0x0B1706..0x0B170C cmp.b $41f827, d0 ; bne $b1684 */
            break;
        }
    }

    a1 = r->a[4];                                       /* 0x0B1710 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B1712 move.w $41f788.l, d0 */
    for (;;) {                                          /* 0x0B1718..0x0B1742 */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & (uint8_t)~0x80u)); /* 0x0B1718 bclr #7, $1(a1) */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & (uint8_t)~0x40u)); /* 0x0B171E bclr #6, $1(a1) */
        if (rd8(m, 0x0041F826u) >= 3u && (rd8(m, a1) & 0x02u) != 0u) { /* 0x0B1724..0x0B1732 */
            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x20u));  /* 0x0B1734 bset #5, (a1) */
        }
        wr8(m, a1, (uint8_t)(rd8(m, a1) & (uint8_t)~0x02u)); /* 0x0B1738 bclr #1, (a1) */
        a1 += 0x10u;                                    /* 0x0B173C adda.l #$10, a1 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B1742 dbra d0, $b1718 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B1746 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x0B174A rts */
    return 0;
}
