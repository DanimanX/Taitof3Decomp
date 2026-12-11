/* ROM 0x0479E0: Arm the left-wing 0x0479F0 callback with initial depth speed 0x1C0 and fall into it. */
#include "gl_auto.h"

int Gl_0479E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0094u, 0x000479F0u);             /* 0x0479E0 move.l #$479f0, $94(a4) */
    wr32(m, a4 + 0x00B0u, 0x000001C0u);             /* 0x0479E8 move.l #$1c0, $b0(a4) */
    return Gl_0479F0(m, r);                         /* falls into 0x0479F0 */
}
