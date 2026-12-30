/* ROM 0x0B554C: CPU opponent AI aim selection, angular jitter, and post-aim delay epilogue (exits at 0x0B50F4). */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0B5614: choose target angle from matching cluster candidates with max +2 score and min +6 distance. */
static int sub_0B5614(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B5614..0x0B5624 */
    uint16_t cnt = rd16(m, a0 + 0xA6u);             /* 0x0B562A move.w $a6(a0), d0 */
    uint16_t d0w, d1w;
    uint8_t d2b = (uint8_t)r->d[2];
    uint8_t d3b = (uint8_t)r->d[3];

    if (cnt == 0u) {                                /* 0x0B562E beq.w $b5698 */
        wr8(m, a0 + 0xA6u, 0u);                     /* 0x0B5698 clr.b $a6(a0) */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[1] = a1;
        r->a[7] += 4u;                              /* 0x0B569C rts */
        return 0;
    }

    d0w = (uint16_t)(cnt - 1u);                     /* 0x0B5632 subi.w #$1, d0 */
    d3b = rd8(m, a1 + 2u);                          /* 0x0B5636..0x0B5640 move.b $2(a1), d3 */
    a1 += 0x10u;                                    /* 0x0B5644 adda.l #$10, a1 */
    while (d0w != 0u) {                             /* 0x0B564A dbra d0, $b5638 */
        d0w = (uint16_t)(d0w - 1u);
        d2b = rd8(m, a1 + 2u);                      /* 0x0B5638 move.b $2(a1), d2 */
        if (d2b > d3b) {                            /* 0x0B563C..0x0B563E cmp.b d2, d3 ; bcc.b $b5644 */
            d3b = d2b;                              /* 0x0B5640 */
        }
        a1 += 0x10u;
    }

    a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B564E..0x0B565E */
    d0w = (uint16_t)(rd16(m, a0 + 0xA6u) - 1u);     /* 0x0B5664..0x0B5668 */
    d1w = 0x1000u;                                  /* 0x0B566C move.w #$1000, d1 */
    do {                                            /* 0x0B5670..0x0B568E */
        d2b = rd8(m, a1 + 2u);
        if (d2b == d3b) {
            uint16_t dist = rd16(m, a1 + 6u);       /* 0x0B5678 move.w $6(a1), d2 */
            r->d[2] = set_word(r->d[2], dist);
            if (dist <= d1w) {                      /* 0x0B567C..0x0B567E cmp.w d2, d1 ; bcs.b $b5688 */
                d1w = dist;                         /* 0x0B5680 */
                wr8(m, a0 + 0xA6u, rd8(m, a1));     /* 0x0B5684 move.b (a1), $a6(a0) */
            }
        } else {
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        }
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    if (d1w == 0x1000u) {                           /* 0x0B5692..0x0B5696 */
        wr8(m, a0 + 0xA6u, 0u);                     /* 0x0B5698 clr.b $a6(a0) */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B569C rts */
    return 0;
}

/* ROM 0x0B56CC: scan candidate list forward for highest/lowest row in positive-angle half. */
static int sub_0B56CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
    uint16_t d0w = rd16(m, a0 + 0xA6u);
    uint8_t d1b = (uint8_t)r->d[1];
    uint8_t d3b = (uint8_t)r->d[3];

    r->a[1] = a1;
    if (d0w == 0u) {                                /* 0x0B56E2..0x0B56E6 */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[7] += 4u;
        return 0;
    }
    d0w = (uint16_t)(d0w - 1u);                     /* 0x0B56E8 */
    do {
        uint32_t d2;
        if ((rd8(m, a1) & 0x80u) == 0u) {           /* 0x0B56EC..0x0B56F0 btst.b #7, (a1) ; beq $b5724 */
            break;
        }
        d2 = (uint32_t)(rd8(m, a1 + 5u) >> 4);      /* 0x0B56F2..0x0B56F8 */
        if (rd8(m, a0 + 0xD5u) != 0u) {             /* 0x0B56FA */
            if (d1b < (uint8_t)d2) {                /* 0x0B5700..0x0B5702 */
                d1b = (uint8_t)d2;                  /* 0x0B5716 */
                d3b = rd8(m, a1);                   /* 0x0B5718 */
            }
        } else {
            if (d1b >= (uint8_t)d2) {               /* 0x0B5712..0x0B5714 */
                d1b = (uint8_t)d2;
                d3b = rd8(m, a1);
            }
        }
        r->d[2] = d2;
        a1 += 0x10u;                                /* 0x0B571A */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B5720 dbra */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B5724 rts */
    return 0;
}

/* ROM 0x0B5726: scan candidate list backward for highest/lowest row in negative-angle half. */
static int sub_0B5726(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u;
    uint16_t d0w = rd16(m, a0 + 0xA6u);
    uint8_t d1b = (uint8_t)r->d[1];
    uint8_t d3b = (uint8_t)r->d[3];

    if (d0w == 0u) {                                /* 0x0B573C..0x0B5740 */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }
    a1 += (uint32_t)(int32_t)(int16_t)((uint16_t)(d0w - 1u) << 4); /* 0x0B5744..0x0B574A */
    d0w = (uint16_t)(rd16(m, a0 + 0xA6u) - 1u);     /* 0x0B574C..0x0B5750 */
    do {
        uint32_t d2;
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B5754..0x0B5758 btst.b #7, (a1) ; bne $b578c */
            break;
        }
        d2 = (uint32_t)(rd8(m, a1 + 5u) >> 4);      /* 0x0B575A..0x0B5760 */
        if (rd8(m, a0 + 0xD5u) != 0u) {             /* 0x0B5762 */
            if (d1b < (uint8_t)d2) {
                d1b = (uint8_t)d2;
                d3b = rd8(m, a1);
            }
        } else {
            if (d1b >= (uint8_t)d2) {
                d1b = (uint8_t)d2;
                d3b = rd8(m, a1);
            }
        }
        r->d[2] = d2;
        a1 -= 0x10u;                                /* 0x0B5782 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B5788 dbra */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B578C rts */
    return 0;
}

/* ROM 0x0B569E: pick fallback aim angle from forward/backward candidate scans. */
static int sub_0B569E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;      /* 0x0B569E move.b #$20, d1 */
    if (rd8(m, a0 + 0xD2u) == 0u) {                 /* 0x0B56A2..0x0B56A6 */
        push_long(m, r, 0x000B56ACu);               /* 0x0B56A8 bsr.w $b56cc */
        sub_0B56CC(m, r);
        push_long(m, r, 0x000B56B0u);               /* 0x0B56AC bsr.w $b5726 */
        sub_0B5726(m, r);
    } else {
        push_long(m, r, 0x000B56B6u);               /* 0x0B56B2 bsr.w $b5726 */
        sub_0B5726(m, r);
        push_long(m, r, 0x000B56BAu);               /* 0x0B56B6 bsr.w $b56cc */
        sub_0B56CC(m, r);
    }
    if ((uint8_t)r->d[1] == 0x20u) {                /* 0x0B56BA..0x0B56BE */
        wr8(m, a0 + 0xA6u, 0u);                     /* 0x0B56C0 */
    } else {
        wr8(m, a0 + 0xA6u, (uint8_t)r->d[3]);       /* 0x0B56C6 */
    }
    r->a[7] += 4u;                                  /* 0x0B56CA rts */
    return 0;
}

/* ROM 0x0B578E: apply random angular jitter A0+0xD1 to target angle A0+0xA6 clamped to [-0x3C, +0x3C] when 0x40AFE5==0. */
static int sub_0B578E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d3b, d1b;

    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0B578E..0x0B5794 */
        r->a[7] += 4u;
        return 0;
    }
    d3b = rd8(m, a0 + 0xA6u);                       /* 0x0B5798 move.b $a6(a0), d3 */
    if (d3b != 0u) {                                /* 0x0B579C beq.b $b57d8 */
        push_long(m, r, 0x000B57A4u);               /* 0x0B579E jsr $f1e.l */
        sub_000F1E(m, r);
        d1b = rd8(m, a0 + 0xD1u);                   /* 0x0B57A4 move.b $d1(a0), d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                            /* 0x0B57A8 beq.w $b57dc */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            r->a[7] += 4u;
            return 0;
        }
        if ((r->d[0] & 0x01u) == 0u) {              /* 0x0B57AC..0x0B57B0 */
            d3b = (uint8_t)(d3b + d1b);             /* 0x0B57B2 */
            if ((d3b & 0x80u) == 0u && d3b >= 0x3Cu) { /* 0x0B57B4..0x0B57BE */
                d3b = 0x3Cu;                        /* 0x0B57C0 */
            }
        } else {
            d3b = (uint8_t)(d3b - d1b);             /* 0x0B57C6 */
            if ((d3b & 0x80u) != 0u && d3b < 0xC4u) { /* 0x0B57C8..0x0B57D2 */
                d3b = 0xC4u;                        /* 0x0B57D4 */
            }
        }
    }
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    wr8(m, a0 + 0xA6u, d3b);                        /* 0x0B57D8 */
    r->a[7] += 4u;                                  /* 0x0B57DC rts */
    return 0;
}

/* ROM 0x0B57DE: compute random post-aim delay A0+0xD8 based on AI difficulty A0+0xD3. */
static int sub_0B57DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d3b = rd8(m, a0 + 0xD3u);
    uint8_t d0b;

    push_long(m, r, 0x000B57E4u);                   /* 0x0B57DE jsr $f1e.l */
    sub_000F1E(m, r);
    d0b = (uint8_t)r->d[0];

    if (d3b == 0u) {                                /* 0x0B57E4..0x0B5828 */
        while (d0b >= 0x1Eu) d0b = (uint8_t)(d0b - 0x1Eu);
    } else if (d3b == 1u) {                         /* 0x0B57EC..0x0B5836 */
        while (d0b >= 0x28u) d0b = (uint8_t)(d0b - 0x28u);
        d0b = (uint8_t)(d0b + 0x14u);
    } else if (d3b == 2u) {                         /* 0x0B57F4..0x0B5848 */
        while (d0b >= 0x32u) d0b = (uint8_t)(d0b - 0x32u);
        d0b = (uint8_t)(d0b + 0x1Eu);
    } else if (d3b == 3u) {                         /* 0x0B57FC..0x0B5816 */
        while (d0b >= 0x3Cu) d0b = (uint8_t)(d0b - 0x3Cu);
        d0b = (uint8_t)(d0b + 0x3Cu);
    } else {                                        /* 0x0B5804..0x0B5826 */
        if (d0b >= 0x5Au) {
            d0b = (uint8_t)(d0b - 0x5Au);
            while (d0b >= 0x3Cu) d0b = (uint8_t)(d0b - 0x3Cu);
        }
        d0b = (uint8_t)(d0b + 0x3Cu);
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    wr8(m, a0 + 0xD8u, d0b);                        /* 0x0B5858 move.b d0, $d8(a0) */
    r->a[7] += 4u;                                  /* 0x0B585C rts */
    return 0;
}

int Pb_0B554C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, a0 + 0xD9u) != 0u) {                 /* 0x0B554C..0x0B5550 */
        wr8(m, a0 + 0xA6u, rd8(m, a0 + 0xDAu));     /* 0x0B5552 */
    } else if (rd16(m, a0 + 0xA4u) != 0u) {         /* 0x0B555A..0x0B555E */
        push_long(m, r, 0x000B5566u);               /* 0x0B5562 bsr.w $b5578 -> $b5614 */
        sub_0B5614(m, r);
    } else {
        push_long(m, r, 0x000B556Cu);               /* 0x0B5568 bsr.w $b569e */
        sub_0B569E(m, r);
    }

    push_long(m, r, 0x000B5570u);                   /* 0x0B556C bsr.w $b578e */
    sub_0B578E(m, r);
    push_long(m, r, 0x000B5574u);                   /* 0x0B5570 bsr.w $b57de */
    sub_0B57DE(m, r);

    wr16(m, a0 + 0xA2u, 0u);                        /* 0x0B5574 bra.w $b50ea -> clr.w $a2(a0) */
    wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u)); /* 0x0B50EE addi.w #$1, $a0(a0) */
    /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
