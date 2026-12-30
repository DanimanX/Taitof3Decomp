/* ROM 0x0B462E: compute popped-bubble bonus score (2^(count-1) * 10) into player score and display popup via 0x0B1CB0. */
#include "pb_auto.h"

/* ROM 0x0B2166: allocate a free slot A2 from *0x41F768 and initialize it from A1 with type D4.b. */
static int sub_0B2166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                 /* 0x0B2166 */

    wr8(m, a2 + 0u, 0x80u);                             /* 0x0B216C */
    wr8(m, a2 + 1u, 0u);                                /* 0x0B2170 */
    wr8(m, a2 + 2u, (uint8_t)r->d[4]);                  /* 0x0B2174 */
    wr8(m, a2 + 3u, 0u);                                /* 0x0B2178 */
    wr32(m, a2 + 4u, 0u);                               /* 0x0B217C */
    wr32(m, a2 + 8u, 0u);                               /* 0x0B2180 */
    wr8(m, a2 + 6u, 0u);                                /* 0x0B2184 */
    wr8(m, a2 + 7u, 0u);                                /* 0x0B2188 */
    wr16(m, a2 + 0x0Cu, rd16(m, a1 + 0x0Cu));           /* 0x0B218C */
    wr16(m, a2 + 0x0Eu, rd16(m, a1 + 0x0Eu));           /* 0x0B2192 */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B2198 */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B219C */

    r->a[2] = a2;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

/* 4-byte big-endian packed BCD addition: [a1_end-4..a1_end) += [a2_end-4..a2_end) with carry X. */
static uint8_t abcd4(const f3mem_t *m, uint32_t a2_end, uint32_t a1_end, uint8_t x)
{
    int i;
    for (i = 0; i < 4; i++) {
        uint8_t src, dst;
        uint16_t lo, res;

        a2_end -= 1u;
        a1_end -= 1u;
        src = rd8(m, a2_end);
        dst = rd8(m, a1_end);
        lo = (uint16_t)((dst & 0x0Fu) + (src & 0x0Fu) + x);
        res = (uint16_t)dst + (uint16_t)src + x;
        if (lo > 9u) {
            res += 6u;
        }
        if (res > 0x99u) {
            res += 0x60u;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, a1_end, (uint8_t)res);
    }
    return x;
}

/* ROM 0x0B1CB0: spawn floating score digit sprites from 0x41F6CC / 0x41F70C queue slots. */
static int sub_0B1CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint8_t d0b;

    r->a[7] -= 20u;                                     /* 0x0B1CB0 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041F70Cu : 0x0041F6CCu; /* 0x0B1CB4..0x0B1CC4 */
    d0b = 0u;                                           /* 0x0B1CCA */

    while (d0b < 8u) {                                  /* 0x0B1CCC..0x0B1CE4 */
        if (rd32(m, a2) != 0u || rd32(m, a2 + 4u) != 0u) {
            uint32_t a1 = r->a[3];                      /* 0x0B1CEC */
            uint16_t d1w = rd16(m, 0x0041F7B2u);        /* 0x0B1CEE */
            int conflict = 0;

            r->d[1] = set_word(r->d[1], d1w);
            if (d1w != 0u) {                            /* 0x0B1CF4 beq.w $b1d16 */
                for (;;) {
                    if ((rd8(m, a1) & 0x80u) != 0u) {   /* 0x0B1CF8 */
                        uint8_t d2b = rd8(m, a1 + 5u);  /* 0x0B1CFE */
                        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                        if (d2b != 0u) {                /* 0x0B1D02 */
                            d2b = (uint8_t)(d2b - 1u);  /* 0x0B1D04 */
                            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                            if (d2b == d0b) {           /* 0x0B1D08..0x0B1D0A */
                                conflict = 1;
                                break;
                            }
                        }
                    }
                    a1 += 0x10u;                        /* 0x0B1D0C */
                    d1w = (uint16_t)(d1w - 1u);         /* 0x0B1D12 dbra d1,$b1cf8 */
                    if (d1w == 0xFFFFu)
                        break;
                }
                r->d[1] = set_word(r->d[1], d1w);
            }

            if (!conflict) {
                uint8_t d2b = 0u;
                uint8_t d1b;
                uint16_t d3w;

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                r->a[7] -= 8u;                          /* 0x0B1D16 movem.l d0/a2,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a2);

                a1 = a2;                                /* 0x0B1D1C */
                while (rd8(m, a1) == 0u) {              /* 0x0B1D1E..0x0B1D2C */
                    a1 += 1u;
                    d2b = (uint8_t)(d2b + 1u);
                }
                d1b = (uint8_t)(8u - d2b + 1u);         /* 0x0B1D2E..0x0B1D34 */
                d3w = (uint16_t)((int16_t)(int8_t)d1b - 2); /* 0x0B1D38..0x0B1D3C */
                d2b = 0u;                               /* 0x0B1D40 */

                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                r->d[3] = set_word(r->d[3], d3w);
                r->a[1] = a1;

                for (;;) {                              /* 0x0B1D42..0x0B1D78 */
                    push_long(m, r, r->d[3]);           /* 0x0B1D42 movem.l d3,-(a7) */
                    r->a[7] -= 12u;                     /* 0x0B1D46 movem.l d1-d2/a1,-(a7) */
                    wr32(m, r->a[7] + 0u, r->d[1]);
                    wr32(m, r->a[7] + 4u, r->d[2]);
                    wr32(m, r->a[7] + 8u, r->a[1]);

                    r->a[1] = r->a[0];                  /* 0x0B1D4A */
                    r->d[4] = set_word(r->d[4], 0x0039u); /* 0x0B1D4C */
                    push_long(m, r, 0x000B1D54u);       /* 0x0B1D50 bsr.w $b2166 */
                    sub_0B2166(m, r);

                    r->d[1] = rd32(m, r->a[7] + 0u);    /* 0x0B1D54 movem.l (a7)+,d1-d2/a1 */
                    r->d[2] = rd32(m, r->a[7] + 4u);
                    r->a[1] = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;

                    wr16(m, r->a[2] + 0x0Eu, 0x00A0u);  /* 0x0B1D58 */
                    wr16(m, r->a[2] + 0x0Cu, 0xFFF0u);  /* 0x0B1D5E */
                    wr8(m, r->a[2] + 6u, (uint8_t)r->d[1]); /* 0x0B1D64 */
                    wr8(m, r->a[2] + 7u, (uint8_t)r->d[2]); /* 0x0B1D68 */
                    wr8(m, r->a[2] + 8u, rd8(m, r->a[1]));  /* 0x0B1D6C */
                    r->a[1] += 1u;
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] + 1u);

                    r->d[3] = rd32(m, r->a[7]);         /* 0x0B1D74 movem.l (a7)+,d3 */
                    r->a[7] += 4u;
                    d3w = (uint16_t)((uint16_t)r->d[3] - 1u); /* 0x0B1D78 dbra d3,$b1d42 */
                    r->d[3] = set_word(r->d[3], d3w);
                    if (d3w == 0xFFFFu)
                        break;
                }

                r->a[7] -= 12u;                         /* 0x0B1D7C movem.l d1-d2/a1,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[1]);
                wr32(m, r->a[7] + 4u, r->d[2]);
                wr32(m, r->a[7] + 8u, r->a[1]);
                r->a[1] = r->a[0];                      /* 0x0B1D80 */
                r->d[4] = set_word(r->d[4], 0x0039u);   /* 0x0B1D82 */
                push_long(m, r, 0x000B1D8Au);           /* 0x0B1D86 bsr.w $b2166 */
                sub_0B2166(m, r);
                r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0B1D8A movem.l (a7)+,d1-d2/a1 */
                r->d[2] = rd32(m, r->a[7] + 4u);
                r->a[1] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;

                wr16(m, r->a[2] + 0x0Eu, 0x00A0u);      /* 0x0B1D8E */
                wr16(m, r->a[2] + 0x0Cu, 0xFFF0u);      /* 0x0B1D94 */
                wr8(m, r->a[2] + 6u, (uint8_t)r->d[1]); /* 0x0B1D9A */
                wr8(m, r->a[2] + 7u, (uint8_t)r->d[2]); /* 0x0B1D9E */
                wr8(m, r->a[2] + 8u, 0u);               /* 0x0B1DA2 */

                r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B1DA8 movem.l (a7)+,d0/a2 */
                a2 = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                wr32(m, a2, 0u);                        /* 0x0B1DAC */
                wr32(m, a2 + 4u, 0u);                   /* 0x0B1DAE */
                break;
            }
        }
        a2 += 8u;                                       /* 0x0B1CD6 */
        d0b = (uint8_t)(d0b + 1u);                      /* 0x0B1CDC */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B1CE6 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0B1CEA rts */
    return 0;
}

int Pb_0B462E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0041F6A8u;
    uint16_t d0w;

    r->a[7] -= 36u;                                     /* 0x0B462E movem.l d0-d3/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    wr32(m, a0 + 0x7Cu, 0u);                            /* 0x0B4632 clr.l $7c(a0) */
    wr32(m, a1, 0u);                                    /* 0x0B4636..0x0B463C clr.l (a1) */

    if ((rd8(m, 0x0041F838u) & 0x08u) == 0u) {          /* 0x0B463E..0x0B4646 */
        d0w = rd16(m, a0 + 0x3Cu);                      /* 0x0B464A */
        if (d0w != 0u) {                                /* 0x0B464E */
            uint8_t x = 0u;
            uint32_t a2;
            uint8_t idx;

            if (rd16(m, a0 + 0x3Au) == 3u) {            /* 0x0B4652 */
                if (d0w >= 0x14u) {                     /* 0x0B465A (no capture reaches it yet, not counted) */
                    d0w = 0x14u;
                }
            } else {
                if (d0w >= 0x11u) {                     /* 0x0B4666 (no capture reaches it yet, not counted) */
                    d0w = 0x11u;
                }
            }
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0B4670 subi.w #1,d0 */
            wr8(m, a1 + 3u, 1u);                        /* 0x0B4674 move.b #1,3(a1) */

            for (;;) {                                  /* 0x0B467A..0x0B46B4 */
                x = abcd4(m, 0x0041F6ACu, 0x0041F6ACu, x);
                wr32(m, a0 + 0x7Cu, rd32(m, 0x0041F6A8u));
                d0w = (uint16_t)(d0w - 1u);
                if (d0w == 0xFFFFu)
                    break;
            }

            if (abcd4(m, a0 + 0x80u, a0 + 0x7Cu, x) != 0u) { /* 0x0B46B8..0x0B46CE */
                wr32(m, a0 + 0x78u, 0x99999999u);       /* 0x0B46D2 (no capture reaches it yet, not counted) */
            }

            a1 = a0 + 0x7Cu;                            /* 0x0B46DA..0x0B46DC */
            a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041F70Cu : 0x0041F6CCu; /* 0x0B46E2..0x0B46F2 */
            idx = rd8(m, a0 + 0x5Eu);                   /* 0x0B46FA */
            a2 += (uint32_t)((uint16_t)idx << 3);       /* 0x0B46FE..0x0B4700 */
            for (int i = 0; i < 4; i++) {               /* 0x0B4702..0x0B4744 */
                uint8_t b = rd8(m, a1 + (uint32_t)i);
                wr8(m, a2 + (uint32_t)(i * 2), (uint8_t)(b >> 4));
                wr8(m, a2 + (uint32_t)(i * 2 + 1), (uint8_t)(b & 0x0Fu));
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B4746 movem.l (a7)+,d0-d3/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;

    push_long(m, r, 0x000B4750u);                       /* 0x0B474A jsr $b1cb0.l */
    sub_0B1CB0(m, r);
    r->a[7] += 4u;                                      /* 0x0B4750 rts */
    return 0;
}
