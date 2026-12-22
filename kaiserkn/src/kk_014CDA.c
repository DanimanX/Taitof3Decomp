/* ROM 0x014CDA: fighter move code reached through the jump table at 0x013AA6: 0x014CDA (animation 0x56). */
#include "kk_auto.h"

int Kk_014CDA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x014CDA..0x014CE0 move.w #$56, $5a(a2) ; bra.b $14d00 */
    r->pc = 0x014D00u; return 0;
}
