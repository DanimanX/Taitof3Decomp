/* ROM 0x00393C: clear coin-lockout bits 2 and 3 in -$5D87(A5) (0x402279). */
#include "gl_auto.h"

int Gl_00393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;          /* 0x402279 */

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x04u)); /* 0x00393C bclr.b #$2, -$5d87(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x08u)); /* 0x003942 bclr.b #$3, -$5d87(a5) */

    r->a[7] += 4u;                              /* 0x003948 rts */
    return 0;
}
