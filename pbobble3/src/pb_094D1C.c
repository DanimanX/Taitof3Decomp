/* ROM 0x094D1C: initialize character-select countdown A5-0x3F4 to 0x293, advance state A5-0x3F8, and fall through to Pb_094D26. */
#include "pb_auto.h"

int Pb_094D1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x03F4u, 0x0293u);                 /* 0x094D1C move.w #$293, -$3f4(a5) */
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094D22 addq.w #$1, -$3f8(a5) */
    return Pb_094D26(m, r);                         /* 0x094D26..0x094D6A fall through to Pb_094D26 */
}
