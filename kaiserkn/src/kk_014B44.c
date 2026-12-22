/* ROM 0x014B44: fighter move code reached through the jump table at 0x013AA6: 0x014B44 (animation 0x4E). */
#include "kk_auto.h"

int Kk_014B44(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[5] = 0x20000u;                                                /* 0x014B44 move.l #$20000, d5 */
    r->d[6] = 0xFFFFF000u;                                             /* 0x014B4A move.l #$fffff000, d6 */
    r->d[7] = 0x40000u;                                                /* 0x014B50 move.l #$40000, d7 */
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x014B56..0x014B5C move.w #$4e, $5a(a2) ; bra.b $14bc4 */
    r->pc = 0x014BC4u; return 0;
}
