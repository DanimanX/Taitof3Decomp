/* ROM 0x15ED8C: build the four 2D corner positions (A4+0x24/0x2C/0x34/0x3C) of
 * the sprite box described by the object at A4:
 *
 *   15ED8C  A0 = long A4+0x44 (the box record), A1 = long (that + 4)
 *   15ED90  D0 = word A4+0xC  - ((word A1+2 + 1) << 3)   (x shrink)
 *   15ED94  D2 = word A4+0x10 - ((word A1   + 1) << 4)   (y shrink)
 *   15EDB2  each corner = record long {+8,+0xC,+0x10,+0x14} with D0 (x pairs)
 *           or D2 (y pairs) added to both halves through two swap/add pairs
 *   15EDBE  store them at A4+0x24/+0x2C/+0x34/+0x3C */
#include "ea_auto.h"

/* swap Dn: rotate the two 16-bit halves. */
static uint32_t swap16(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

int Ea_15ED8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1;

    a0 = rd32(m, a4 + 0x44u);                          /* 0x15ED8C movea.l $44(a4),a0 */
    d0 = set_word(d0, rd16(m, a4 + 0x0Cu));            /* 0x15ED90 move.w $c(a4),d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x10u));            /* 0x15ED94 move.w $10(a4),d2 */
    a1 = rd32(m, rd32(m, a4 + 0x44u) + 4u);            /* 0x15ED98 movea.l ([$44,a4],$4),a1 */

    d3 = set_word(d3, rd16(m, a1 + 0x02u));            /* 0x15EDA0 move.w $2(a1),d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u));  /* 0x15EDA4 addq.w #1,d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 3));  /* 0x15EDA6 lsl.w #3,d3 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d3)); /* 0x15EDA8 sub.w d3,d0 */
    d3 = set_word(d3, rd16(m, a1));                    /* 0x15EDAA move.w (a1),d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u));  /* 0x15EDAC addq.w #1,d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 4));  /* 0x15EDAE lsl.w #4,d3 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3)); /* 0x15EDB0 sub.w d3,d2 */

    /* 0x15EDB2..0x15EDBE: x correction on both halves, store A4+0x24 */
    d1 = rd32(m, a0 + 0x08u);                          /* 0x15EDB2 move.l $8(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d0)); /* 0x15EDB6 add.w d0,d1 */
    d1 = swap16(d1);                                   /* 0x15EDB8 swap d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d0)); /* 0x15EDBA add.w d0,d1 */
    d1 = swap16(d1);                                   /* 0x15EDBC swap d1 */
    wr32(m, a4 + 0x24u, d1);                           /* 0x15EDBE move.l d1,$24(a4) */

    /* 0x15EDC2..0x15EDCE: y correction, store A4+0x2C */
    d1 = rd32(m, a0 + 0x0Cu);                          /* 0x15EDC2 move.l $c(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x15EDC6 add.w d2,d1 */
    d1 = swap16(d1);                                   /* 0x15EDC8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x15EDCA */
    d1 = swap16(d1);                                   /* 0x15EDCC */
    wr32(m, a4 + 0x2Cu, d1);                           /* 0x15EDCE move.l d1,$2c(a4) */

    /* 0x15EDD2..0x15EDDE: x correction, store A4+0x34 */
    d1 = rd32(m, a0 + 0x10u);                          /* 0x15EDD2 move.l $10(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d0)); /* 0x15EDD6 */
    d1 = swap16(d1);                                   /* 0x15EDD8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d0)); /* 0x15EDDA */
    d1 = swap16(d1);                                   /* 0x15EDDC */
    wr32(m, a4 + 0x34u, d1);                           /* 0x15EDDE move.l d1,$34(a4) */

    /* 0x15EDE2..0x15EDEE: y correction, store A4+0x3C */
    d1 = rd32(m, a0 + 0x14u);                          /* 0x15EDE2 move.l $14(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x15EDE6 */
    d1 = swap16(d1);                                   /* 0x15EDE8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x15EDEA */
    d1 = swap16(d1);                                   /* 0x15EDEC */
    wr32(m, a4 + 0x3Cu, d1);                           /* 0x15EDEE move.l d1,$3c(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;                            /* 0x15EDF2 rts */
    return 0;
}
