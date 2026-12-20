/* ROM 0x014EEC: configure projectile/jump attack velocity ($34=0x10000, $3C=0x80000) and action 0x5C, then branch to 0x014F62. */
#include "kk_auto.h"

int Kk_014EEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x34u, 0x00010000u);  /* 0x014EEC move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x00080000u);  /* 0x014EF4 move.l #$80000, $3c(a2) */
    wr16(m, a2 + 0x5Au, 0x005Cu);      /* 0x014EFC move.w #$5c, $5a(a2) */
    return Kk_014F62(m, r);            /* 0x014F02 bra.b $14f62 */
}
