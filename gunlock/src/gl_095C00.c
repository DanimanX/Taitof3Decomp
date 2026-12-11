/* ROM 0x095C00: queue 4-segment articulated object sprites and cull offscreen segments. */
#include "gl_auto.h"

int Gl_095C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t limit = rd32(m, rd32(m, a5 + 0x6204u) + 0x40u); /* 0x095C00 */

    if ((int32_t)a0 <= (int32_t)limit) {                     /* 0x095C08 ble.w $95cbe */
        goto tail;
    }

    uint32_t a3 = a4 + 0xA0u;                                /* 0x095C0C lea $a0(a4), a3 */
    uint16_t d0w = 3u;                                       /* 0x095C10 move.w #$3, d0 */
    wr16(m, a4 + 0x80u, 4u);                                 /* 0x095C14 move.w #$4, $80(a4) */
    uint32_t a2 = 0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];

    do {
        a0 -= 8u;                                            /* 0x095C1A subq.w #$8, a0 */
        a2 = 0x00095D0Au;                                    /* 0x095C1C lea $95d0a(pc), a2 */
        d7 = rd8(m, a4 + 0x38u);                             /* 0x095C22..0x095C24 */
        if (d0w == 0u) {                                     /* 0x095C28..0x095C2A */
            d7 = (d7 & 0xFFFFFF00u) | (uint8_t)(d7 + 0x80u); /* 0x095C2C addi.b #$80, d7 */
        }
        d7 = (d7 & 0xFFFFFF00u) | (uint8_t)(d7 + 4u);        /* 0x095C30 addq.b #$4, d7 */
        d7 = set_word(d7, (uint16_t)d7 >> 3);                /* 0x095C32 lsr.w #$3, d7 */
        d7 = set_word(d7, rd16(m, a2 + (uint32_t)(int16_t)d7 * 2u)); /* 0x095C34 */
        d7 = set_word(d7, (uint16_t)(d7 + 0x10u));           /* 0x095C38 addi.w #$10, d7 */
        d7 = (d7 & 0xFFFFFF00u) | ((uint8_t)d7 & 0xFEu);     /* 0x095C3C andi.b #$fe, d7 */
        wr16(m, a0, (uint16_t)d7);                           /* 0x095C40 move.w d7, (a0) */

        d6 = rd32(m, a3) - rd32(m, a5 - 0x2968u);            /* 0x095C42..0x095C48 */
        d7 = rd32(m, a3 + 4u);                               /* 0x095C44 move.l $4(a3), d7 */
        d6 = (uint32_t)((int32_t)d6 >> 8) - 8u;              /* 0x095C4C, 0x095C50 */
        d7 = (uint32_t)((int32_t)d7 >> 8) - 8u;              /* 0x095C4E, 0x095C52 */
        d3 = set_word(d3, (uint16_t)d6);                     /* 0x095C54 move.w d6, d3 */
        d4 = set_word(d4, (uint16_t)d7);                     /* 0x095C56 move.w d7, d4 */
        d6 = set_word(d6, (uint16_t)d6 & 0x0FFFu);           /* 0x095C58 andi.w #$fff, d6 */
        d7 = set_word(d7, (uint16_t)d7 & 0x0FFFu);           /* 0x095C5C andi.w #$fff, d7 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d6);                 /* 0x095C60 move.w d6, -(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d7);                 /* 0x095C62 move.w d7, -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                           /* 0x095C64 clr.w -(a0) */

        a2 = 0x00095CCAu;                                    /* 0x095C66 lea $95cca(pc), a2 */
        d5 = rd8(m, a4 + 0x38u);                             /* 0x095C6C..0x095C6E */
        d5 = (d5 & 0xFFFFFF00u) | (uint8_t)(d5 + 4u);        /* 0x095C72 addq.b #$4, d5 */
        d5 = set_word(d5, (uint16_t)d5 >> 3);                /* 0x095C74 lsr.w #$3, d5 */
        d6 = (d6 & 0xFFFFFF00u) | (rd16(m, a4 + 0x7Au) != 0u ? 0xFFu : 0x00u); /* 0x095C76..0x095C7A */
        d6 = set_word(d6, (uint16_t)d6 & 0x0024u);           /* 0x095C7C andi.w #$24, d6 */
        d6 = set_word(d6, (uint16_t)(d6 + rd16(m, a2 + (uint32_t)(int16_t)d5 * 2u))); /* 0x095C80 */

        a2 = 0x000C7A62u;                                    /* 0x095C84 lea $c7a62.l, a2 */
        if (d0w == 0u || d0w == 3u) {                        /* 0x095C8A..0x095C94 */
            a0 -= 2u;
            wr16(m, a0, rd16(m, a2 + 0x4Au + (uint32_t)(int16_t)d6)); /* 0x095C9C */
        } else {
            a0 -= 2u;
            wr16(m, a0, rd16(m, a2 + 0x02u + (uint32_t)(int16_t)d6)); /* 0x095C96 */
        }

        d3 = set_word(d3, (uint16_t)(d3 + 0x78u));           /* 0x095CA0 addi.w #$78, d3 */
        d4 = set_word(d4, (uint16_t)(d4 + 0xA8u));           /* 0x095CAA addi.w #$a8, d4 */
        if ((uint16_t)d3 > 0x00F0u || (uint16_t)d4 > 0x0150u) { /* 0x095CA4..0x095CB2 */
            wr16(m, a4 + 0x80u, (uint16_t)(rd16(m, a4 + 0x80u) - 1u)); /* 0x095CB4 */
        }
        a3 += 8u;                                            /* 0x095CB8 addq.w #$8, a3 */
        d0w = (uint16_t)(d0w - 1u);                          /* 0x095CBA dbra d0, $95c1a */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[3] = a3;

tail:
    wr16(m, a4 + 0x7Au, (uint16_t)(rd16(m, a4 + 0x7Au) + 1u) & 1u); /* 0x095CBE..0x095CC2 */
    r->a[7] += 4u;                                           /* 0x095CC8 rts */
    return 0;
}
