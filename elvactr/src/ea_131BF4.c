/* ROM 0x131BF4: swap the two 16-bit values at A0+2 and A0+4 */
#include "ea_auto.h"

int Ea_131BF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t v4 = rd16(m, a0 + 4);          /* 0x131BF4 move.w $4(a0), d0 */
    uint16_t v2 = rd16(m, a0 + 2);          /* 0x131BF8 move.w $2(a0), $4(a0) */
    wr16(m, a0 + 4, v2);                    /* 0x131BF8 */
    wr16(m, a0 + 2, v4);                    /* 0x131BFE move.w d0, $2(a0) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v4; /* 0x131BF4 */
    r->a[7] = r->a[7] + 4u;                 /* 0x131C02 rts */
    return 0;
}
