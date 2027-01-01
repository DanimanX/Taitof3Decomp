/* ROM 0x0B1158: when ceiling-drop flags (bits 2/3 of 0x41F847) are set, trigger ceiling effect, shift grid A4 down one row, and generate a new top row. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;                  /* 0x000F1E */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                                  /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x000F32 swap d0 */
    r->a[7] += 4u;                                      /* 0x000F34 rts */
    return 0;
}

/* ROM 0x0B4C8A: advance P1 LCG RNG at 0x41F750 and return swapped word in D0. */
static int sub_0B4C8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, 0x0041F750u) * 7) + 5u; /* 0x0B4C8A..0x0B4C98 */

    wr32(m, 0x0041F750u, d0);                           /* 0x0B4C9A */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x0B4CA0 swap d0 */
    r->a[7] += 4u;                                      /* 0x0B4CA2 rts */
    return 0;
}

/* ROM 0x0B4CA4: advance P2 LCG RNG at 0x41F754 and return swapped word in D0. */
static int sub_0B4CA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, 0x0041F754u) * 7) + 5u; /* 0x0B4CA4..0x0B4CB2 */

    wr32(m, 0x0041F754u, d0);                           /* 0x0B4CB4 */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x0B4CBA swap d0 */
    r->a[7] += 4u;                                      /* 0x0B4CBC rts */
    return 0;
}

/* 0x0B4C5A (no capture reaches it yet, not counted): mix RNG 0x000F1E into 0x41F74C and return new seed in D0. */
static int sub_0B4C5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x000B4C60u);                       /* 0x0B4C5A jsr $f1e */
    sub_000F1E(m, r);
    d0 = r->d[0];
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x0B4C60 swap d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, 0x0041F84Cu)); /* 0x0B4C62 add.w $41f84c, d0 */
    d0 = (d0 >> 5) | (d0 << 27);                        /* 0x0B4C68 ror.l #5, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, 0x004079DEu)); /* 0x0B4C6A add.w $4079de, d0 */
    d0 += rd32(m, 0x0041F74Cu);                         /* 0x0B4C70 add.l $41f74c, d0 */
    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;              /* 0x0B4C76..0x0B4C7E */
    d0 = (uint32_t)(-(int32_t)d0);                      /* 0x0B4C80 neg.l d0 */
    wr32(m, 0x0041F74Cu, d0);                           /* 0x0B4C82 */
    r->d[0] = d0;
    r->a[7] += 4u;                                      /* 0x0B4C88 rts */
    return 0;
}

/* ROM 0x0A80AA: remap random value D0 into valid bubble color 1..8 in D0.b. */
static int sub_0A80AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    r->a[7] -= 8u;                                      /* 0x0A80AA movem.l d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0A80AE..0x0A80B6 */
        uint8_t d0b;
        if (rd16(m, 0x0041F77Eu) == 7u && rd16(m, 0x0041F780u) == 2u) { /* 0x0A80F4..0x0A8106 */
            d0b = (uint8_t)(r->d[0] & 0x07u);           /* 0x0A8108 andi.b #7, d0 */
            if (d0b >= 6u) {                            /* 0x0A810C..0x0A8110 cmpi.b #6, d0 ; bcs.b $a811c */
                d0b = (uint8_t)(d0b - 3u);              /* 0x0A8112..0x0A8116 subi.b #3, d0 ; bra.b $a811c */
            }
        } else {
            d0b = (uint8_t)(r->d[0] & 0x07u);           /* 0x0A8118 andi.b #7, d0 */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0b + 1u); /* 0x0A811C addi.b #1, d0 */
    } else {
        if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A80BA..0x0A80C2 */
            uint16_t d1w = (uint16_t)(rd16(m, 0x0041F776u) << 3); /* 0x0A80D2..0x0A80D8 */
            r->d[1] = set_word(r->d[1], d1w);
            a0 = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)d1w; /* 0x0A80CC, 0x0A80DA */
        } else {
            a0 = 0x000A8042u;                           /* 0x0A80C4..0x0A80CA */
        }
        r->a[0] = a0;
        for (;;) {
            uint16_t d0w = (uint16_t)(r->d[0] & 0x07u); /* 0x0A80DC */
            r->d[0] = set_word(r->d[0], d0w);
            if (rd8(m, a0 + d0w) != 0u) {               /* 0x0A80E0..0x0A80E4 */
                break;
            }
            push_long(m, r, 0x000A80EEu);               /* 0x0A80E8 jsr $b4c5a */
            sub_0B4C5A(m, r);
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0007u)); /* 0x0A80EE..0x0A80F2 */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 1u); /* 0x0A811C */
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0A8120 movem.l (a7)+, d1/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x0A8124 rts */
    return 0;
}

/* ROM 0x08CA4A: initialize ceiling-drop effect object A4 with side D0.w and param D1.w. */
static int sub_08CA4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x18u, 0x00040000u);                   /* 0x08CA4A */
    wr32(m, a4 + 0x1Cu, 0xFFFFC000u);                   /* 0x08CA52 */
    wr16(m, a4 + 0x2Cu, (uint16_t)r->d[0]);             /* 0x08CA5A */
    if ((uint16_t)r->d[0] != 0u) {                      /* 0x08CA5E beq $8ca68 */
        wr32(m, a4 + 0x18u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x18u))); /* 0x08CA60 */
        wr32(m, a4 + 0x1Cu, (uint32_t)(-(int32_t)rd32(m, a4 + 0x1Cu))); /* 0x08CA64 */
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[1]);             /* 0x08CA68 */
    wr16(m, a4 + 0x04u, 0x0010u);                       /* 0x08CA6C */
    wr16(m, a4 + 0x08u, 0x00DFu);                       /* 0x08CA72 */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x08CA78 */
    wr32(m, a4 + 0x14u, 0u);                            /* 0x08CA7C */
    wr32(m, a4 + 0x28u, 0u);                            /* 0x08CA80 */
    wr32(m, a4 + 0x00u, 0x0008CA8Cu);                   /* 0x08CA84 */
    r->a[7] += 4u;                                      /* 0x08CA8A rts */
    return 0;
}

/* ROM 0x08C964: dispatch helper object callback at (SP+4) on slot D7=*(SP+8) in A5+0x2E1C table. */
static int sub_08C964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame;
    uint16_t d7w;

    push_long(m, r, r->a[6]);                           /* 0x08C964 link.w a6, #0 */
    a6_frame = r->a[7];
    r->a[6] = a6_frame;

    r->a[7] -= 52u;                                     /* 0x08C968 movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    d7w = rd16(m, a6_frame + 0x0Cu);                    /* 0x08C96C move.w $c(a6), d7 */
    r->a[4] = r->a[5] + 0x2E1Cu + (uint32_t)d7w * 0x30u; /* 0x08C970..0x08C978 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((uint16_t)(d7w * 0x30u));
    if (rd32(m, a6_frame + 8u) != 0x0008CA4Au) {        /* 0x08C97C jsr ([$8, a6]) */
        return -1;
    }
    push_long(m, r, 0x0008C982u);
    sub_08CA4A(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x08C982 movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] = a6_frame;                                 /* 0x08C986 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x08C988 rts */
    return 0;
}

/* ROM 0x08C8FA: if bit 6 of A5+0x2EDC is set, spawn ceiling-drop visual effect via 0x08C964(0x08CA4A). */
static int sub_08C8FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint8_t bit_set;

    r->a[7] -= 12u;                                     /* 0x08C8FA movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = r->a[5] + 0x2EDCu;                             /* 0x08C8FE */
    wr16(m, r->a[7] - 2u, 0x0006u);                     /* 0x08C902..0x08C906 move.w #6, -(a7) ; move.w (a7)+, d0 */
    bit_set = (rd8(m, a0) & 0x40u) != 0u;               /* 0x08C908..0x08C912 btst #6, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x08C914 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    if (bit_set) {                                      /* 0x08C918 beq $8c928 */
        push_word(m, r, (uint16_t)r->d[0]);             /* 0x08C91A move.w d0, -(a7) */
        push_long(m, r, 0x0008CA4Au);                   /* 0x08C91C move.l #$8ca4a, -(a7) */
        push_long(m, r, 0x0008C926u);                   /* 0x08C922 jsr $8c964 */
        if (sub_08C964(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                  /* 0x08C926 addq.w #6, a7 */
    }
    r->a[7] += 4u;                                      /* 0x08C928 rts */
    return 0;
}

/* ROM 0x0B0C38: shift all bubbles in grid A4 down one row, toggle row-parity bit 1 of 0x41F838, and adjust X coordinates. */
static int sub_0B0C38(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    uint32_t a1, a2;

    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x02u)); /* 0x0B0C38 bchg #1, $41f838 */
    wr16(m, r->a[0] + 0x1Au, 0u);                       /* 0x0B0C40 clr.w $1a(a0) */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & (uint8_t)~0x80u)); /* 0x0B0C44 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & (uint8_t)~0x40u)); /* 0x0B0C4C */
    wr8(m, r->a[0] + 0x16u, 0u);                        /* 0x0B0C54 */
    wr8(m, r->a[0] + 0x17u, 0u);                        /* 0x0B0C58 */

    a1 = r->a[4];                                       /* 0x0B0C5C */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B0C5E */
    d1w = (uint16_t)(d0w << 4);                         /* 0x0B0C64..0x0B0C68 */
    a1 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B0C6A */
    a2 = a1;                                            /* 0x0B0C6C */
    d1w = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) << 4); /* 0x0B0C6E..0x0B0C76 */
    a2 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B0C78 */
    r->d[1] = (uint32_t)d1w;

    for (;;) {                                          /* 0x0B0C7A..0x0B0DF6 */
        if (rd8(m, a1 + 5u) == 0u) {                    /* 0x0B0C7A..0x0B0C7E */
            int skip_copy = 0;
            if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0B0C82..0x0B0C8A */
                if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) { /* 0x0B0C8C..0x0B0C94 */
                    uint8_t d1b = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (rd8(m, a1 + 4u) == d1b) {       /* 0x0B0CA0..0x0B0CA4 */
                        skip_copy = 1;
                    }
                }
                if (!skip_copy) {                       /* 0x0B0CA6..0x0B0CBC */
                    wr8(m, a1 + 0u, 0x80u);
                    wr8(m, a1 + 2u, 0x20u);
                    wr8(m, a2 + 2u, 0u);
                    wr8(m, a2 + 0u, 0u);
                    wr8(m, a2 + 1u, 0u);
                }
            } else {                                    /* 0x0B0CC0..0x0B0CDC */
                wr32(m, a2 + 0u, rd32(m, a1 + 0u));
                wr16(m, a2 + 6u, rd16(m, a1 + 6u));
                wr32(m, a2 + 8u, rd32(m, a1 + 8u));
                if (rd8(m, a2 + 2u) == 0xFFu) {
                    wr8(m, a2 + 2u, 0u);
                }
                skip_copy = 1;
            }
            if (skip_copy) {                            /* 0x0B0CDC..0x0B0D18 */
                if (rd8(m, a1 + 5u) != 0u) {
                    wr8(m, a1 + 2u, 0u);
                    wr8(m, a1 + 0u, 0u);
                    wr8(m, a1 + 1u, 0u);
                } else if (rd16(m, 0x0041F76Eu) == 1u || rd16(m, 0x0041F76Eu) == 0u) {
                    wr8(m, a1 + 2u, 0xFFu);
                    wr8(m, a1 + 0u, 0u);
                    wr8(m, a1 + 1u, 0u);
                } else {
                    wr8(m, a1 + 2u, 0x20u);
                    wr8(m, a1 + 0u, 0x80u);
                    wr8(m, a1 + 1u, 0u);
                }
            }
        } else {                                        /* 0x0B0D1A..0x0B0D6C */
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));
            if (rd8(m, a2 + 2u) == 0xFFu) {
                wr8(m, a2 + 2u, 0u);
            }
            wr8(m, a1 + 2u, 0u);
            wr8(m, a1 + 0u, 0u);
            wr8(m, a1 + 1u, 0u);
        }

        {                                               /* 0x0B0D6C..0x0B0DC0 */
            uint8_t p838 = rd8(m, 0x0041F838u) & 0x02u;
            uint8_t row_odd = rd8(m, a2 + 5u) & 0x01u;
            int narrow = (p838 == 0u) ? (row_odd != 0u) : (row_odd == 0u);
            if (!narrow) {                              /* 0x0B0D88..0x0B0D98 */
                uint8_t d1b = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                if (rd8(m, a2 + 4u) == d1b) {
                    wr8(m, a2 + 2u, 0xFFu);             /* 0x0B0DB8 */
                    wr8(m, a2 + 0u, 0u);
                }
            } else {                                    /* 0x0B0D9A..0x0B0DBE */
                int at_edge = (rd8(m, a2 + 4u) == 0u);
                if (!at_edge) {
                    uint8_t d1b = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    at_edge = (rd8(m, a2 + 4u) == d1b);
                }
                if (at_edge && rd8(m, a2 + 2u) != 0x20u) {
                    wr8(m, a2 + 2u, 0xFFu);             /* 0x0B0DB8 */
                    wr8(m, a2 + 0u, 0u);
                }
            }
        }

        {                                               /* 0x0B0DC0..0x0B0DEA */
            uint8_t p838 = rd8(m, 0x0041F838u) & 0x02u;
            uint8_t row_odd = rd8(m, a2 + 5u) & 0x01u;
            int shift_left = (p838 == 0u) ? (row_odd != 0u) : (row_odd == 0u);
            if (shift_left) {
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 8u)); /* 0x0B0DDC */
            } else {
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) + 8u)); /* 0x0B0DE4 */
            }
        }

        a1 -= 0x10u;                                    /* 0x0B0DEA */
        a2 -= 0x10u;                                    /* 0x0B0DF0 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B0DF6 dbra d0, $b0c7a */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                       /* 0x0B0DFA */
    d0w = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u); /* 0x0B0DFC..0x0B0E04 */
    for (;;) {                                          /* 0x0B0E08..0x0B0E26 */
        if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {
            wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) - 8u)); /* 0x0B0E12 */
        } else {
            wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) + 8u)); /* 0x0B0E1A */
        }
        a1 += 0x10u;                                    /* 0x0B0E20 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B0E26 dbra d0, $b0e08 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B0E2A rts */
    return 0;
}

/* ROM 0x0B11AE: populate the newly exposed top row (row 1 or 0) with random colors or 0x24 special bubbles. */
static int sub_0B11AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t d0w;
    uint16_t d1w;

    if (r->pc == 0x000B1260u) {
        /* Unreachable dead code behind 0x0B125E bra.b $b128c; entered only by mid-routine seg capture. */
        a2 = r->a[2];
        goto L_0B1260;
    }

    a2 = r->a[4];                                       /* 0x0B11AE */
    d0w = rd8(m, 0x0041F828u);                          /* 0x0B11B0..0x0B11B2 */
    d1w = (uint16_t)(d0w << 4);                         /* 0x0B11B8..0x0B11BA */

    a2 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B11BC */
    if (rd16(m, 0x0041F76Cu) != 1u && (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0B11BE..0x0B11D0 */
        a2 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x0B11D2 */
        a2 -= 0x10u;                                    /* 0x0B11D4 */
    }
    d0w = (uint16_t)(d0w - 1u);                         /* 0x0B11DA */
    r->d[0] = (uint32_t)d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;

    for (;;) {                                          /* 0x0B11DE..0x0B12C6 */
        int is_wall = 0;
        push_long(m, r, r->d[0]);                       /* 0x0B11DE movem.l d0, -(a7) */

        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u && rd8(m, a2 + 4u) == 0u) { /* 0x0B11E2..0x0B11F0 */
            is_wall = 1;
        } else {
            uint8_t d1b = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B11F2..0x0B11F8 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (rd8(m, a2 + 4u) == d1b) {               /* 0x0B11FC..0x0B1200 */
                is_wall = 1;
            }
        }

        if (is_wall) {                                  /* 0x0B1202..0x0B1216 */
            wr8(m, a2 + 0u, 0u);
            wr8(m, a2 + 1u, 0u);
            wr8(m, a2 + 6u, 0u);
            wr8(m, a2 + 7u, 0u);
            wr8(m, a2 + 2u, 0xFFu);
        } else {
            if ((rd8(m, 0x0041F847u) & 0x08u) != 0u) {  /* 0x0B121A..0x0B1222 */
                wr8(m, a2 + 2u, 0x24u);                 /* 0x0B1226..0x0B122C */
            } else {
                if (rd16(m, 0x0041F76Cu) == 1u) {       /* 0x0B122E..0x0B1236 */
                    push_long(m, r, 0x000B1258u);       /* 0x0B1252 jsr $f1e */
                    sub_000F1E(m, r);
                } else if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) { /* 0x0B1238..0x0B1240 */
                    push_long(m, r, 0x000B1248u);       /* 0x0B1242 jsr $b4c8a */
                    sub_0B4C8A(m, r);                   /* 0x0B1248 bra.b $b1258 */
                } else {
                    push_long(m, r, 0x000B1250u);       /* 0x0B124A jsr $b4ca4 */
                    sub_0B4CA4(m, r);                   /* 0x0B1250 bra.b $b1258 */
                }
                push_long(m, r, 0x000B125Eu);           /* 0x0B1258 jsr $a80aa */
                sub_0A80AA(m, r);                       /* 0x0B125E bra.b $b128c */
                if (0) {
                L_0B1260:
                    for (;;) {
                        uint16_t idx = (uint16_t)(int16_t)(int8_t)r->d[0]; /* 0x0B1260 ext.w d0 */
                        r->d[0] = set_word(r->d[0], idx);
                        r->a[1] = 0x0041CDB0u;          /* 0x0B1262 lea.l $41cdb0.l, a1 */
                        if (rd8(m, 0x0041CDB0u + (uint32_t)(int32_t)(int16_t)idx) == 0u) { /* 0x0B1268..0x0B126C */
                            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 1u); /* 0x0B126E */
                            push_long(m, r, 0x000B125Eu); /* 0x0B1272 bra.b $b1258 -> 0x0B1258 jsr $a80aa */
                            sub_0A80AA(m, r);           /* 0x0B125E bra.b $b128c */
                            break;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 1u); /* 0x0B1274 */
                        if (rd16(m, 0x0041F76Cu) != 1u) { /* 0x0B1278..0x0B1280 */
                            if ((uint8_t)r->d[0] == 8u) { /* 0x0B1282..0x0B1286 */
                                r->d[0] = (r->d[0] & 0xFFFFFF00u) | 3u; /* 0x0B1288 */
                            }
                        }
                        break;
                    }
                }
                wr8(m, a2 + 2u, (uint8_t)r->d[0]);      /* 0x0B128C */
                wr8(m, a2 + 0u, 0x80u);                 /* 0x0B1290 */
            }
            wr8(m, a2 + 1u, 0u);                        /* 0x0B1294 */
            wr8(m, a2 + 6u, 0u);                        /* 0x0B1298 */
            wr8(m, a2 + 7u, 0u);                        /* 0x0B129C */
            if (r->pc == 0x000B1260u) {
                r->pc = 0x000B12A0u;
                return 0;
            }
        }

        r->d[0] = rd32(m, r->a[7]);                     /* 0x0B12A0 movem.l (a7)+, d0 */
        r->a[7] += 4u;
        if (rd16(m, 0x0041F76Cu) != 1u && (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0B12A4..0x0B12B6 */
            a2 -= 0x10u;                                /* 0x0B12B8 */
        } else {
            a2 += 0x10u;                                /* 0x0B12C0 */
        }
        r->a[2] = a2;
        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);       /* 0x0B12C6 dbra d0, $b11de */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                      /* 0x0B12CA rts */
    return 0;
}

int Pb_0B1158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint8_t f847;

    if (r->pc == 0x000B1260u) {
        return sub_0B11AE(m, r);
    }

    f847 = rd8(m, 0x0041F847u);

    r->a[7] = sp - 20u;                                 /* 0x0B1158 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if ((f847 & 0x04u) != 0u || (f847 & 0x08u) != 0u) { /* 0x0B115C..0x0B1170 */
        uint16_t side;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {      /* 0x0B1172..0x0B117A btst #7, $41f83e ; bne.b $b1182 */
            side = 1u;                                  /* 0x0B1182 move.w #$1, d0 */
        } else {
            side = 0u;                                  /* 0x0B117C..0x0B1180 move.w #$0, d0 ; bra.b $b1186 */
        }
        r->d[0] = set_word(r->d[0], side);
        r->d[1] = set_word(r->d[1], 0x0004u);           /* 0x0B1186 move.w #4, d1 */
        push_long(m, r, 0x000B1190u);                   /* 0x0B118A jsr $8c8fa */
        if (sub_08C8FA(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x000B1194u);                   /* 0x0B1190 bsr.w $b0c38 */
        sub_0B0C38(m, r);
        push_long(m, r, 0x000B1198u);                   /* 0x0B1194 bsr.w $b11ae */
        sub_0B11AE(m, r);
        wr8(m, 0x0041F847u, (uint8_t)(rd8(m, 0x0041F847u) & (uint8_t)~0x04u)); /* 0x0B1198 */
        wr8(m, 0x0041F847u, (uint8_t)(rd8(m, 0x0041F847u) & (uint8_t)~0x08u)); /* 0x0B11A0 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B11A8 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x0B11AC rts */
    return 0;
}
