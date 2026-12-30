/* ROM 0x0011DA: raise IPL to 7, build 68020 exception stack frame from saved SR at A5-0x250C, and fall into TRAP #8 handler 0x0011EC. */
#include "pb_auto.h"

int Pb_0011DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t saved_sr = rd16(m, r->a[5] - 0x250Cu);

    r->sr |= 0x0700u;                               /* 0x0011DA ori.w #$700, sr */
    wr32(m, sp - 2u, rd32(m, sp));                  /* 0x0011DE move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0011E2 clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x0011E6 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x0011E8 move.w -$250c(a5), -(a7) */

    return Pb_0011EC(m, r);                         /* 0x0011EC TRAP #8 handler */
}
