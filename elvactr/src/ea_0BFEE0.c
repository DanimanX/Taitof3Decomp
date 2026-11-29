/* ROM 0x0BFEE0: return -1 (word) if A4+0xB2 == 2 and long A4+0x76 equals long A3+0x18, else 0 */
#include "ea_auto.h"

int Ea_0BFEE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (rd16(m, r->a[4] + 0xB2u) != 2u) {          /* 0x0BFEE0 cmpi.w ; bne.w 0xBFF46 */
        r->d[0] = 0u;                              /* 0x0BFF46 moveq #0,d0 ; rts */
    } else {
        uint32_t d0 = rd32(m, r->a[4] + 0x76u);    /* 0x0BFEEA */
        uint32_t v = rd32(m, r->a[3] + 0x18u);     /* 0x0BFEEE cmp.l */
        uint32_t b = (d0 == v) ? 0xFFu : 0x00u;    /* 0x0BFEF2 seq.b */
        uint32_t w = b ? 0xFFFFu : 0u;             /* 0x0BFEF4 ext.w */
        r->d[0] = (d0 & 0xFFFF0000u) | w;
    }
    r->a[7] = sp + 4u;                             /* rts */
    return 0;
}
