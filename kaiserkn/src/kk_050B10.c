/* ROM 0x050B10: compute ((A2+4) + (A3+4)) / 2 - 0xA00000 in D0, clamped to >= 0. */
#include "kk_auto.h"

int Kk_050B10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[2] + 4u) + rd32(m, r->a[3] + 4u);  /* 0x050B10..0x050B14 move.l $4(a2), d0 ; add.l $4(a3), d0 */

    d0 = (uint32_t)((int32_t)d0 >> 1) - 0x00A00000u;               /* 0x050B18..0x050B1A asr.l #$1, d0 ; subi.l #$a00000, d0 */
    if ((int32_t)d0 < 0) {                                         /* 0x050B20 bpl.b $50b24 */
        d0 = 0u;                                                   /* 0x050B22 moveq #$0, d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x050B24 rts */
    return 0;
}
