/* ROM 0x00DD0E: reaction to a hit (A2+0x58 of the table at 0x00CD98), number 0x25: only the start speeds; the shared part is 0x00DD88. */
#include "kk_auto.h"

int Kk_00DD0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x00DD0E move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00DD16 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFF0000u);                                  /* 0x00DD1A move.l #$ffff0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00DD22..0x00DD2A move.l #$ffffc000, $40(a2) ; bra.b $dd88 */
    r->pc = 0x00DD88u; return 0;
}
