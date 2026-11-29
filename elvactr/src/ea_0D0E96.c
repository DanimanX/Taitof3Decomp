/* ROM 0x0D0E96: clear the three stage counters at A5+0x1CB8, A5+0x1CBC and
 * A5+0x1CC0 (called once per frame from the 0xC5720 update block, right
 * after the A5+0x1D14 write pointer helper at 0xC7868):
 *
 *   0D0E96  clr.l $1cc0(a5)
 *   0D0E9A  clr.l $1cb8(a5)
 *   0D0E9E  clr.l $1cbc(a5)
 *   0D0EA2  rts
 *
 * No registers are touched apart from SP (the rts pops the return address). */
#include "ea_auto.h"

int Ea_0D0E96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x1CC0u, 0u);                     /* 0x0D0E96 */
    wr32(m, a5 + 0x1CB8u, 0u);                     /* 0x0D0E9A */
    wr32(m, a5 + 0x1CBCu, 0u);                     /* 0x0D0E9E */

    r->a[7] = r->a[7] + 4u;                        /* 0x0D0EA2 rts */
    return 0;
}
