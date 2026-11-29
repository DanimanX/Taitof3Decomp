/* ROM 0x0C1A8C: add offsets from A4+0x48/0x4A to A4+0xA0/0xA4 */
#include "ea_auto.h"

int Ea_0C1A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v0 = rd16(m, a4 + 0x48u);             /* 0x0C1A8C move.w $48(a4), d0 */
    uint16_t v1 = rd16(m, a4 + 0x4Au);             /* 0x0C1A90 move.w $4a(a4), d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v0;        /* 0x0C1A8C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | v1;        /* 0x0C1A90 */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + v0)); /* 0x0C1A94 add.w d0, $a0(a4) */
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + v1)); /* 0x0C1A98 add.w d1, $a4(a4) */
    r->a[7] = r->a[7] + 4u;                        /* 0x0C1A9C rts */
    return 0;
}
