/* ROM 0x002BE0: clear 144 words (0x90 bytes) starting at A5-0x28C (0x40FD74) */
#include "kk_auto.h"

int Kk_002BE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;                                    /* 0x002BE0 lea.l -$28c(a5), a0 */
    int32_t  d0;

    a0 = r->a[5] - 0x28Cu;
    r->a[0] = a0;

    d0 = 0x8F;                                      /* 0x002BE4 move.w #$8f, d0 */

    do {                                           /* 0x002BE8 clr.w (a0)+ */
        wr16(m, a0, 0u);
        a0 += 2u;
    } while (--d0 != -1);                          /* 0x002BEA dbra d0, $2be8 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0);      /* move.w and dbra keep the high word */

    r->a[7] += 4u;                                 /* 0x002BEE rts */
    return 0;
}
