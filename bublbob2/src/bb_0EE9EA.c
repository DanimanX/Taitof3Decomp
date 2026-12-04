/* ROM 0x0EE9EA: text-script op 1: draw a run of tiles into the character map
 * (0x61C000) from the packed pixel long at A6+0x0C. The run starts at the cell
 * (col,row) = (A5-0x78A4 + A6+0x12 + A6+0x16, A5-0x78A2 + A6+0x14), the count
 * is (A6+0x12 - 1) & 7 and each tile is the attribute word A6+0x10 << 9 with
 * the low byte taken from the nibble-to-ASCII table 0x0EEA36. The tiles are
 * stored back to front (the cursor 0x0EE84E computed is walked downwards). */
#include "bb_auto.h"

int Bb_0EE9EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, d1, d2, d3;

    /* 0x0EE9EA movem.l d1-d3,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x16u);      /* 0x0EE9EE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x78A4u))); /* 0x0EE9F2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a6 + 0x12u)));   /* 0x0EE9F6 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a6 + 0x14u);      /* 0x0EE9FA */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x78A2u))); /* 0x0EE9FE */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000EEA06u);                            /* 0x0EEA02 bsr.w 0x0EE84E */
    if (Bb_0EE84E(m, r) < 0)
        return -1;
    a0 = r->a[0];
    d1 = r->d[1];

    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 + 0x10u);      /* 0x0EEA06 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 8));        /* 0x0EEA0A */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 1));        /* 0x0EEA0C */
    d0 = rd32(m, a6 + 0x0Cu);                                /* 0x0EEA0E */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a6 + 0x12u);      /* 0x0EEA12 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));        /* 0x0EEA16 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 & 7u));        /* 0x0EEA18 */

    for (;;) {
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);              /* 0x0EEA1C move.b d0,d1 */
        d0 = (d0 >> 4) | (d0 << 28);                         /* 0x0EEA1E ror.l #4 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0xFu));  /* 0x0EEA20 */
        d3 = (d3 & 0xFFFFFF00u) |
             (uint32_t)rd8(m, 0x000EEA36u + (uint32_t)(uint16_t)d1); /* 0x0EEA24 */
        a0 -= 2u;                                            /* 0x0EEA28 */
        wr16(m, a0, (uint16_t)d3);                           /* 0x0EEA2A */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));    /* 0x0EEA2C dbra d2 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, r->a[7] + 0u);                         /* 0x0EEA30 movem.l */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = a0;
    r->a[7] += 16u;                                          /* 0x0EEA34 rts */
    return 0;
}
