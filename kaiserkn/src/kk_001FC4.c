/* ROM 0x001FC4: zero-fill D1 bytes (D1 >> 1 words, at least 1 word) starting at A0. */
#include "kk_auto.h"

int Kk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1] >> 1;                       /* 0x001FC6 lsr.l #$1, d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);   /* 0x001FC8 subq.w #$1, d1 */

    r->d[0] &= 0xFFFF0000u;                           /* 0x001FC4 clr.w d0 */
    do {
        wr16(m, a0, 0u);                              /* 0x001FCA move.w d0, (a0)+ */
        a0 += 2u;
    } while ((cnt--) != 0u);                          /* 0x001FCC dbra d1, $1fca */

    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                    /* 0x001FD0 rts */
    return 0;
}
