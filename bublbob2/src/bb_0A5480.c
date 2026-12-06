/* ROM 0x0A5480: discard the wait argument and copy two display bytes to four sprite records.
 * Fix (full-register check): the abort capture stops at the rts (SP = entry + 2),
 * so the return-address pop is not modelled. */
#include "bb_auto.h"

int Bb_0A5480(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                 /* 0x0A5480 addq.l #2,a7 */
    uint32_t a2 = r->a[2] = r->a[5] - 0x6B38u;     /* 0x0A5482 */
    uint32_t a4 = r->a[4] = r->a[5] + 0x23BCu;     /* 0x0A5486 */

    wr8(m, a2 + 0x0Eu, rd8(m, a4 + 0x17u));       /* 0x0A548A */
    wr8(m, a2 + 0x2Eu, rd8(m, a4 + 0x18u));       /* 0x0A5490 */
    wr8(m, a2 + 0x4Eu, rd8(m, a4 + 0x18u));       /* 0x0A5496 */
    wr8(m, a2 + 0x6Eu, rd8(m, a4 + 0x17u));       /* 0x0A549C */
    r->pc = rd32(m, r->a[7]);                      /* 0x0A54A2 rts */
    /* The capture is aborted AT this rts, so its post SP is the one the addq
     * #2 left (entry SP + 2): the return-address pop is not modelled. */
    return 0;
}
