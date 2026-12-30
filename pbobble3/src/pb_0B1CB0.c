/* ROM 0x0B1CB0: spawn incoming attack/garbage bubble drops from queue at 0x41F6CC/0x41F70C when no falling bubble occupies the target row. */
#include "pb_auto.h"

/* 0x0B2166 (no capture reaches it yet, not counted): allocate a free falling-bubble slot A2 from *0x41F768 and initialize it from A1 with type D4.b. */
static int sub_0B2166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                 /* 0x0B2166 movea.l $41f768, a2 */

    wr8(m, a2 + 0u, 0x80u);                             /* 0x0B216C move.b #$80, (a2) */
    wr8(m, a2 + 1u, 0u);                                /* 0x0B2170 clr.b $1(a2) */
    wr8(m, a2 + 2u, (uint8_t)r->d[4]);                  /* 0x0B2174 move.b d4, $2(a2) */
    wr8(m, a2 + 3u, 0u);                                /* 0x0B2178 clr.b $3(a2) */
    wr32(m, a2 + 4u, 0u);                               /* 0x0B217C clr.l $4(a2) */
    wr32(m, a2 + 8u, 0u);                               /* 0x0B2180 clr.l $8(a2) */
    wr8(m, a2 + 6u, 0u);                                /* 0x0B2184 clr.b $6(a2) */
    wr8(m, a2 + 7u, 0u);                                /* 0x0B2188 clr.b $7(a2) */
    wr16(m, a2 + 0x0Cu, rd16(m, a1 + 0x0Cu));           /* 0x0B218C move.w $c(a1), $c(a2) */
    wr16(m, a2 + 0x0Eu, rd16(m, a1 + 0x0Eu));           /* 0x0B2192 move.w $e(a1), $e(a2) */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B2198 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B219C clr.b $5(a2) */

    r->a[2] = a2;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

int Pb_0B1CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2, a1;
    uint8_t d0b;

    r->a[7] = sp - 20u;                                 /* 0x0B1CB0 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041F70Cu : 0x0041F6CCu; /* 0x0B1CB4..0x0B1CC4 */
    r->a[2] = a2;
    d0b = 0u;                                           /* 0x0B1CCA clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u);

    for (;;) {                                          /* 0x0B1CCC..0x0B1CE4 */
        if (rd32(m, a2) != 0u || rd32(m, a2 + 4u) != 0u) { /* 0x0B1CCC..0x0B1CD4 */
            uint16_t d1w;
            int busy = 0;

            a1 = r->a[3];                               /* 0x0B1CEC movea.l a3, a1 */
            d1w = rd16(m, 0x0041F7B2u);                 /* 0x0B1CEE move.w $41f7b2, d1 */
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w != 0u) {                            /* 0x0B1CF4 beq.w $b1d16 */
                for (;;) {                              /* 0x0B1CF8..0x0B1D12 */
                    if ((rd8(m, a1) & 0x80u) != 0u) {   /* 0x0B1CF8..0x0B1CFC */
                        uint8_t d2b = rd8(m, a1 + 5u);  /* 0x0B1CFE move.b $5(a1), d2 */
                        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                        if (d2b != 0u) {                /* 0x0B1D02 beq.b $b1d0c */
                            d2b = (uint8_t)(d2b - 1u);  /* 0x0B1D04 subi.b #1, d2 */
                            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                            if (d2b == d0b) {           /* 0x0B1D08..0x0B1D0A cmp.b d2, d0 ; beq $b1cd6 */
                                busy = 1;
                                break;
                            }
                        }
                    }
                    a1 += 0x10u;                        /* 0x0B1D0C adda.l #$10, a1 */
                    d1w = (uint16_t)(d1w - 1u);         /* 0x0B1D12 dbra d1, $b1cf8 */
                    r->d[1] = set_word(r->d[1], d1w);
                    if (d1w == 0xFFFFu) {
                        break;
                    }
                }
            }
            if (!busy) {                                /* 0x0B1D16..0x0B1DB2 */
                uint8_t d1b, d2b;
                uint16_t d3w;

                r->a[7] -= 8u;                          /* 0x0B1D16 movem.l d0/a2, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a2);

                d2b = 0u;                               /* 0x0B1D1A clr.b d2 */
                a1 = a2;                                /* 0x0B1D1C movea.l a2, a1 */
                while (rd8(m, a1) == 0u) {              /* 0x0B1D1E..0x0B1D2C */
                    a1 += 1u;
                    d2b = (uint8_t)(d2b + 1u);
                }
                d1b = (uint8_t)((8u - d2b) + 1u);       /* 0x0B1D2E..0x0B1D34 */
                d3w = (uint16_t)((int16_t)(int8_t)d1b - 2); /* 0x0B1D38..0x0B1D3C */
                d2b = 0u;                               /* 0x0B1D40 clr.b d2 */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                r->d[3] = set_word(r->d[3], d3w);

                do {                                    /* 0x0B1D42..0x0B1D78 */
                    push_long(m, r, r->d[3]);           /* 0x0B1D42 movem.l d3, -(a7) */
                    r->a[7] -= 12u;                     /* 0x0B1D46 movem.l d1-d2/a1, -(a7) */
                    wr32(m, r->a[7] + 0u, r->d[1]);
                    wr32(m, r->a[7] + 4u, r->d[2]);
                    wr32(m, r->a[7] + 8u, a1);

                    r->a[1] = r->a[0];                  /* 0x0B1D4A movea.l a0, a1 */
                    r->d[4] = set_word(r->d[4], 0x0039u); /* 0x0B1D4C move.w #$39, d4 */
                    push_long(m, r, 0x000B1D54u);       /* 0x0B1D50 bsr.w $b2166 */
                    sub_0B2166(m, r);

                    r->d[1] = rd32(m, r->a[7] + 0u);    /* 0x0B1D54 movem.l (a7)+, d1-d2/a1 */
                    r->d[2] = rd32(m, r->a[7] + 4u);
                    a1 = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;

                    wr16(m, r->a[2] + 0x0Eu, 0x00A0u);  /* 0x0B1D58 */
                    wr16(m, r->a[2] + 0x0Cu, 0xFFF0u);  /* 0x0B1D5E */
                    wr8(m, r->a[2] + 6u, (uint8_t)r->d[1]); /* 0x0B1D64 */
                    wr8(m, r->a[2] + 7u, (uint8_t)r->d[2]); /* 0x0B1D68 */
                    wr8(m, r->a[2] + 8u, rd8(m, a1));   /* 0x0B1D6C move.b (a1)+, $8(a2) */
                    a1 += 1u;
                    d2b = (uint8_t)((uint8_t)r->d[2] + 1u); /* 0x0B1D70 addi.b #1, d2 */
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
                    d3w = rd32(m, r->a[7]);             /* 0x0B1D74 movem.l (a7)+, d3 */
                    r->a[7] += 4u;
                    d3w = (uint16_t)(d3w - 1u);         /* 0x0B1D78 dbra d3, $b1d42 */
                    r->d[3] = set_word(r->d[3], d3w);
                } while (d3w != 0xFFFFu);

                r->a[7] -= 12u;                         /* 0x0B1D7C movem.l d1-d2/a1, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[1]);
                wr32(m, r->a[7] + 4u, r->d[2]);
                wr32(m, r->a[7] + 8u, a1);

                r->a[1] = r->a[0];                      /* 0x0B1D80 movea.l a0, a1 */
                r->d[4] = set_word(r->d[4], 0x0039u);   /* 0x0B1D82 move.w #$39, d4 */
                push_long(m, r, 0x000B1D8Au);           /* 0x0B1D86 bsr.w $b2166 */
                sub_0B2166(m, r);

                r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0B1D8A movem.l (a7)+, d1-d2/a1 */
                r->d[2] = rd32(m, r->a[7] + 4u);
                a1 = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;

                wr16(m, r->a[2] + 0x0Eu, 0x00A0u);      /* 0x0B1D8E */
                wr16(m, r->a[2] + 0x0Cu, 0xFFF0u);      /* 0x0B1D94 */
                wr8(m, r->a[2] + 6u, (uint8_t)r->d[1]); /* 0x0B1D9A */
                wr8(m, r->a[2] + 7u, (uint8_t)r->d[2]); /* 0x0B1D9E */
                wr8(m, r->a[2] + 8u, 0u);               /* 0x0B1DA2 */

                r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B1DA8 movem.l (a7)+, d0/a2 */
                a2 = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                wr32(m, a2 + 0u, 0u);                   /* 0x0B1DAC clr.l (a2) */
                wr32(m, a2 + 4u, 0u);                   /* 0x0B1DAE clr.l $4(a2) */
                r->a[2] = a2;
                break;                                  /* 0x0B1DB2 bra.w $b1ce6 */
            }
        }
        a2 += 8u;                                       /* 0x0B1CD6 adda.l #$8, a2 */
        r->a[2] = a2;
        d0b = (uint8_t)(d0b + 1u);                      /* 0x0B1CDC addi.b #1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 8u) {                                /* 0x0B1CE0..0x0B1CE4 cmpi.b #8, d0 ; bcs $b1ccc */
            break;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B1CE6 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x0B1CEA rts */
    return 0;
}
