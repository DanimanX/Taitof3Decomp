/* ROM 0x14E854: reset the two elevator call-panel counter blocks - clear the
 * A5+0x3750 / +0x3756 / +0x375C timers and run 0x14E8A8 twice (D0 = panel,
 * D1 = neighbour panel, D2 = input bit group 0x38/0x39, D7 = P1/P2 input
 * byte) with the block pairs at A5+0x373C / A5+0x3746 swapped. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits, as MAME's 68000 core
 * does. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_14E854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t fp;

    /* 0x14E854 movem.l d0-d7/a0-a4,-(a7) */
    fp = sp - 52u;
    r->a[7] = fp;
    wr32(m, fp + 0u, d0);
    wr32(m, fp + 4u, d1);
    wr32(m, fp + 8u, d2);
    wr32(m, fp + 12u, r->d[3]);
    wr32(m, fp + 16u, r->d[4]);
    wr32(m, fp + 20u, r->d[5]);
    wr32(m, fp + 24u, r->d[6]);
    wr32(m, fp + 28u, d7);
    wr32(m, fp + 32u, a0);
    wr32(m, fp + 36u, a1);
    wr32(m, fp + 40u, r->a[2]);
    wr32(m, fp + 44u, r->a[3]);
    wr32(m, fp + 48u, r->a[4]);

    wr16(m, a5 + 0x3750u, 0u);                      /* 0x14E858 move.w #$0 */
    wr16(m, a5 + 0x3756u, 0u);                      /* 0x14E85E move.w #$0 */
    wr16(m, a5 + 0x375Cu, 0u);                      /* 0x14E864 move.w #$0 */

    /* 0x14E86A..0x14E87E: P1 side, block A5+0x373C <- A5+0x3746 */
    d0 = wset(d0, 0u);
    d1 = wset(d1, 1u);
    d2 = wset(d2, 0x0038u);
    d7 = (d7 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F47u); /* 0x14E876 move.b */
    a0 = a5 + 0x373Cu;
    a1 = a5 + 0x3746u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x0014E886u);                   /* 0x14E882 bsr.w $14e8a8 */
    Ea_14E8A8(m, r);

    /* 0x14E886..0x14E89A: P2 side, block A5+0x3746 <- A5+0x373C */
    d0 = wset(d0, 1u);
    d1 = wset(d1, 0u);
    d2 = wset(d2, 0x0039u);
    d7 = (d7 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F43u); /* 0x14E892 move.b */
    a0 = a5 + 0x3746u;
    a1 = a5 + 0x373Cu;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x0014E8A2u);                   /* 0x14E89E bsr.w $14e8a8 */
    Ea_14E8A8(m, r);

    /* 0x14E8A2 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, fp + 0u);
    r->d[1] = rd32(m, fp + 4u);
    r->d[2] = rd32(m, fp + 8u);
    r->d[3] = rd32(m, fp + 12u);
    r->d[4] = rd32(m, fp + 16u);
    r->d[5] = rd32(m, fp + 20u);
    r->d[6] = rd32(m, fp + 24u);
    r->d[7] = rd32(m, fp + 28u);
    r->a[0] = rd32(m, fp + 32u);
    r->a[1] = rd32(m, fp + 36u);
    r->a[2] = rd32(m, fp + 40u);
    r->a[3] = rd32(m, fp + 44u);
    r->a[4] = rd32(m, fp + 48u);
    r->a[7] = sp + 4u;                              /* 0x14E8A6 rts */
    return 0;
}
