/* ROM 0x000CFA: integrate a table of 0x18-byte motion records at A2 and pack
 * one 32-bit pixel per record into A3.  For each record: add the velocity
 * longs at +0xC/+0x10/+0x14 into the position longs at +0/+0x4/+0x8, then take
 * the new word at +0 as D0.w, the byte-2 of the new +0x4 long as D0.b,
 * and byte-2 of the new +0x8 long as D0's low byte.  D6+1 records, then
 * A2/A3 are restored from D4/D5. */
#include "ea_auto.h"

int Ea_000CFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d6 = r->d[6];
    uint32_t d4, d5;

    d4 = a2;                                            /* 0x000CFA move.l a2,d4 */
    d5 = a3;                                            /* 0x000CFC move.l a3,d5 */
    d6 = (d6 & 0xFFFF0000u) | ((d6 - 1u) & 0xFFFFu);    /* 0x000CFE subq.w #1,d6 */

    for (;;) {                                          /* 0x000D00 */
        d2 = rd32(m, a2 + 0x0Cu);                       /* move.l $c(a2),d2 */
        wr32(m, a2 + 0u, rd32(m, a2 + 0u) + d2);        /* add.l d2,(a2) */
        d0 = rd32(m, a2 + 0u);                          /* move.l (a2),d0 */

        d2 = rd32(m, a2 + 0x10u);                       /* move.l $10(a2),d2 */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);        /* add.l d2,$4(a2) */
        d1 = rd32(m, a2 + 4u);                          /* move.l $4(a2),d1 */
        d1 >>= 8;                                       /* lsr.l #8,d1 */
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);       /* move.w d1,d0 */

        d2 = rd32(m, a2 + 0x14u);                       /* move.l $14(a2),d2 */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d2);        /* add.l d2,$8(a2) */
        d1 = rd32(m, a2 + 8u);                          /* move.l $8(a2),d1 */
        d1 = (d1 << 16) | (d1 >> 16);                   /* swap d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);         /* move.b d1,d0 */

        wr32(m, a3, d0);                                /* move.l d0,(a3)+ */
        a3 += 4u;
        a2 += 0x18u;                                    /* lea $18(a2),a2 */

        d6 = (d6 & 0xFFFF0000u) | ((d6 - 1u) & 0xFFFFu); /* dbra d6 */
        if ((d6 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    a2 = d4;                                            /* 0x000D32 movea.l d4,a2 */
    a3 = d5;                                            /* 0x000D34 movea.l d5,a3 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;                             /* 0x000D36 rts */
    return 0;
}
