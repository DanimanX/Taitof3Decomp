/* ROM 0x0CC684: advance the two A5+0x1C4E/0x1C50 counters (clamped at 0x140,
 * the second creeping up once the first passes 0x60) while the flag pair at
 * A5+0x1C4B/0x1C32 allows it, then re-aim the two stage objects pointed to by
 * A5+0x1C70/0x1C74: sprite codes 0xD000D7 / 0xC000C7, clip words and a
 * +-counter/4 widened window at +0x26/+0x34. */
#include "ea_auto.h"

int Ea_0CC684(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0];
    uint16_t w;

    /* 0x0CC684 tst.b 0x1C4B(a5) ; beq 0x0CC690 */
    if (rd8(m, a5 + 0x1C4Bu) != 0u) {
        /* 0x0CC68A tst.b 0x1C32(a5) ; 0x0CC68E bne 0x0CC6C2 */
        if (rd8(m, a5 + 0x1C32u) != 0u)
            goto lCC6C2;
    }
    /* 0x0CC690 tst.w 0x1C5A(a5) ; 0x0CC694 bpl 0x0CC6C2 */
    if ((int16_t)rd16(m, a5 + 0x1C5Au) >= 0)
        goto lCC6C2;

    /* 0x0CC696 addq.w #1,0x1C4E(a5) */
    w = (uint16_t)(rd16(m, a5 + 0x1C4Eu) + 1u);
    wr16(m, a5 + 0x1C4Eu, w);
    /* 0x0CC69A cmpi.w #0x60,0x1C4E(a5) ; 0x0CC6A0 ble 0x0CC6A6 */
    if ((int16_t)w > 0x60) {
        /* 0x0CC6A2 addq.w #1,0x1C50(a5) */
        wr16(m, a5 + 0x1C50u, (uint16_t)(rd16(m, a5 + 0x1C50u) + 1u));
    }
    /* 0x0CC6A6 cmpi.w #0x140,0x1C4E(a5) ; 0x0CC6AC ble 0x0CC6B4 */
    if ((int16_t)rd16(m, a5 + 0x1C4Eu) > 0x140) {
        /* 0x0CC6AE move.w #0x140,0x1C4E(a5) */
        wr16(m, a5 + 0x1C4Eu, 0x0140u);
    }
    /* 0x0CC6B4 cmpi.w #0x140,0x1C50(a5) ; 0x0CC6BA ble 0x0CC6C2 */
    if ((int16_t)rd16(m, a5 + 0x1C50u) > 0x140) {
        /* 0x0CC6BC move.w #0x140,0x1C50(a5) */
        wr16(m, a5 + 0x1C50u, 0x0140u);
    }

lCC6C2:                                         /* 0x0CC6C2 */
    d0 = rd32(m, a5 + 0x1C70u);
    if (d0 != 0u) {
        a0 = d0;                                /* 0x0CC6C8 movea.l d0,a0 */
        /* 0x0CC6CA move.w 0x1C4E(a5),d0 ; 0x0CC6CE lsr.w #2,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 + 0x1C4Eu) >> 2);
        wr32(m, a0 + 0x2Cu, 0x00D000D7u);       /* 0x0CC6D0 */
        wr32(m, a0 + 0x3Cu, 0x00D000D7u);       /* 0x0CC6D8 */
        wr16(m, a0 + 0x24u, 0x0220u);           /* 0x0CC6E0 */
        wr16(m, a0 + 0x36u, 0x035Fu);           /* 0x0CC6E6 */
        /* 0x0CC6EC move.w #0x2BF,d1 ; 0x0CC6F0 move.w #0x2C0,d2 */
        d1 = (d1 & 0xFFFF0000u) | 0x02BFu;
        d2 = (d2 & 0xFFFF0000u) | 0x02C0u;
        /* 0x0CC6F4 sub.w d0,d1 ; 0x0CC6F6 add.w d0,d2 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - (uint16_t)d0);
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d0);
        wr16(m, a0 + 0x26u, (uint16_t)d1);      /* 0x0CC6F8 */
        wr16(m, a0 + 0x34u, (uint16_t)d2);      /* 0x0CC6FC */
    }

    /* 0x0CC700 move.l 0x1C74(a5),d0 ; 0x0CC704 beq 0x0CC73E */
    d0 = rd32(m, a5 + 0x1C74u);
    if (d0 == 0u)
        goto lCC73E;
    a0 = d0;                                    /* 0x0CC706 movea.l d0,a0 */
    /* 0x0CC708 move.w 0x1C50(a5),d0 ; 0x0CC70C lsr.w #2,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 + 0x1C50u) >> 2);
    wr32(m, a0 + 0x2Cu, 0x00C000C7u);           /* 0x0CC70E */
    wr32(m, a0 + 0x3Cu, 0x00C000C7u);           /* 0x0CC716 */
    wr16(m, a0 + 0x24u, 0x0220u);               /* 0x0CC71E */
    wr16(m, a0 + 0x36u, 0x035Fu);               /* 0x0CC724 */
    /* 0x0CC72A..0x0CC734 */
    d1 = (d1 & 0xFFFF0000u) | 0x02BFu;
    d2 = (d2 & 0xFFFF0000u) | 0x02C0u;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - (uint16_t)d0);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d0);
    wr16(m, a0 + 0x26u, (uint16_t)d1);          /* 0x0CC736 */
    wr16(m, a0 + 0x34u, (uint16_t)d2);          /* 0x0CC73A */

lCC73E:                                         /* 0x0CC73E rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}
