/* ROM 0x041A3E: clear the status word at +0x00 of 10 0x14-byte slots starting at A4+0xA0. */
#include "gl_auto.h"

int Gl_041A3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0xA0u;                       /* 0x041A3E lea.l $a0(a4), a0 */
    uint16_t d0 = 9u;                                    /* 0x041A42 move.w #$9, d0 */

    r->d[1] &= 0xFFFF0000u;                              /* 0x041A46 clr.w d1 */
    for (;;) {
        wr16(m, a0, 0u);                                 /* 0x041A48 move.w d1, (a0) */
        a0 += 0x14u;                                     /* 0x041A4A adda.w #$14, a0 */
        d0 = (uint16_t)(d0 - 1u);                        /* 0x041A4E dbra d0, $41a48 */
        if (d0 == 0xFFFFu)
            break;
    }

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                       /* 0x041A52 rts */
    return 0;
}
