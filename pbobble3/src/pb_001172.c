/* ROM 0x001172: push saved SR from A5-0x250C onto 68020 exception frame and fall into TRAP #6 handler Pb_001178. */
#include "pb_auto.h"

int Pb_001172(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t saved_sr = rd16(m, r->a[5] - 0x250Cu);

    r->a[7] = sp - 2u;                              /* 0x001172 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001174 move.w -$250c(a5), -(a7) */

    return Pb_001178(m, r);                         /* 0x001178 TRAP #6 handler */
}
