/* ROM 0x0B032C: Handle grid pop/drop cascade and sound trigger during shot resolution. */
#include "pb_auto.h"

/* 0x0B4CBE (no capture reaches it yet, not counted) */
static int pb_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1 = (uint16_t)(int16_t)(int8_t)(r->d[1] & 0xFFu); /* 0x0B4CC2 ext.w d1 */
    uint16_t d2 = (uint16_t)(int16_t)(int8_t)(r->d[2] & 0xFFu); /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);    /* 0x0B4CC6..0x0B4CC8 */

    push_long(m, r, r->d[5]);                       /* 0x0B4CBE movem.l d5, -(a7) */
    d2 = (uint16_t)((d2 * (uint16_t)d5) + d1);      /* 0x0B4CCE..0x0B4CD0 */
    d2 = (uint16_t)(d2 << 4);                       /* 0x0B4CD2 lsl.w #$4, d2 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)d2; /* 0x0B4CD4..0x0B4CD6 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[1] = set_word(r->d[1], d1);
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* 0x0B1494 (no capture reaches it yet, not counted) */
static int pb_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t d0 = (int16_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0B14C2 ext.w d0 */
    uint8_t col_off, row_off, col, row;

    r->a[7] -= 12u;                                 /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, a1);

    int odd = ((rd8(m, a1 + 5u) & 1u) != 0u);
    int flip = ((rd8(m, 0x0041F838u) & 2u) != 0u);
    if (!flip ? odd : !odd) {                       /* 0x0B1498..0x0B14B2 */
        tbl = 0x000B1500u;                          /* 0x0B14BC lea.l $b1500.l, a2 */
    } else {
        tbl = 0x000B150Cu;                          /* 0x0B14B4 lea.l $b150c.l, a2 */
    }
    col_off = rd8(m, tbl + (uint32_t)(d0 * 2));     /* 0x0B14C4 move.b (a2, d0.w * 2), d1 */
    row_off = rd8(m, tbl + (uint32_t)(d0 * 2 + 1)); /* 0x0B14C8 move.b $1(a2, d0.w * 2), d2 */
    col = (uint8_t)(col_off + rd8(m, a1 + 4u));     /* 0x0B14CC add.b $4(a1), d1 */
    row = (uint8_t)(row_off + rd8(m, a1 + 5u));     /* 0x0B14D0 add.b $5(a1), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | row;

    if (row >= 0x0Fu || (int8_t)col < 0 || col >= rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        r->a[2] = tbl;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 move.b #$ff, d1 */
    } else {
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        if (pb_0B4CBE(m, r) < 0) return -1;
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* 0x0B18CE (no capture reaches it yet, not counted) */
static int pb_0B18CE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = 5u;

    r->a[7] -= 24u;                                 /* 0x0B18CE movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    r->d[0] = set_word(r->d[0], d0);                /* 0x0B18D2 move.w #$5, d0 */
    for (;;) {
        push_long(m, r, 0x000B18DAu);               /* 0x0B18D6 bsr.w $b1494 */
        if (pb_0B1494(m, r) < 0) return -1;
        uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
        uint32_t a2 = r->a[2];
        if ((rd8(m, a2) & 0x80u) != 0u &&           /* 0x0B18DA btst.b #$7, (a2) */
            d1b != 0u && d1b != 0xFFu &&            /* 0x0B18E0..0x0B18E8 */
            (rd8(m, a2 + 1u) & 0x80u) == 0u) {      /* 0x0B18EA btst.b #$7, $1(a2) */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x40u)); /* 0x0B18F2 bset.b #$6, $1(a2) */
        }
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B18F8 dbra d0, $b18d6 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B18FC movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0B1900 rts */
    return 0;
}

/* 0x0B178E (no capture reaches it yet, not counted) */
static int pb_0B178E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint8_t d1b;

    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B1796 btst.b #$7, (a1) */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {            /* 0x0B179C..0x0B17AA */
                wr8(m, r->a[0] + 0u, 0u);           /* 0x0B17D0 clr.b (a0) */
                wr8(m, r->a[0] + 1u, 0u);           /* 0x0B17D2 clr.b $1(a0) */
            } else if (t == 0x20u) {                /* 0x0B17AE cmpi.b #$20, $2(a1) */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B17B6 bset.b #$7, $1(a1) */
            } else {
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu)); /* 0x0B17C2..0x0B17C8 */
            }
        }
        a1 += 0x10u;                                /* 0x0B17D6 adda.l #$10, a1 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B17DC dbra d0, $b1796 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                   /* 0x0B17E0 movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B17E2 move.w $41f788.l, d0 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) == 0x20u) { /* 0x0B17E8..0x0B17F4 */
            push_long(m, r, 0x000B17FAu);           /* 0x0B17F6 bsr.w $b18ce */
            if (pb_0B18CE(m, r) < 0) return -1;
        }
        a1 += 0x10u;                                /* 0x0B17FA adda.l #$10, a1 */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1800 dbra d0, $b17e8 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {                                      /* 0x0B1804..0x0B186A */
        int found = 0;
        a1 = r->a[4];                               /* 0x0B1804 movea.l a4, a1 */
        d0 = rd16(m, 0x0041F788u);                  /* 0x0B1806 move.w $41f788.l, d0 */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {  /* 0x0B180C..0x0B1820 */
                found = 1;
                break;
            }
            a1 += 0x10u;                            /* 0x0B1822 adda.l #$10, a1 */
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1828 dbra d0, $b180c */
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!found) {
            break;
        }
        a1 = r->a[4];                               /* 0x0B182E movea.l a4, a1 */
        d0 = rd16(m, 0x0041F788u);                  /* 0x0B1830 move.w $41f788.l, d0 */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1 + 1u) & 0x40u) != 0u) {  /* 0x0B1836..0x0B184A */
                wr8(m, a1, (uint8_t)(rd8(m, a1) & ~0x10u)); /* 0x0B184C bclr.b #$4, (a1) */
                wr8(m, a1 + 1u, (uint8_t)((rd8(m, a1 + 1u) | 0x80u) & ~0x40u)); /* 0x0B1850..0x0B1856 */
                push_long(m, r, 0x000B1860u);       /* 0x0B185C bsr.w $b18ce */
                if (pb_0B18CE(m, r) < 0) return -1;
            }
            a1 += 0x10u;                            /* 0x0B1860 adda.l #$10, a1 */
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1866 dbra d0, $b1836 */
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
    }

    d1b = 0u;                                       /* 0x0B186C clr.b d1 */
    a1 = r->a[4];                                   /* 0x0B186E movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B1870 move.w $41f788.l, d0 */
    for (;;) {
        if ((rd8(m, a1 + 1u) & 0x80u) == 0u) {      /* 0x0B1876 btst.b #$7, $1(a1) */
            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1880 bset.b #$4, (a1) */
            d1b = 1u;                               /* 0x0B1884 move.b #$1, d1 */
        }
        a1 += 0x10u;                                /* 0x0B1888 adda.l #$10, a1 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B188E dbra d0, $b1876 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, (r->d[1] & 0xFFFFFF00u) | d1b); /* 0x0B1892 movem.l d1, -(a7) */
    a1 = r->a[4];                                   /* 0x0B1896 movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                      /* 0x0B1898 move.w $41f788.l, d0 */
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B189E btst.b #$7, (a1) */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x3Fu)); /* 0x0B18A4..0x0B18AA */
        }
        a1 += 0x10u;                                /* 0x0B18B0 adda.l #$10, a1 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B18B6 dbra d0, $b189e */
        if (d0 == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = rd32(m, r->a[7]);                     /* 0x0B18BA movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->sr = (r->sr & ~1u) | (d1b != 0u ? 1u : 0u);  /* 0x0B18BE..0x0B18C8 */
    r->a[7] += 4u;                                  /* 0x0B18CC rts */
    return 0;
}

/* 0x0B1780 (no capture reaches it yet, not counted) */
static int pb_0B1780(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;                                 /* 0x0B1780 movem.l d0-d1/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);
    wr32(m, r->a[7] + 24u, r->a[4]);

    push_long(m, r, 0x000B1788u);                   /* 0x0B1784 bsr.w $b178e */
    if (pb_0B178E(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B1788 movem.l (a7)+, d0-d1/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[4] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                  /* 0x0B178C rts */
    return 0;
}

/* 0x0B1B6A (no capture reaches it yet, not counted) */
static int pb_0B1B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    for (;;) {                                      /* 0x0B1B72..0x0B1B7E */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x80u));
        a1 += 0x10u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                   /* 0x0B1B82 */
    d0 = rd16(m, 0x0041F788u);
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B1B8A btst.b #$7, (a1) */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {            /* 0x0B1B92..0x0B1BA0 */
                wr8(m, a1 + 0u, 0u);                /* 0x0B1C38 clr.b (a1) */
                wr8(m, a1 + 1u, 0u);                /* 0x0B1C3A clr.b $1(a1) */
            } else if (t != 0x20u) {                /* 0x0B1BA4 cmpi.b #$20, $2(a1) */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C30 */
            } else {
                int skip = 0;
                if (rd16(m, 0x0041F76Eu) == 2u &&   /* 0x0B1BAE */
                    (rd8(m, 0x0041F844u) & 2u) == 0u && /* 0x0B1BB8 */
                    rd8(m, a1 + 5u) < 2u) {         /* 0x0B1BC2 */
                    skip = 1;
                }
                if (!skip) {
                    wr8(m, 0x0041F826u, 0u);        /* 0x0B1BCC */
                    wr8(m, 0x0041F827u, 0u);        /* 0x0B1BD2 */
                    r->a[7] -= 16u;                 /* 0x0B1BD8 movem.l d0/a1-a3, -(a7) */
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, a1);
                    wr32(m, r->a[7] + 8u, r->a[2]);
                    wr32(m, r->a[7] + 12u, r->a[3]);
                    uint16_t dir = 5u;              /* 0x0B1BDC move.w #$5, d0 */
                    r->d[0] = set_word(r->d[0], dir);
                    for (;;) {
                        push_long(m, r, 0x000B1BE4u); /* 0x0B1BE0 bsr.w $b1494 */
                        if (pb_0B1494(m, r) < 0) return -1;
                        uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                        if (nb != 0u && nb != 0xFFu) {
                            if (nb == 0x20u) {
                                wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u)); /* 0x0B1BF6 */
                            } else {
                                wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) + 1u)); /* 0x0B1BFE */
                            }
                        }
                        dir = (uint16_t)(dir - 1u); /* 0x0B1C04 dbra d0, $b1be0 */
                        r->d[0] = set_word(r->d[0], dir);
                        if (dir == 0xFFFFu) {
                            break;
                        }
                    }
                    r->d[0] = rd32(m, r->a[7] + 0u); /* 0x0B1C08 movem.l (a7)+, d0/a1-a3 */
                    a1 = rd32(m, r->a[7] + 4u);
                    r->a[2] = rd32(m, r->a[7] + 8u);
                    r->a[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;

                    if (rd8(m, 0x0041F826u) == 0u) { /* 0x0B1C0C */
                        if (rd8(m, 0x0041F827u) == 0u) { /* 0x0B1C14 */
                            wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C1C */
                        }
                        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C30 */
                    } else if (rd8(m, 0x0041F827u) == 0u) { /* 0x0B1C22 */
                        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C2A */
                    }
                }
            }
        }
        a1 += 0x10u;                                /* 0x0B1C3E */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B1C44 dbra d0, $b1b8a */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    for (;;) {                                      /* 0x0B1C48..0x0B1CAA */
        int restarted = 0;
        a1 = r->a[4];
        d0 = rd16(m, 0x0041F788u);
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0);
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u &&
                (rd8(m, a1 + 1u) & 0x80u) == 0u &&
                (rd8(m, a1) & 0x10u) == 0u) {      /* 0x0B1C50..0x0B1C62 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C64 */
                r->a[7] -= 16u;                     /* 0x0B1C6A movem.l d0/a1-a3, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a1);
                wr32(m, r->a[7] + 8u, r->a[2]);
                wr32(m, r->a[7] + 12u, r->a[3]);
                uint16_t dir = 5u;                  /* 0x0B1C6E move.w #$5, d0 */
                r->d[0] = set_word(r->d[0], dir);
                for (;;) {
                    push_long(m, r, 0x000B1C76u);   /* 0x0B1C72 bsr.w $b1494 */
                    if (pb_0B1494(m, r) < 0) return -1;
                    uint8_t nb = (uint8_t)(r->d[1] & 0xFFu);
                    uint32_t a2 = r->a[2];
                    if (nb != 0u && nb != 0xFFu && nb == 0x20u &&
                        (rd8(m, a2 + 1u) & 0x80u) == 0u &&
                        (rd8(m, a2) & 0x10u) != 0u) { /* 0x0B1C76..0x0B1C94 */
                        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x10u)); /* 0x0B1C96 */
                    }
                    dir = (uint16_t)(dir - 1u);     /* 0x0B1C9A dbra d0, $b1c72 */
                    r->d[0] = set_word(r->d[0], dir);
                    if (dir == 0xFFFFu) {
                        break;
                    }
                }
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0B1C9E movem.l (a7)+, d0/a1-a3 */
                a1 = rd32(m, r->a[7] + 4u);
                r->a[2] = rd32(m, r->a[7] + 8u);
                r->a[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                restarted = 1;
                break;                              /* 0x0B1CA2 bra.b $b1c48 */
            }
            a1 += 0x10u;                            /* 0x0B1CA4 */
            r->a[1] = a1;
            d0 = (uint16_t)(d0 - 1u);               /* 0x0B1CAA */
            r->d[0] = set_word(r->d[0], d0);
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        if (!restarted) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0B1CAE rts */
    return 0;
}

/* 0x0B1B52 (no capture reaches it yet, not counted) */
static int pb_0B1B52(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0B1B52 cmpi.w #$1, $41f76c.l */
        r->a[7] -= 36u;                             /* 0x0B1B5C movem.l d0-d3/a0-a4, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->a[0]);
        wr32(m, r->a[7] + 20u, r->a[1]);
        wr32(m, r->a[7] + 24u, r->a[2]);
        wr32(m, r->a[7] + 28u, r->a[3]);
        wr32(m, r->a[7] + 32u, r->a[4]);

        push_long(m, r, 0x000B1B64u);               /* 0x0B1B60 bsr.w $b1b6a */
        if (pb_0B1B6A(m, r) < 0) return -1;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B1B64 movem.l (a7)+, d0-d3/a0-a4 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->a[0] = rd32(m, r->a[7] + 16u);
        r->a[1] = rd32(m, r->a[7] + 20u);
        r->a[2] = rd32(m, r->a[7] + 24u);
        r->a[3] = rd32(m, r->a[7] + 28u);
        r->a[4] = rd32(m, r->a[7] + 32u);
        r->a[7] += 36u;
    }
    r->a[7] += 4u;                                  /* 0x0B1B68 rts */
    return 0;
}

/* 0x0B206C (no capture reaches it yet, not counted) */
static int pb_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;

    push_long(m, r, r->d[4]);                       /* 0x0B206C movem.l d4, -(a7) */
    a2 = rd32(m, 0x0041F768u);                      /* 0x0B2070 movea.l $41f768.l, a2 */
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));             /* 0x0B2076 */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));             /* 0x0B2078 */
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));             /* 0x0B207E */
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));           /* 0x0B2084 */
    wr8(m, a2 + 6u, 0u);                            /* 0x0B208A */
    wr8(m, a2 + 7u, 0u);                            /* 0x0B208E */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B2092 */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B2096 */

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B209A */
        if (rd8(m, a1 + 2u) < 9u) {                 /* 0x0B20A0 */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));       /* 0x0B20A8 */
            wr8(m, a2 + 8u, 0u);                    /* 0x0B20AE */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {             /* 0x0B20B2 */
            uint8_t row = rd8(m, a1 + 5u);
            uint8_t col = rd8(m, a1 + 4u);
            uint8_t maxc = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
            int edge = 0;
            if (row == 0u) {
                edge = 1;
            } else {
                int odd_row = ((row & 1u) != 0u);
                int flipped = ((rd8(m, 0x0041F838u) & 2u) != 0u);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | maxc;
                if (!flipped ? odd_row : !odd_row) {
                    if (col == 0u || col == maxc) {
                        edge = 1;
                    }
                } else {
                    if (col == maxc) {
                        edge = 1;
                    }
                }
            }
            wr8(m, a1 + 2u, edge ? 0xFFu : 0u);     /* 0x0B2104 / 0x0B210C */
        } else {
            wr8(m, a1 + 2u, 0u);                    /* 0x0B210C */
        }
    } else {
        wr8(m, a1 + 2u, 0u);                        /* 0x0B210C */
    }

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B2112 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u));
    } else if ((rd8(m, a1) & 0x20u) != 0u) {        /* 0x0B2124 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u));
    } else if ((rd8(m, a1) & 0x08u) != 0u) {        /* 0x0B2136 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u));
    }

    wr8(m, a1 + 0u, 0u);                            /* 0x0B2144 */
    wr8(m, a1 + 1u, 0u);                            /* 0x0B2146 */
    wr8(m, a1 + 2u, 0u);                            /* 0x0B214A */

    r->d[4] = rd32(m, r->a[7]);                     /* 0x0B214E movem.l (a7)+, d4 */
    r->a[7] += 4u;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u); /* 0x0B215A */
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}

/* 0x0B1F9C (no capture reaches it yet, not counted) */
static int pb_0B1F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint32_t d1 = 0u;

    wr8(m, a0 + 0x5Eu, (uint8_t)((rd8(m, a0 + 0x5Eu) + 1u) & 7u)); /* 0x0B1F9C..0x0B1FA2 */
    a1 += (uint32_t)(int32_t)(int16_t)(d0 << 4);    /* 0x0B1FB2..0x0B1FB6 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;

    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1) & 0x10u) != 0u) { /* 0x0B1FBA..0x0B1FC6 */
            push_long(m, r, d1);                    /* 0x0B1FC8 movem.l d1, -(a7) */
            push_long(m, r, 0x000B1FD0u);           /* 0x0B1FCC bsr.w $b206c */
            if (pb_0B206C(m, r) < 0) return -1;
            d1 = rd32(m, r->a[7]);                  /* 0x0B1FD0 movem.l (a7)+, d1 */
            r->a[7] += 4u;
            uint32_t a2 = r->a[2];
            wr8(m, a2 + 3u, (uint8_t)(d1 & 0xFFu)); /* 0x0B1FD4 move.b d1, $3(a2) */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + 2u); /* 0x0B1FD8 addq.w #$2, d1 */
            r->d[1] = d1;
            uint8_t d3b = (uint8_t)(rd8(m, a0 + 0x5Eu) + 1u); /* 0x0B1FDA..0x0B1FDE */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            wr8(m, a2 + 5u, d3b);                   /* 0x0B1FE2 move.b d3, $5(a2) */
            if (rd8(m, a2 + 2u) != 0x20u) {         /* 0x0B1FE6 cmpi.b #$20, $2(a2) */
                wr16(m, a0 + 0x3Cu, (uint16_t)(rd16(m, a0 + 0x3Cu) + 1u)); /* 0x0B1FEE */
            }
            uint8_t hi = (uint8_t)((d1 >> 8) & 0x0Fu); /* 0x0B1FF8..0x0B1FFC */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | hi;
            wr8(m, a2 + 1u, (uint8_t)((rd8(m, a2 + 1u) & 0xF0u) | hi)); /* 0x0B1FF2..0x0B2000 */
        }
        a1 -= 0x10u;                                /* 0x0B2004 suba.l #$10, a1 */
        r->a[1] = a1;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B200A dbra d0, $b1fba */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0B200E rts */
    return 0;
}

/* ROM 0x0B0374: Scan active grid for bubbles below row 12; pop matching bubbles or count obstacles. */
static int pb_0B0374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint16_t d1 = (uint16_t)(d0 << 4);

    wr16(m, 0x0041F7CAu, 0u);
    wr16(m, 0x0041F7CCu, 0u);
    a2 += (uint32_t)(int32_t)(int16_t)d1;
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[2] = a2;

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {
            if (rd8(m, a2 + 5u) < 0x0Cu) {
                break;
            }
            uint8_t t = rd8(m, a2 + 2u);
            if (t != 0x20u) {
                if (t == 0x23u || (t >= 0x25u && t < 0x30u)) {
                    r->a[7] -= 12u;
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, r->a[1]);
                    wr32(m, r->a[7] + 8u, a2);
                    r->a[1] = a2;
                    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x10u));
                    push_long(m, r, 0x000B03CCu);
                    if (pb_0B206C(m, r) < 0) return -1;
                    wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
                    r->d[0] = rd32(m, r->a[7] + 0u);
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    a2 = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;
                } else {
                    wr16(m, 0x0041F7CCu, (uint16_t)(rd16(m, 0x0041F7CCu) + 1u));
                }
            }
        }
        a2 -= 0x10u;
        r->a[2] = a2;
        d0 = (uint16_t)(d0 - 1u);
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;
    return 0;
}

int Pb_0B032C(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F772u) == 2u) {               /* 0x0B032C cmpi.w #$2, $41f772.l */
        push_long(m, r, 0x000B033Cu);               /* 0x0B0338 bsr.w $b0374 */
        if (pb_0B0374(m, r) < 0) return -1;
        if (rd16(m, 0x0041F7CAu) != 0u) {           /* 0x0B033C tst.w $41f7ca.l */
            push_long(m, r, 0x000B0348u);           /* 0x0B0344 bsr.w $b1780 */
            if (pb_0B1780(m, r) < 0) return -1;
            push_long(m, r, 0x000B034Cu);           /* 0x0B0348 bsr.w $b1b52 */
            if (pb_0B1B52(m, r) < 0) return -1;
            push_long(m, r, 0x000B0350u);           /* 0x0B034C bsr.w $b1f9c */
            if (pb_0B1F9C(m, r) < 0) return -1;
            push_long(m, r, 0x000B0354u);           /* 0x0B0350 bsr.w $b0374 */
            if (pb_0B0374(m, r) < 0) return -1;
        }
        if (rd16(m, 0x0041F7CCu) != 0u) {           /* 0x0B0354 tst.w $41f7cc.l */
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x01u)); /* 0x0B035C */
            push_word(m, r, 0x0009u);               /* 0x0B0364 move.w #$9, -(a7) */
            push_long(m, r, 0x000B036Eu);           /* 0x0B0368 jsr $3c72.l */
            if (Pb_003C72(m, r) < 0) return -1;
            r->a[7] += 2u;                          /* 0x0B036E lea.l $2(a7), a7 */
        }
    }
    r->a[7] += 4u;                                  /* 0x0B0372 rts */
    return 0;
}
