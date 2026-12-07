/* ROM 0x0B0128: clear bit 2 (MSB-offset 5) of byte at A4+0x5E, set A4+0x1C to 0xB0DF8, set A4+0x20 to A4+0x34, clear word at A4+0x44 */
#include "ea_auto.h"

int Ea_0B0128(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr8(m, a4 + 0x005Eu, rd8(m, a4 + 0x005Eu) & 0xFBu); /* 0x0B0128 bfclr $5e(a4){5:1} */
    wr32(m, a4 + 0x001Cu, 0x0000b0df8u);                 /* 0x0B012E move.l #$b0df8, $1c(a4) */
    r->a[0] = a4 + 0x0034u;                               /* 0x0B0136 lea.l $34(a4), a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                       /* 0x0B013A move.l a0, $20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                            /* 0x0B013E clr.w $44(a4) */

    r->a[7] = sp + 4u;                                    /* 0x0B0142 rts */
    return 0;
}
