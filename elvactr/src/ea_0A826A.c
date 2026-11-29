/* ROM 0x0A826A: set the object state word at A4+0x54 to 10 and return. It is a
 * one-shot state setter in the 0x0A82xx state-handler block (0x0A8262 sets the
 * same field to 2, 0x0A8250-0x0A825C clear/set A4+0x52), with no static caller
 * (no jsr/bsr and no long pointer to it anywhere in ROM), so gameplay only ever
 * reaches it through the computed state chain:
 *
 *   0A826A  move.w #$A,($54,A4)
 *   0A8270  rts
 *
 * Only the low word of A4+0x54 changes (a 32-bit seed keeps its low word
 * 0x5678/0xFFFF and the next word is untouched); every register is left as it
 * came in and the rts pops the return address (SP += 4). */
#include "ea_auto.h"

int Ea_0A826A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x54u, 0x000Au);             /* 0x0A826A move.w #$A,($54,A4) */
    r->a[7] += 4u;                                 /* 0x0A8270 rts */
    return 0;
}
