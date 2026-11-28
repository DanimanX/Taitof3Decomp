/* ROM 0x131C04: swap the 16-bit words at A0 and A0+4 in Work RAM */
#include "ea_auto.h"

int Ea_131C04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint16_t v0 = rd16(m, a0);
    uint16_t v4 = rd16(m, a0 + 4);

    r->d[0] = (d0 & 0xFFFF0000u) | v0;   /* 0x131C04 move.w (a0), d0 */
    wr16(m, a0, v4);                     /* 0x131C06 move.w $4(a0), (a0) */
    wr16(m, a0 + 4, v0);                 /* 0x131C0A move.w d0, $4(a0) */
    r->a[7] = r->a[7] + 4u;              /* 0x131C0E rts */
    return 0;
}
