/* ROM 0x0A81F0: set A4+0x52 to 7 or -7 depending on A4+0xAC */
#include "ea_auto.h"

int Ea_0A81F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v = rd16(m, a4 + 0xACu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 7u;          /* 0x0A81F0 move.w #$7, d0 */
    if (v != 0) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFF9u; /* 0x0A81FA neg.w d0 */
    }
    wr16(m, a4 + 0x52u, (uint16_t)r->d[0]);          /* 0x0A81FC move.w d0, $52(a4) */

    r->a[7] = sp + 4u;                               /* 0x0A8200 rts */
    return 0;
}
