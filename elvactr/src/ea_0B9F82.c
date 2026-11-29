/* ROM 0x0B9F82: count down the 16-bit script/state wait counter at 0x54(A4)
 * (A4 = the handler's context block) and return. Called from the segment
 * handler table at 0xBA0C0; a word decrement with wrap (0 -> 0xFFFF).
 *
 *   0B9F82  subq.w #1,$54(a4)
 *   0B9F86  rts
 *
 * Only that word changes; no register is touched (subq.w leaves D0-D7/A0-A6
 * intact, and the condition codes are not observable to the caller). */
#include "ea_auto.h"

int Ea_0B9F82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x54u, (uint16_t)(rd16(m, a4 + 0x54u) - 1u)); /* 0x0B9F82 */

    r->a[7] += 4u;                                              /* 0x0B9F86 rts */
    return 0;
}
