/* ROM 0x014CF2: fighter move code reached through the jump table at 0x013AA6: 0x014CF2 (animation 0x59). */
#include "kk_auto.h"

int Kk_014CF2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x014CF2..0x014CF8 move.w #$59, $5a(a2) ; bra.b $14d00 */
    r->pc = 0x014D00u; return 0;
}
