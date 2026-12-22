/* ROM 0x035FA2: AI handlers 0x035FA2-0x035FAF (reached by call 0x035FA6), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035FA2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035FACu: goto L_035FAC;
    default: goto L_035FA2;
    }

L_035FA2:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x035FA2 move.w #$3c, d0 */
    push_long(m, r, 0x035FACu);                                        /* 0x035FA6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035FAC:
    return leave(r, 0x0337C8u);                                        /* 0x035FAC bra.w $337c8 */
}
