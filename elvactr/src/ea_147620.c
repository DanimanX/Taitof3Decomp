/* ROM 0x147620: append one 0x20-byte line-sprite record from the 32-byte table
 * at 0x147D30 (indexed by (D2.w - 0x20) << 5) to the buffer pointer at
 * A4+0x36, then advance the caller's D0/D1 by the entry's +0xC/+0x10 longs:
 *
 *   147620  D2 = (D2 - 0x20) << 5 ; A2 = 0x147D30 + (int16)D2
 *   147630  tst.w D2 ; beq 147696          (entry 0x20: nothing to append)
 *   147636  A3 = (A4+0x36).l ; copy the entry's +0/+0xC/+0x8,
 *           A3+4 = D0, A3+8 = D1, A3+0x14 = 0x140, A3+0x18 = A4+0x2A,
 *           A3+0x1C = (A2+0x14)
 *   14765E  A3+4 += (A2+0x18) ; A3+8 += (A2+0x1C)
 *   14766E  A4+0x2A = (A4+0x2A + 1) & 7 ; A4+0x36 += 0x20
 *   147680  A4+0x34 -= 1 ; while it stays >= 0
 *           else A4+0x34 = 0x11F and A4+0x36 = A4+0x44
 *   147696  D0 += (A2+0xC) ; D1 += (A2+0x10) ; rts */
#include "ea_auto.h"

int Ea_147620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], a2, a3;

    /* 0x147620..0x14762E: table index */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x0020u));
    a3 = rd32(m, a4 + 0x0036u);
    a2 = 0x00147D30u;
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 5));      /* 0x14762C lsl.w #5 */
    a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;        /* 0x14762E adda.w d2,a2 */

    if ((uint16_t)d2 != 0u) {                              /* 0x147630 beq 0x147696 */
        /* 0x147636..0x14766A: build the record and bias D0/D1 */
        wr32(m, a3 + 0x0000u, rd32(m, a2));                /* move.l (a2),(a3) */
        wr32(m, a3 + 0x0004u, d0);                         /* 0x147638 */
        wr32(m, a3 + 0x0008u, d1);                         /* 0x14763C */
        wr32(m, a3 + 0x000Cu, rd32(m, a2 + 0x0004u));      /* 0x147640 */
        wr32(m, a3 + 0x0010u, rd32(m, a2 + 0x0008u));      /* 0x147646 */
        wr16(m, a3 + 0x0014u, 0x0140u);                    /* 0x14764C */
        wr16(m, a3 + 0x0018u, rd16(m, a4 + 0x002Au));      /* 0x147652 */
        wr32(m, a3 + 0x001Cu, rd32(m, a2 + 0x0014u));      /* 0x147658 */
        d3 = rd32(m, a2 + 0x0018u);                        /* 0x14765E */
        d4 = rd32(m, a2 + 0x001Cu);                        /* 0x147662 */
        wr32(m, a3 + 0x0004u, rd32(m, a3 + 0x0004u) + d3); /* 0x147666 */
        wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d4); /* 0x14766A */

        /* 0x14766E..0x147672: the two-bit ring counter */
        wr16(m, a4 + 0x002Au, (uint16_t)(rd16(m, a4 + 0x002Au) + 1u));
        wr16(m, a4 + 0x002Au, (uint16_t)(rd16(m, a4 + 0x002Au) & 0x0007u));

        /* 0x147678..0x147680: next record, one slot left */
        wr32(m, a4 + 0x0036u, rd32(m, a4 + 0x0036u) + 0x20u);
        {
            uint16_t left = (uint16_t)(rd16(m, a4 + 0x0034u) - 1u);

            wr16(m, a4 + 0x0034u, left);
            if ((int16_t)left < 0) {                       /* 0x147684 bpl 0x147696 */
                wr16(m, a4 + 0x0034u, 0x011Fu);            /* 0x147688 */
                a3 = a4 + 0x0044u;                         /* 0x14768E lea $44(a4),a3 */
                wr32(m, a4 + 0x0036u, a3);                 /* 0x147692 */
            }
        }
    }

    /* 0x147696: the caller's cursor advance */
    d0 = d0 + rd32(m, a2 + 0x000Cu);
    d1 = d1 + rd32(m, a2 + 0x0010u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                     /* 0x14769E rts */
    return 0;
}
