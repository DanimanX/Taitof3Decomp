/* ROM 0x0C7FB0: fill the 232-word vertical-scroll band at 0x624630 (A5-0x7EC2
 * clear) or 0x624600 (set) with (2 - row) & 0x1FF, row = the high word of the
 * running 0x584 step - the per-row wrap offset of a tall playfield column. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits (as MAME's 68000 core
 * does: the 0x0C7FB0 capture shows D0 = 0xFFFF0000 -> 0xFFFFFFFF). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_0C7FB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, d3, a0;
    uint16_t cnt;

    /* 0x0C7FB0 tst.w -$7ec2(a5) ; bne.b $c7fde */
    a0 = (rd16(m, a5 - 0x7EC2u) == 0u) ? 0x00624630u  /* 0x0C7FBA */
                                       : 0x00624600u; /* 0x0C7FE2 */
    d0 = wset(r->d[0], 0x00E7u);                    /* 0x0C7FB6 move.w #$e7,d0 */
    d2 = 0x00000584u;                               /* 0x0C7FC0 move.l #$584,d2 */
    d1 = d2;                                        /* 0x0C7FC6 move.l d2,d1 */
    cnt = (uint16_t)d0;

    for (;;) {
        d3 = d1;                                    /* 0x0C7FC8 move.l d1,d3 */
        d3 = (d3 << 16) | (d3 >> 16);               /* 0x0C7FCA swap d3 */
        d3 = wset(d3, (uint16_t)((uint16_t)d3 - 2u));      /* 0x0C7FCC */
        d3 = wset(d3, (uint16_t)(0u - (uint16_t)d3));      /* 0x0C7FCE neg.w */
        d3 = wset(d3, (uint16_t)((uint16_t)d3 & 0x01FFu)); /* 0x0C7FD0 */
        wr16(m, a0, (uint16_t)d3);                  /* 0x0C7FD4 move.w d3,(a0)+ */
        a0 += 2u;
        d1 = d1 + d2;                               /* 0x0C7FD6 add.l d2,d1 */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0C7FD8 dbra d0 */
        if (cnt == 0xFFFFu)
            break;
    }
    d0 = wset(d0, cnt);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x0C7FDC / 0x0C8002 rts */
    return 0;
}
