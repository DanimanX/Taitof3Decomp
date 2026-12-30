/* ROM 0x0A875E: process pending attack garbage queue +0x80/+0x82(A0) into opponent attack queue via 0x0A88DE and clear flags when queue drains. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance PRNG state at A5-0x250A (x = x*7 + 5) and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7 + 5); /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0A7CFC: pick random valid color index (1..8) in D1.b using Pb_0B4C5A and mode-specific color mask tables. */
static int sub_0A7CFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint32_t a0;
    uint16_t mode;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x0A7CFC movem.l d0/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A7D00..0x0A7D0C */
    if (mode == 1u) {
        /* 0x0A7D44 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(rd16(m, 0x0040B05Cu) << 3);
        if (rd8(m, 0x0040AFD0u) != 0u) {
            d0w = (uint16_t)(d0w + 4u);
        }
        a0 = rd32(m, 0x000A7DAEu + (uint32_t)(int32_t)(int16_t)d0w);
        d0w = (uint16_t)(rd16(m, 0x0041F77Eu) * 5u + rd16(m, 0x0041F780u));
        push_long(m, r, r->d[1]);
        d1w = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w);
        if ((uint8_t)d1w == 0xFFu) {
            r->d[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            push_long(m, r, 0x000A7D9Eu);
            if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
            d1w = (uint16_t)((r->d[1] & 0xFFFF0000u) | (uint8_t)(r->d[0] & 7u));
            goto done_color;
        }
        a0 = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d1w << 3);
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    } else if (mode == 3u) {                        /* 0x0A7D0C..0x0A7D1E */
        d0w = (uint16_t)(rd16(m, 0x0041F776u) << 3);
        a0 = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)d0w;
    } else {
        a0 = 0x000A8042u;                           /* 0x0A7D16 */
    }

    for (;;) {
        r->a[0] = a0;
        push_long(m, r, 0x000A7D34u);               /* 0x0A7D2E jsr $b4c5a.l */
        if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
        d1w = (uint16_t)(r->d[0] & 7u);             /* 0x0A7D34..0x0A7D36 */
        if (rd8(m, a0 + (uint32_t)d1w) != 0u) {     /* 0x0A7D3A..0x0A7D3E */
            break;
        }
    }

done_color:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(d1w + 1u); /* 0x0A7DA4 */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A7DA8 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u + 4u;                    /* 0x0A7DAC rts */
    return 0;
}

static void scan_grid_half(const f3mem_t *m, f3regs_t *r, uint32_t a1_start,
                           uint32_t a2_base, uint16_t d0_start, int upper_half)
{
    uint8_t f838 = rd8(m, 0x0041F838u);
    uint8_t stride = rd8(m, 0x0041F828u);
    int16_t step = (int16_t)((uint16_t)stride << 4);
    uint32_t a1 = a1_start;
    uint16_t d0w;

    for (d0w = d0_start; d0w < 8u; d0w++) {
        uint32_t cur = a1;
        push_long(m, r, a1);                        /* 0x0A8926 / 0x0A89C8 movem.l a1,-(a7) */
        for (;;) {
            uint8_t b5 = rd8(m, cur + 5u);
            uint8_t b2 = rd8(m, cur + 2u);
            int branch_a = ((f838 & 2u) == 0u) ? ((b5 & 1u) == 0u) : ((b5 & 1u) != 0u);
            if (upper_half) {
                branch_a = !branch_a;
            }
            if (branch_a) {
                if (b2 != 0u) {
                    break;
                }
                wr8(m, a2_base + d0w, b5);
            } else {
                uint32_t adj;
                uint8_t b2_adj;
                if (b2 != 0u && b2 != 0xFFu) {
                    break;
                }
                adj = upper_half ? (cur - 0x10u) : (cur + 0x10u);
                b2_adj = rd8(m, adj + 2u);
                if (b2_adj != 0u && b2_adj != 0xFFu) {
                    break;
                }
                wr8(m, a2_base + d0w, 0xFFu);
            }
            if (b5 == 0u) {
                break;
            }
            cur -= (uint32_t)(int32_t)step;
        }
        a1 = rd32(m, r->a[7]);                      /* 0x0A899E / 0x0A8A40 movem.l (a7)+,a1 */
        r->a[7] += 4u;
        a1 += 0x10u;
    }
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
}

static void pick_slot_idx(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                          uint16_t d0w, int wrap_mod7)
{
    uint32_t a1 = a0 + 0x90u;
    uint16_t d1w = 6u;
    uint32_t s;

    if (wrap_mod7) {
        s = r->a[7] - 8u;                           /* 0x0A8AFE movem.l d1/a1,-(a7) */
        r->a[7] = s;
        wr32(m, s + 0u, r->d[1]);
        wr32(m, s + 4u, r->a[1]);
    } else {
        s = r->a[7] - 12u;                          /* 0x0A8B50 movem.l d0-d1/a1,-(a7) */
        r->a[7] = s;
        wr32(m, s + 0u, r->d[0]);
        wr32(m, s + 4u, r->d[1]);
        wr32(m, s + 8u, r->a[1]);
    }

    for (;;) {
        if (rd8(m, a1 + d0w) == 0u) {
            wr8(m, a0 + 0x98u, (uint8_t)d0w);
            goto pop_ret;
        }
        d0w = (uint16_t)(d0w + 1u);
        if (wrap_mod7 && d0w >= 7u) {
            d0w = 0u;
        }
        if (d1w-- == 0u) {
            break;
        }
    }

    push_long(m, r, a1);                            /* 0x0A8B26 / 0x0A8B70 movem.l a1,-(a7) */
    for (d1w = 0u; d1w < 7u; d1w++) {
        wr8(m, a1 + d1w, 0u);
    }
    r->a[7] += 4u;
    wr8(m, a0 + 0x97u, (uint8_t)((rd8(m, a0 + 0x97u) + 1u) & 1u));
    wr8(m, a0 + 0x98u, 0u);
    d0w = 0u;

pop_ret:
    if (wrap_mod7) {
        r->d[1] = rd32(m, s + 0u);
        r->a[1] = rd32(m, s + 4u);
        r->a[7] = s + 8u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    } else {
        r->d[0] = rd32(m, s + 0u);
        r->d[1] = rd32(m, s + 4u);
        r->a[1] = rd32(m, s + 8u);
        r->a[7] = s + 12u;
    }
}

static int pick_attack_color(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                             uint32_t tbl_addr, int check_10, uint8_t *out_color)
{
    uint32_t s = r->a[7] - 8u;                      /* movem.l d1/a1,-(a7) */
    uint8_t idx = rd8(m, a0 + 0x98u);
    uint8_t row = rd8(m, a0 + 0x97u);
    uint8_t c;

    r->a[7] = s;
    wr32(m, s + 0u, r->d[1]);
    wr32(m, s + 4u, r->a[1]);

    wr8(m, a0 + 0x90u + idx, 1u);
    c = rd8(m, tbl_addr + ((uint32_t)row << 3) + idx);

    r->d[1] = rd32(m, s + 0u);
    r->a[1] = rd32(m, s + 4u);
    r->a[7] = s + 8u;

    if (check_10 && c == 0x10u) {
        int rc;
        push_long(m, r, r->d[1]);                   /* 0x0A8E4C movem.l d1,-(a7) */
        push_long(m, r, 0x000A8E56u);               /* 0x0A8E50 jsr $a7cfc.l */
        if ((rc = sub_0A7CFC(m, r)) < 0) return rc;
        *out_color = (uint8_t)(r->d[1] & 0xFFu);
        r->d[1] = rd32(m, r->a[7]);                 /* 0x0A8E58 movem.l (a7)+,d1 */
        r->a[7] += 4u;
    } else {
        *out_color = c;
    }
    return 0;
}

/* ROM 0x0A88DE: enqueue D1.w attack bubbles into opponent drop queue 0x41F768 from available columns. */
static int sub_0A88DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a2 = 0x0041CDD0u;
    uint32_t a1;
    uint16_t d1w, d0w;
    uint8_t d1b;
    uint32_t save_a123, save_d1, save_a1;
    int rc;

    save_a123 = sp - 12u;                           /* 0x0A88DE movem.l a1-a3,-(a7) */
    wr32(m, save_a123 + 0u, r->a[1]);
    wr32(m, save_a123 + 4u, r->a[2]);
    wr32(m, save_a123 + 8u, r->a[3]);

    save_d1 = save_a123 - 4u;                       /* 0x0A88E2 movem.l d1,-(a7) */
    wr32(m, save_d1, r->d[1]);
    r->a[7] = save_d1;

    wr32(m, a2 + 0u, 0xFFFFFFFFu);                  /* 0x0A88EC..0x0A8902 */
    wr32(m, a2 + 4u, 0xFFFFFFFFu);
    wr32(m, a2 + 8u, 0xFFFFFFFFu);
    wr32(m, a2 + 12u, 0xFFFFFFFFu);

    a1 = a4;                                        /* 0x0A890A */
    d1w = rd16(m, 0x0041F788u);                     /* 0x0A890C */
    d1b = (uint8_t)((uint8_t)d1w - rd8(m, 0x0041F828u)); /* 0x0A8912 */
    d1w = (uint16_t)(((d1w & 0xFF00u) | d1b) + 1u); /* 0x0A8918 */
    d1w = (uint16_t)(d1w << 4);                     /* 0x0A891C */
    a1 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x0A891E */

    save_a1 = save_d1 - 4u;                         /* 0x0A8920 movem.l a1,-(a7) */
    wr32(m, save_a1, a1);
    r->a[7] = save_a1;

    scan_grid_half(m, r, a1, a2, 0u, 0);            /* 0x0A8924..0x0A89B0 */
    a1 = rd32(m, save_a1);                          /* 0x0A89B4 */
    r->a[7] = save_d1;

    scan_grid_half(m, r, a1 + 0x10u, a2 + 8u, 1u, 1); /* 0x0A89B8..0x0A8A52 */

    d1w = (uint16_t)rd32(m, save_d1);               /* 0x0A8A56 movem.l (a7)+,d1 */
    r->a[7] = save_a123;
    r->a[1] = rd32(m, save_a123 + 0u);              /* 0x0A8A5A movem.l (a7)+,a1-a3 */
    r->a[2] = rd32(m, save_a123 + 4u);
    r->a[3] = rd32(m, save_a123 + 8u);
    r->a[7] = sp;

    r->a[7] = save_a123;                            /* 0x0A8A5E movem.l a1-a3,-(a7) */
    wr32(m, save_a123 + 0u, r->a[1]);
    wr32(m, save_a123 + 4u, r->a[2]);
    wr32(m, save_a123 + 8u, r->a[3]);

    d1w = (uint16_t)(d1w - 1u);                     /* 0x0A8A62 subi.w #$1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    wr32(m, a2 + 0x10u, rd32(m, a2 + 0u));          /* 0x0A8A6C..0x0A8A7C */
    wr32(m, a2 + 0x14u, rd32(m, a2 + 4u));
    wr32(m, a2 + 0x18u, rd32(m, a2 + 8u));
    wr32(m, a2 + 0x1Cu, rd32(m, a2 + 12u));

    d0w = (uint16_t)r->d[0];
    for (;;) {
        uint32_t opp = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x00413510u : 0x00413410u;
        uint8_t opp_ch = rd8(m, opp + 0x3Fu);
        uint8_t d3b, d2b;
        uint16_t d3w;

        a1 = rd32(m, 0x0041F768u);                  /* 0x0A8A82 */
        r->a[1] = a1;

        if (opp_ch == 2u || (opp_ch >= 6u && opp_ch <= 9u)) { /* 0x0A8AAC..0x0A8AD8 */
            uint32_t s = r->a[7] - 12u;
            r->a[7] = s;
            wr32(m, s + 0u, r->d[1]);
            wr32(m, s + 4u, a1);
            wr32(m, s + 8u, a2);
            push_long(m, r, 0x000A8AEAu);           /* 0x0A8AE4 jsr $f1e.l */
            sub_000F1E(m, r);
            r->d[1] = rd32(m, s + 0u);
            a1 = rd32(m, s + 4u);
            a2 = rd32(m, s + 8u);
            r->a[7] = s + 12u;
            d0w = (uint16_t)(r->d[0] & 0x0Fu);      /* 0x0A8AEE */
            while (d0w >= 7u) {                     /* 0x0A8AF2..0x0A8AFC */
                d0w = (uint16_t)(d0w - 7u);
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            pick_slot_idx(m, r, a0, d0w, 1);        /* 0x0A8AFE..0x0A8B4A */
            d0w = (uint16_t)r->d[0];
        } else if (opp_ch == 3u) {                  /* 0x0A8ACC..0x0A8AD0 */
            pick_slot_idx(m, r, a0, 0u, 0);         /* 0x0A8B50..0x0A8B94 */
            d0w = (uint16_t)r->d[0];
        } else {
            uint32_t s = r->a[7] - 12u;
            r->a[7] = s;
            wr32(m, s + 0u, r->d[1]);
            wr32(m, s + 4u, a1);
            wr32(m, s + 8u, a2);
            push_long(m, r, 0x000A8BA4u);           /* 0x0A8B9E jsr $f1e.l */
            sub_000F1E(m, r);
            r->d[1] = rd32(m, s + 0u);
            a1 = rd32(m, s + 4u);
            a2 = rd32(m, s + 8u);
            r->a[7] = s + 12u;
            d0w = (uint16_t)r->d[0];
        }

        d3b = 0u;                                   /* 0x0A8BA8 */
        for (;;) {
            d0w &= 7u;                              /* 0x0A8BAA */
            d2b = rd8(m, a2 + d0w);                 /* 0x0A8BAE */
            if (d2b != 0xFFu) {                     /* 0x0A8BB2 */
                break;
            }
            d3b = (uint8_t)(d3b + 1u);              /* 0x0A8BBE */
            r->d[4] = set_word(r->d[4], (uint16_t)(d0w + 8u)); /* 0x0A8BB8..0x0A8BBA */
            d2b = rd8(m, a2 + (uint32_t)(d0w + 8u)); /* 0x0A8BC2 */
            if (d2b != 0xFFu) {                     /* 0x0A8BC6 */
                d0w = (uint16_t)(d0w + 8u);         /* 0x0A8BE0 */
                break;
            }
            d0w = (uint16_t)(d0w + 1u);             /* 0x0A8BCE */
            d3b = (uint8_t)(d3b + 1u);              /* 0x0A8BD2 */
            if (d3b == 0x10u) {                     /* 0x0A8BD6 */
                /* 0x0A8E7C */
                d1w = (uint16_t)(d1w + 1u);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xFFu;
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | 0x10u;
                r->a[1] = rd32(m, save_a123 + 0u);
                r->a[2] = rd32(m, save_a123 + 4u);
                r->a[3] = rd32(m, save_a123 + 8u);
                r->a[7] = sp + 4u;
                return 0;
            }
        }

        wr8(m, a2 + d0w, 0xFFu);                    /* 0x0A8BE4 */
        wr32(m, a1 + 0u, 0u);                       /* 0x0A8BEA..0x0A8BF4 */
        wr32(m, a1 + 4u, 0u);
        wr32(m, a1 + 8u, 0u);
        wr32(m, a1 + 12u, 0u);

        d3w = (uint16_t)((uint16_t)(uint8_t)d0w << 1); /* 0x0A8BF8..0x0A8C02 */
        r->d[3] = (uint32_t)d3w;
        wr16(m, a1 + 0x0Cu, rd16(m, 0x000A8E88u + (uint32_t)d3w)); /* 0x0A8BFC..0x0A8C04 */
        wr16(m, a1 + 0x0Eu, 0x00E0u);               /* 0x0A8C0A */
        wr8(m, a1 + 5u, d2b);                       /* 0x0A8C10 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ((uint8_t)d0w & 7u)); /* 0x0A8C14 */
        wr8(m, a1 + 4u, (uint8_t)d0w);              /* 0x0A8C18 */
        wr8(m, a1 + 0u, 0x88u);                     /* 0x0A8C1C */
        wr8(m, a1 + 8u, 0x7Fu);                     /* 0x0A8C20 */
        wr8(m, a1 + 0x0Au, 0xFFu);                  /* 0x0A8C26 */

        push_long(m, r, a1);                        /* 0x0A8C2C movem.l a1,-(a7) */
        opp_ch = rd8(m, opp + 0x3Fu);               /* 0x0A8C30..0x0A8C48 */
        a1 = rd32(m, r->a[7]);                      /* 0x0A8C4C movem.l (a7)+,a1 */
        r->a[7] += 4u;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | opp_ch;
        r->a[1] = a1;
        r->a[2] = a2;

        if (opp_ch == 8u || opp_ch == 9u || opp_ch == 6u || opp_ch == 7u || opp_ch == 3u || opp_ch == 2u) {
            uint8_t out_c;
            uint32_t tbl = (opp_ch == 8u) ? 0x000A8D60u :
                           (opp_ch == 9u) ? 0x000A8DACu :
                           (opp_ch == 6u) ? 0x000A8D14u :
                           (opp_ch == 7u) ? 0x000A8CC8u :
                           (opp_ch == 3u) ? 0x000A8E3Cu : 0x000A8DF8u;
            if ((rc = pick_attack_color(m, r, a0, tbl, opp_ch != 3u, &out_c)) < 0) return rc;
            r->d[0] = (uint32_t)out_c;
            d0w = (uint16_t)out_c;
            wr8(m, a1 + 2u, out_c);                 /* 0x0A8E62 */
        } else if (opp_ch == 1u) {
            d0w = (uint16_t)((d0w & 0xFF00u) | 0x24u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr8(m, a1 + 2u, 0x24u);                 /* 0x0A8E5E..0x0A8E62 */
        } else {
            uint8_t out_c;
            push_long(m, r, r->d[1]);               /* 0x0A8E4C movem.l d1,-(a7) */
            push_long(m, r, 0x000A8E56u);           /* 0x0A8E50 jsr $a7cfc.l */
            if ((rc = sub_0A7CFC(m, r)) < 0) return rc;
            out_c = (uint8_t)(r->d[1] & 0xFFu);
            r->d[1] = rd32(m, r->a[7]);             /* 0x0A8E58 movem.l (a7)+,d1 */
            r->a[7] += 4u;
            d0w = (uint16_t)((d0w & 0xFF00u) | out_c);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr8(m, a1 + 2u, out_c);                 /* 0x0A8E62 */
        }

        wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0A8E66 */
        wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0A8E6E */

        d1w = (uint16_t)(d1w - 1u);                 /* 0x0A8E78 dbra d1,$a8a82 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    d1w = (uint16_t)(d1w + 1u);                     /* 0x0A8E7C addi.w #$1,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = rd32(m, save_a123 + 0u);              /* 0x0A8E80 movem.l (a7)+,a1-a3 */
    r->a[2] = rd32(m, save_a123 + 4u);
    r->a[3] = rd32(m, save_a123 + 8u);
    r->a[7] = sp + 4u;                              /* 0x0A8E84 rts */
    return 0;
}

int Pb_0A875E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint32_t save_sp = sp - 20u;
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    r->a[7] = save_sp;                              /* 0x0A875E movem.l a0-a4,-(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0A8762..0x0A876A */
        a2 = 0x00413510u;                           /* 0x0A876C */
    } else {
        a2 = 0x00413410u;                           /* 0x0A8774 */
    }

    if ((rd8(m, 0x0041F83Bu) & 0x10u) != 0u) {      /* 0x0A877A..0x0A8782 */
        if ((rd8(m, 0x0041F83Bu) & 0x08u) != 0u) {  /* 0x0A887C..0x0A8884 */
            goto drain_check;                       /* 0x0A8888 bra.b $a8894 */
        }
        goto dispatch_attack;                       /* 0x0A8884 beq.w $a87c6 */
    }

    if ((rd8(m, 0x0041F83Bu) & 0x04u) == 0u ||      /* 0x0A8786..0x0A878E */
        (rd8(m, 0x0041F838u) & 0x08u) != 0u) {      /* 0x0A8792..0x0A879A */
        goto check_bit4_drain;
    }

    {
        uint16_t add80 = rd16(m, a0 + 0x80u);       /* 0x0A879E */
        uint32_t sum = (uint32_t)rd16(m, a0 + 0x82u) + (uint32_t)add80; /* 0x0A87A2 */
        d1w = add80;
        if (sum > 0xFFFFu) {                        /* 0x0A87A6 bcc.b $a87b2 */
            wr16(m, a0 + 0x82u, 0xFFFFu);           /* 0x0A87A8 */
            d1w = 0xFFFFu;                          /* 0x0A87AE */
        } else {
            wr16(m, a0 + 0x82u, (uint16_t)sum);
        }
        wr16(m, a0 + 0x80u, 0u);                    /* 0x0A87B2 */
        if (rd16(m, a0 + 0x82u) == 0u) {            /* 0x0A87B6..0x0A87BA */
            r->d[1] = set_word(r->d[1], d1w);
            goto check_bit4_drain;
        }
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x10u)); /* 0x0A87BE bset.b #$4 */
    }

dispatch_attack:
    if (rd16(m, a0 + 0x82u) < 7u) {                 /* 0x0A87C6..0x0A87CC */
        if (rd8(m, a2 + 0x3Fu) == 5u) {             /* 0x0A87CE..0x0A87D4 */
            d1w = 0u;                               /* 0x0A87D6 */
            goto finish_add;
        }
        r->d[1] = (uint32_t)rd16(m, a0 + 0x82u);    /* 0x0A87DC..0x0A87DE */
        d1w = (uint16_t)r->d[1];
        wr16(m, a0 + 0x82u, 0u);                    /* 0x0A87E2 */
    } else {
        d1w = 7u;                                   /* 0x0A87E8 */
        wr16(m, a0 + 0x82u, (uint16_t)(rd16(m, a0 + 0x82u) - 7u)); /* 0x0A87EC */
        {
            uint8_t ch = rd8(m, a2 + 0x3Fu);        /* 0x0A87F2..0x0A880A */
            if (ch == 8u || ch == 4u || ch == 5u) {
                d1w = 0u;                           /* 0x0A880C */
                wr8(m, 0x0041F847u, (uint8_t)(rd8(m, 0x0041F847u) | 0x04u)); /* 0x0A880E */
                goto check_56;                      /* 0x0A8816 */
            }
        }
    }

    wr16(m, a0 + 0xCCu, d1w);                       /* 0x0A8824 */
    if (d1w >= 7u) {                                /* 0x0A8828..0x0A882C */
        uint32_t s = r->a[7] - 8u;                  /* 0x0A882E movem.l d0-d1,-(a7) */
        r->a[7] = s;
        wr32(m, s + 0u, r->d[0]);
        wr32(m, s + 4u, set_word(r->d[1], d1w));
        r->d[0] = set_word(r->d[0], ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 1u : 0u); /* 0x0A8832..0x0A8840 */
        r->d[1] = set_word(r->d[1], 4u);            /* 0x0A8844 */
        push_long(m, r, 0x000A884Eu);               /* 0x0A8848 jsr $8c8ca.l */
        if ((rc = Pb_08C8CA(m, r)) < 0) return rc;
        r->d[0] = rd32(m, s + 0u);                  /* 0x0A884E movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, s + 4u);
        r->a[7] = s + 8u;
        d1w = (uint16_t)r->d[1];
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
    push_long(m, r, 0x000A8858u);                   /* 0x0A8852 jsr $a88de.l */
    if ((rc = sub_0A88DE(m, r)) < 0) return rc;
    d1w = (uint16_t)r->d[1];

check_56:
    {
        uint8_t s56 = rd8(m, a0 + 0x56u);           /* 0x0A8858..0x0A8866 */
        if (s56 >= 5u || s56 < 2u) {
            wr8(m, a0 + 0x56u, 5u);                 /* 0x0A8868 */
        }
    }

finish_add:
    wr16(m, a0 + 0x82u, (uint16_t)(rd16(m, a0 + 0x82u) + d1w)); /* 0x0A886E */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x08u)); /* 0x0A8872 */
    r->d[1] = set_word(r->d[1], d1w);

check_bit4_drain:
    if ((rd8(m, 0x0041F83Bu) & 0x10u) == 0u) {      /* 0x0A888A..0x0A8892 */
        goto done;
    }

drain_check:
    {
        uint32_t a1 = rd32(m, save_sp + 12u);       /* 0x0A8894 movea.l a3,a1 */
        uint16_t d0w = rd16(m, 0x0041F7B2u);        /* 0x0A8896 */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                            /* 0x0A889C */
            d0w = (uint16_t)(d0w - 1u);             /* 0x0A889E */
            for (;;) {
                uint8_t b = rd8(m, a1);             /* 0x0A88A2 */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | (b & 0x88u);
                if ((b & 0x88u) == 0x88u) {         /* 0x0A88A4..0x0A88AC */
                    r->d[0] = set_word(r->d[0], d0w);
                    r->a[1] = a1;
                    goto done;
                }
                a1 += 0x10u;                        /* 0x0A88AE */
                d0w = (uint16_t)(d0w - 1u);         /* 0x0A88B4 dbra d0,$a88a2 */
                if (d0w == 0xFFFFu) {
                    break;
                }
            }
            r->d[0] = set_word(r->d[0], d0w);
            r->a[1] = a1;
        }
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) & ~0x08u)); /* 0x0A88B8 */
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) & ~0x10u)); /* 0x0A88C0 */
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) & ~0x04u)); /* 0x0A88C8 */
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x40u));  /* 0x0A88D0 */
    }

done:
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0A88D8 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0A88DC rts */
    return 0;
}
