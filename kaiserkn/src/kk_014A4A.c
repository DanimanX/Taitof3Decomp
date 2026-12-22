/* ROM 0x014A4A: fighter move code reached through the jump table at 0x013AA6: 0x014A4A (animation 0x4A). */
#include "kk_auto.h"

int Kk_014A4A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[6] = 0x1u;                                                    /* 0x014A4A moveq #$1, d6 */
    wr16(m, a2 + 0x5Au, 0x004Au);                                      /* 0x014A4C..0x014A52 move.w #$4a, $5a(a2) ; bra.b $14a70 */
    r->pc = 0x014A70u; return 0;
}
