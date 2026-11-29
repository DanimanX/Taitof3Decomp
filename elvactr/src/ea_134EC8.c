/* ROM 0x134EC8: per-frame stage-property tick. Reloads the 8-record table at
 * A5+0x362E from the ROM row for (A5-0x6104 & 7) (0x1356FE), does the
 * 0x135858 init when the ROM build word at 0x1FFFFE is 1, then every other
 * call (counter A5+0x3628) reloads the four (x,y,x2,y2) words of the same ROM
 * row into A5+0x36E0.., derives the two slopes at A5+0x36E8/0x36EC and an
 * obfuscated long at A5+0x36DC:
 *
 *   0x134EC8  bsr.w 0x1356FE ; bsr.w 0x135858
 *   0x134ED0  subq.w #1,A5+0x3628 ; bgt -> rts
 *   0x134ED8  counter = 2 ; clear A5+0x36DA/0x36F8/0x36FC/0x3700/0x3718/0x371A
 *   0x134EFE  d0 = (A5-0x6104) & 7 ; d1..d4 = the row's 4 words (0x134F86+8*d0)
 *   0x134F26  A5-0x7F02/0x7EFE = d1/d2 (words) ; the same 4 words << 16 into
 *             A5+0x36E0/0x36E4/0x36F0/0x36F4 and A5+0x3706/0x370A
 *   0x134F56  A5+0x36E8/0x36EC = (x2-x)>>5, (y2-y)>>5
 *   0x134F66  A5+0x36DC = the xor/rol hash of the (x,y) words */
#include "ea_auto.h"

/* ROM 0x1356FE: copy the 8 eight-byte records of the level row at
 * 0x135744[d0&7] into A5+0x362E (0xFFFF header, 4 words per record). A row
 * whose leading long is negative keeps the 0xFFFF header and the 0 pointer
 * ends the copy. */
static int s_1356FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3, a4;
    uint16_t d0, d7;

    d0 = (uint16_t)(rd16(m, a5 - 0x6104u) & 7u);        /* 0x1356FE */
    r->d[0] = set_word(r->d[0], d0);
    a3 = rd32(m, 0x135744u + (uint32_t)d0 * 4u);        /* 0x135706 */
    if (a3 == 0u) {                                     /* 0x13570E beq */
        r->a[7] += 4u;
        return 0;
    }
    a4 = a5 + 0x362Eu;                                  /* 0x13571A */
    d7 = 8u;                                            /* 0x13571E */
    do {
        wr16(m, a4, 0xFFFFu);                           /* 0x135722 */
        if ((int32_t)rd32(m, a3) >= 0) {                /* 0x135726 bmi */
            wr16(m, a4 + 0u, rd16(m, a3 + 0u));         /* 0x13572C */
            wr16(m, a4 + 2u, rd16(m, a3 + 2u));         /* 0x13572E */
            wr16(m, a4 + 4u, rd16(m, a3 + 4u));         /* 0x135732 */
            wr16(m, a4 + 6u, rd16(m, a3 + 6u));         /* 0x135736 */
            a3 += 8u;
        }
        a4 += 8u;                                       /* 0x13573A */
    } while (--d7 != 0xFFFFu);                          /* 0x13573E dbra d7 */
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x135858: only when the ROM build word at 0x1FFFFE is 1: seed
 * A5+0x3676/0x3678 from 0x1358B6[d0&7] and clear eight ten-byte records at
 * A5+0x367C. */
static int s_135858(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4, p;
    uint16_t d0, d7;

    if (rd16(m, 0x1FFFFEu) != 1u) {                     /* 0x135858 cmpi/bne */
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, a5 + 0x3676u, 0x003Cu);                     /* 0x135864 */
    wr32(m, a5 + 0x3678u, 0u);                          /* 0x13586A */
    d0 = (uint16_t)(rd16(m, a5 - 0x6104u) & 7u);        /* 0x135872 */
    r->d[0] = set_word(r->d[0], d0);
    p = rd32(m, 0x1358B6u + (uint32_t)d0 * 4u);         /* 0x13587A */
    if (p == 0u) {                                      /* 0x135882 */
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a5 + 0x3678u, p);                           /* 0x135886 */
    a4 = a5 + 0x367Cu;                                  /* 0x135890 */
    d7 = 8u;                                            /* 0x135894 */
    do {
        wr16(m, a4 + 0u, 0u);                           /* 0x135898 */
        wr32(m, a4 + 2u, 0u);                           /* 0x13589C */
        wr32(m, a4 + 6u, 0u);                           /* 0x1358A4 */
        a4 += 10u;                                      /* 0x1358AC */
    } while (--d7 != 0xFFFFu);                          /* 0x1358B0 dbra d7 */
    r->a[4] = a4;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

int Ea_134EC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t base, d1, d2, d3, d4;
    uint16_t d0;

    push_long(m, r, 0x134ECCu);                         /* 0x134EC8 bsr.w */
    s_1356FE(m, r);
    push_long(m, r, 0x134ED0u);                         /* 0x134ECC bsr.w */
    s_135858(m, r);

    /* 0x134ED0 subq.w #1,A5+0x3628 ; 0x134ED4 bgt.w rts */
    wr16(m, a5 + 0x3628u, (uint16_t)(rd16(m, a5 + 0x3628u) - 1u));
    if ((int16_t)rd16(m, a5 + 0x3628u) > 0)
        goto L_134F84;

    wr16(m, a5 + 0x3626u, 1u);                          /* 0x134ED8 */
    wr16(m, a5 + 0x3628u, 2u);                          /* 0x134EDE */
    wr16(m, a5 + 0x36DAu, 0u);                          /* 0x134EE4 */
    wr32(m, a5 + 0x36F8u, 0u);                          /* 0x134EEA */
    wr32(m, a5 + 0x36FCu, 0u);                          /* 0x134EEE */
    wr16(m, a5 + 0x3700u, 0u);                          /* 0x134EF2 */
    wr16(m, a5 + 0x3718u, 0u);                          /* 0x134EF6 */
    wr16(m, a5 + 0x371Au, 0u);                          /* 0x134EFA */

    d0 = (uint16_t)(rd16(m, a5 - 0x6104u) & 7u);        /* 0x134EFE/0x134F02 */
    r->d[0] = set_word(r->d[0], d0);
    base = 0x134F86u + (uint32_t)d0 * 8u;               /* 0x134F06..0x134F1E */
    /* move.w only loads the low word: the entry high word is dropped by the
     * swap+clr.w that follows, so each value ends up as word<<16. */
    d1 = (uint32_t)rd16(m, base + 0u) << 16;
    d2 = (uint32_t)rd16(m, base + 2u) << 16;
    d3 = (uint32_t)rd16(m, base + 4u) << 16;
    d4 = (uint32_t)rd16(m, base + 6u) << 16;
    wr16(m, a5 - 0x7F02u, (uint16_t)rd16(m, base + 0u)); /* 0x134F26 */
    wr16(m, a5 - 0x7EFEu, (uint16_t)rd16(m, base + 2u)); /* 0x134F2A */

    wr32(m, a5 + 0x36E0u, d1);                          /* 0x134F3E */
    wr32(m, a5 + 0x36E4u, d2);                          /* 0x134F42 */
    wr32(m, a5 + 0x36F0u, d3);                          /* 0x134F46 */
    wr32(m, a5 + 0x36F4u, d4);                          /* 0x134F4A */
    wr32(m, a5 + 0x3706u, d1);                          /* 0x134F4E */
    wr32(m, a5 + 0x370Au, d2);                          /* 0x134F52 */

    d3 = (uint32_t)((int32_t)(d3 - d1) >> 5);           /* 0x134F56..0x134F5A */
    d4 = (uint32_t)((int32_t)(d4 - d2) >> 5);           /* 0x134F58/0x134F5C */
    wr32(m, a5 + 0x36E8u, d3);                          /* 0x134F5E */
    wr32(m, a5 + 0x36ECu, d4);                          /* 0x134F62 */

    /* 0x134F66..0x134F80: d1 = hash(t1<<8, t2<<8) */
    d1 = rd32(m, a5 + 0x36E0u);
    d2 = rd32(m, a5 + 0x36E4u);
    d3 = d1;
    d4 = d2;
    d1 = (d1 << 16) | (d1 >> 16);                       /* swap d1 */
    d2 = (d2 << 16) | (d2 >> 16);                       /* swap d2 */
    d1 = (d1 << 8) | (d1 >> 24);                        /* rol.l #8,d1 */
    d3 = (d3 << 8) | (d3 >> 24);                        /* rol.l #8,d3 */
    d3 ^= d4;                                           /* eor.l d4,d3 */
    d2 ^= d3;                                           /* eor.l d3,d2 */
    d1 ^= d2;                                           /* eor.l d2,d1 */
    wr32(m, a5 + 0x36DCu, d1);                          /* 0x134F80 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

L_134F84:
    r->a[7] += 4u;                                      /* 0x134F84 rts */
    return 0;
}
