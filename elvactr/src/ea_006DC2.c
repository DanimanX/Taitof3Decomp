/* ROM 0x006DC2: swap-word copy 2048 longs from ROM 0x10F5C to Work RAM 0x61E000 */
#include "ea_auto.h"

int Ea_006DC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x10F5C;                          /* 0x006DC2 lea.l $10f5c.l, a0 */
    uint32_t a1 = 0x61E000;                         /* 0x006DCC lea.l $61e000.l, a1 */
    uint32_t d1;
    uint16_t d0_w = (uint16_t)r->d[0];              /* 0x006DC8 move.w #$7ff, d0 */
    d0_w = 0x7FF;

    for (uint16_t i = 0; i < 0x800; i++) {          /* 0x006DD2 loop start */
        d1 = rd32(m, a0);                           /* 0x006DD2 move.l (a0)+, d1 */
        a0 += 4;
        d1 = (d1 << 16) | (d1 >> 16);               /* 0x006DD4 swap d1 */
        wr32(m, a1, d1);                            /* 0x006DD6 move.l d1, (a1)+ */
        a1 += 4;
        d0_w--;                                     /* 0x006DD8 dbra d0, $6dd2 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;       /* 0x006DDC rts */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4;
    return 0;
}
