/* ROM 0x0012D8: build 68020 exception stack frame using saved SR at A5-0x250C and fall into TRAP #10 handler 0x0012E6. */
#include "pb_auto.h"

int Pb_0012D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t saved_sr = rd16(m, r->a[5] - 0x250Cu);

    wr32(m, sp - 2u, rd32(m, sp));                  /* 0x0012D8 move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0012DC clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x0012E0 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x0012E2 move.w -$250c(a5), -(a7) */

    return Pb_0012E6(m, r);                         /* 0x0012E6 TRAP #10 handler */
}
