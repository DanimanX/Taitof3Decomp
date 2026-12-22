/* ROM 0x00FB24: end of the projectile special: back to the dispatcher 0x00EE56. */
#include "kk_auto.h"

int Kk_00FB24(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xF7u);              /* 0x00FB24 bclr.b #$3, $2(a2) */
    wr16(m, r->a[2] + 0x5Cu, 0u);                                    /* 0x00FB2A clr.w $5c(a2) */
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00FB2E clr.w $5e(a2) */
    r->pc = 0x00EE56u; return 0;                                     /* 0x00FB32 bra.w $ee56 */
}
