/* ROM 0x0B2010: advance player particle slot index, copy bubble struct A0 via 0x0B206C, and update dest attrs. */
#include "pb_auto.h"

/* ROM 0x0B206C: copy 16-byte bubble struct A1 to *0x41F768, set flags/status, clear A1 header, advance *0x41F768. */
static int fn_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);              /* 0x0B2070 movea.l $41f768.l, a2 */
    uint32_t d4 = r->d[4];

    r->a[7] = save_sp;                              /* 0x0B206C movem.l d4, -(a7) */
    wr32(m, save_sp, d4);

    wr32(m, a2 + 0u, rd32(m, a1 + 0u));             /* 0x0B2076 move.l (a1), (a2) */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));             /* 0x0B2078 move.l $4(a1), $4(a2) */
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));             /* 0x0B207E move.l $8(a1), $8(a2) */
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));           /* 0x0B2084 move.l $c(a1), $c(a2) */

    wr8(m, a2 + 6u, 0u);                            /* 0x0B208A clr.b $6(a2) */
    wr8(m, a2 + 7u, 0u);                            /* 0x0B208E clr.b $7(a2) */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B2092 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B2096 clr.b $5(a2) */

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B209A..0x0B209E btst #4, (a1) ; beq */
        if (rd8(m, a1 + 2u) < 9u) {                 /* 0x0B20A0..0x0B20A6 cmpi.b #9, 2(a1) ; bcc */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));       /* 0x0B20A8 move.b $8(a2), $4(a2) */
            wr8(m, a2 + 8u, 0u);                    /* 0x0B20AE clr.b $8(a2) */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {             /* 0x0B20B2..0x0B20B8 cmpi.b #$20, 2(a1) ; bne */
            uint8_t row = rd8(m, a1 + 5u);
            int top_or_match;
            if (row == 0u) {                        /* 0x0B20BA..0x0B20BE tst.b 5(a1) ; beq */
                top_or_match = 1;
            } else {
                int check_zero;
                if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) { /* 0x0B20C0..0x0B20C8 */
                    check_zero = ((row & 0x01u) == 0u);    /* 0x0B20D4..0x0B20DA */
                } else {
                    check_zero = ((row & 0x01u) != 0u);    /* 0x0B20CA..0x0B20D0 */
                }
                if (check_zero) {
                    uint8_t col = rd8(m, a1 + 4u);         /* 0x0B20EE..0x0B2102 */
                    uint8_t d4b = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                    d4 = (d4 & 0xFFFFFF00u) | d4b;
                    if (col == 0u) {
                        top_or_match = 1;
                    } else {
                        top_or_match = (col == d4b);
                    }
                } else {
                    uint8_t d4b = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B20DC..0x0B20EA */
                    d4 = (d4 & 0xFFFFFF00u) | d4b;
                    top_or_match = (rd8(m, a1 + 4u) == d4b);
                }
            }
            wr8(m, a1 + 2u, top_or_match ? 0xFFu : 0x00u); /* 0x0B2104 / 0x0B210C */
        } else {
            wr8(m, a1 + 2u, 0u);                    /* 0x0B210C move.b #0, 2(a1) */
        }
    } else {
        wr8(m, a1 + 2u, 0u);                        /* 0x0B210C move.b #0, 2(a1) */
    }

    if ((rd8(m, a1) & 0x10u) != 0u) {               /* 0x0B2112..0x0B2116 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u)); /* 0x0B2118 */
    } else if ((rd8(m, a1) & 0x20u) != 0u) {        /* 0x0B2124..0x0B2128 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u)); /* 0x0B212A */
    } else if ((rd8(m, a1) & 0x08u) != 0u) {        /* 0x0B2136..0x0B213A */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u)); /* 0x0B213C */
    }

    wr8(m, a1 + 0u, 0u);                            /* 0x0B2144 clr.b (a1) */
    wr8(m, a1 + 1u, 0u);                            /* 0x0B2146 clr.b 1(a1) */
    wr8(m, a1 + 2u, 0u);                            /* 0x0B214A clr.b 2(a1) */

    r->d[4] = rd32(m, save_sp);                     /* 0x0B214E movem.l (a7)+, d4 */
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0B215A */

    r->a[2] = a2;
    r->a[7] = sp + 4u;                              /* 0x0B2164 rts */
    return 0;
}

int Pb_0B2010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a2;
    uint8_t idx, d2b;
    uint16_t d2w;

    r->a[7] = save_sp;                              /* 0x0B2010 movem.l a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    r->a[1] = r->a[0];                              /* 0x0B2014 movea.l a0, a1 */
    a2 = 0x00413410u;                               /* 0x0B2016 lea.l $413410.l, a2 */
    if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {      /* 0x0B201C..0x0B2024 btst #7,$41f83e ; beq */
        a2 = 0x00413510u;                           /* 0x0B2026 lea.l $413510.l, a2 */
    }
    r->a[2] = a2;

    idx = (uint8_t)((rd8(m, a2 + 0x5Eu) + 1u) & 7u); /* 0x0B202C..0x0B2032 */
    wr8(m, a2 + 0x5Eu, idx);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | idx;        /* 0x0B2038 move.b $5e(a2), d3 */

    push_long(m, r, r->d[3]);                       /* 0x0B203C movem.l d3, -(a7) */
    push_long(m, r, 0x000B2044u);                   /* 0x0B2040 bsr.w $b206c */
    if (fn_0B206C(m, r) < 0) {
        return -1;
    }

    wr8(m, r->a[2] + 3u, 0u);                       /* 0x0B2044 clr.b $3(a2) */
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0B2048 movem.l (a7)+, d3 */
    r->a[7] += 4u;

    idx = (uint8_t)(r->d[3] + 1u);                  /* 0x0B204C addi.b #$1, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | idx;
    wr8(m, r->a[2] + 5u, idx);                      /* 0x0B2050 move.b d3, $5(a2) */

    wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & 0xF0u)); /* 0x0B2054 andi.b #$f0, $1(a2) */
    d2w = (uint16_t)((uint16_t)r->d[1] >> 8);       /* 0x0B205A..0x0B205C move.w d1, d2 ; lsr.w #8, d2 */
    d2b = (uint8_t)(d2w & 0x0Fu);                   /* 0x0B205E andi.b #$f, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((d2w & 0xFF00u) | d2b));
    wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) | d2b)); /* 0x0B2062 or.b d2, $1(a2) */

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0B2066 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x0B206A rts */
    return 0;
}
