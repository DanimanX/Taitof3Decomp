/* ROM 0x00391A: clear coin-lockout bits 0 and 1 in -$5D87(A5) (0x402279). */
#include "gl_auto.h"

int Gl_00391A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;          /* 0x402279 */

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u)); /* 0x00391A bclr.b #$0, -$5d87(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x02u)); /* 0x003920 bclr.b #$1, -$5d87(a5) */

    r->a[7] += 4u;                              /* 0x003926 rts */
    return 0;
}
