/* ROM 0x03673E: AI handlers 0x03673E-0x03674B (bhi 034DC2), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03673E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036748u: goto L_036748;
    default: goto L_03673E;
    }

L_03673E:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03673E move.w #$6, d0 */
    push_long(m, r, 0x036748u);                                        /* 0x036742 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_036748:
    return leave(r, 0x0337C8u);                                        /* 0x036748 bra.w $337c8 */
}
