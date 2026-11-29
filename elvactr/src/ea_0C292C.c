/* ROM 0x0C292C: script-VM sign predicate -- tst.w $32(a4) ; smi.b d0 ;
 * ext.w d0 ; rts.  D0's low word becomes 0xFFFF when the signed word at
 * A4+0x32 is negative and 0x0000 when it is not; D0's high word and every
 * other register (and all memory) are left alone. */
#include "ea_auto.h"

int Ea_0C292C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = rd16(m, r->a[4] + 0x32u);          /* 0x0C292C tst.w $32(a4) */
    uint32_t v = (w & 0x8000u) ? 0xFFFFu : 0u;      /* 0x0C2930 smi.b d0
                                                     * 0x0C2932 ext.w d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                  /* 0x0C2934 rts */
    return 0;
}
