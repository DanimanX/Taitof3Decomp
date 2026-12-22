/* ROM 0x016634: fighter move code reached through the jump table at 0x0153B2: 0x016634 (animation 0x4E). */
#include "kk_auto.h"

int Kk_016634(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[5] = 0x30000u;                                                /* 0x016634 move.l #$30000, d5 */
    r->d[6] = 0x60000u;                                                /* 0x01663A move.l #$60000, d6 */
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x016640..0x016646 move.w #$4e, $5a(a2) ; bra.b $16696 */
    r->pc = 0x016696u; return 0;
}
