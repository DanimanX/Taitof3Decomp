/* ROM 0x034DFE: AI handlers 0x034DFE-0x034E15 (reached by call 0x034DFE), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034DFE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034E12u: goto L_034E12;
    default: goto L_034DFE;
    }

L_034DFE:
    push_long(m, r, 0x034E04u);                                        /* 0x034DFE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034E04 beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x034E08 move.w #$37, d0 */
    push_long(m, r, 0x034E12u);                                        /* 0x034E0C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034E12:
    return leave(r, 0x0337C8u);                                        /* 0x034E12 bra.w $337c8 */
}
