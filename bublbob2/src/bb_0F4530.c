/* ROM 0x0F4530: if the 8x8-table entry for (row (A0)-1, column 2(A0)) is
 * set (word at A5-0x71FA, byte at A5-0x7219), clear both and queue the
 * 5-byte command 05 8F <row> <col> <byte> through 0x0F4238. */
#include "bb_auto.h"

int Bb_0F4530(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a2, a3;
    uint32_t d0;

    d0 = rd8(m, a0);                            /* 0x0F4530 moveq #0 ; move.b (a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0F4534 subi.w #1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 << 3); /* 0x0F4538 asl.w #3 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u)); /* 0x0F453A add.b 2(a0),d0 */
    a3 = a5 - 0x71FAu + (uint32_t)((int32_t)(int16_t)d0 * 2); /* 0x0F453E lea $8e06(a5,d0.w*2) */
    r->a[3] = a3;
    if (rd16(m, a3) == 0u) {                    /* 0x0F4544 tst.w ; beq */
        r->d[0] = d0;
        r->a[7] += 4u;
        return 0;
    }
    a2 = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)d0; /* 0x0F4548 lea $8de7(a5,d0.w) */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);       /* 0x0F454E move.b (a2),d0 */
    if ((uint8_t)d0 == 0u) {                    /* 0x0F4550 beq */
        r->d[0] = d0;
        r->a[2] = a2;
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, a3, 0u);                            /* 0x0F4552 clr.w (a3) */
    wr8(m, a2, 0u);                             /* 0x0F4554 clr.b (a2) */
    a2 = a5 - 0x72C0u;                          /* 0x0F4556 */
    wr16(m, a2, 0x058Fu);                       /* 0x0F455A */
    wr8(m, a2 + 2u, rd8(m, a0));                /* 0x0F455E */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x0F4560 */
    wr8(m, a2 + 4u, (uint8_t)d0);               /* 0x0F4564 */
    r->d[0] = d0;
    r->a[2] = a2 + 5u;
    push_long(m, r, 0x000F456Au);               /* 0x0F4566 bsr.w 0x0F4238 */
    Bb_0F4238(m, r);
    r->a[7] += 4u;                              /* 0x0F456A rts */
    return 0;
}
