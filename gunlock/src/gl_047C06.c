/* ROM 0x047C06: Arm the right-wing 0x047C16 callback with initial depth speed 0x1C0 and fall into it. */
#include "gl_auto.h"

int Gl_047C06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00C4u, 0x00047C16u);             /* 0x047C06 move.l #$47c16, $c4(a4) */
    wr32(m, a4 + 0x00E0u, 0x000001C0u);             /* 0x047C0E move.l #$1c0, $e0(a4) */
    return Gl_047C16(m, r);                         /* falls into 0x047C16 */
}
