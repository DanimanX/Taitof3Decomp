/* ROM 0x0A8214: set a4+0x52 to 5 or -5 depending on whether a4+0xAC is zero */
#include "ea_auto.h"

int Ea_0A8214(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0_low = 5u;                             /* 0x0A8214 move.w #$5,d0 */
    if (rd16(m, a4 + 0xACu) != 0) {                  /* 0x0A8218 tst.w $ac(a4) */
        d0_low = (uint16_t)(-(int16_t)d0_low);       /* 0x0A821E neg.w d0 */
    }
    wr16(m, a4 + 0x52u, d0_low);                    /* 0x0A8220 move.w d0,$52(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_low;     /* 0x0A8224 rts */
    r->a[7] = r->a[7] + 4u;                          /* 0x0A8224 rts */
    return 0;
}
