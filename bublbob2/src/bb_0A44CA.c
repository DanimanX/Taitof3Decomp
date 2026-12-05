/* ROM 0x0A44CA: tail of the 0x0A4482 loop — drop the pushed word, step the
 * dbra counter D3 and, when it expires, pop D0-D3/A4 and return.
 *
 *   0A44CA  548F        addq.l #$2,a7
 *   0A44CC  51CB FFB8   dbra   d3,0x0A4486
 *   0A44D0  4CDF 100F   movem.l (a7)+,d0-d3/a4
 *   0A44D4  4E75        rts
 *
 * Capture: injected call at hook 0x01B6E0 with D3 = 0, six stacked longs (the
 * last two, 0x00000040 and 0x12340000, place the rts return address
 * 0x00401234 at SP+22) and the post taken at that address. Pre SP 0x0041E7DC
 * -> post SP 0x0041E7F6 (+2 addq, +20 movem, +4 rts), with D0-D3/A4 taken from
 * SP+2..SP+18.
 *
 * The loop-back target 0x0A4486 is 0x0A4482's Line-A $A010 yield loop, which
 * no capture of this entry can observe: that path returns -1. */
#include "bb_auto.h"

int Bb_0A44CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d3 = r->d[3];
    uint32_t sp;

    r->a[7] += 2u;                             /* 0x0A44CA addq.l #$2,a7 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0A44CC dbra d3 */
    r->d[3] = d3;
    if ((uint16_t)d3 != 0xFFFFu)               /* 0x0A44CE bne 0x0A4486 */
        return -1;                             /* 0x0A4486 Line-A $A010 yield loop, not reached */

    sp = r->a[7];                              /* 0x0A44D0 movem.l (a7)+,d0-d3/a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->a[4] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;
    r->a[7] += 4u;                             /* 0x0A44D4 rts */
    return 0;
}
