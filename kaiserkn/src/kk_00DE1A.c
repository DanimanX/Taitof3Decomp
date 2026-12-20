/* ROM 0x00DE1A: initialize knockback/launch velocity and gravity on fighter A2,
 * then tail-jump to 0x00DE50 (clears bit 7 of A2+0x03 and yields via jsr $A86
 * when A5+0x3C25 is non-zero). */
#include "kk_auto.h"

int Kk_00DE1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x34u, 0x00030000u);                              /* 0x00DE1A move.l #$30000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00DE22 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFC0000u);                              /* 0x00DE26 move.l #$fffc0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00DE2E clr.l $40(a2) */
    r->pc = 0x0000DE50u;                                           /* 0x00DE32 bra.b $de50 */
    return Kk_00DE50(m, r);
}
