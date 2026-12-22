/* ROM 0x038BEA: AI handlers 0x038BEA-0x038BF7 (reached by call 0x038BEE), ending in 0x037B98 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038BEA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038BF4u: goto L_038BF4;
    default: goto L_038BEA;
    }

L_038BEA:
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x038BEA move.w #$17, d0 */
    push_long(m, r, 0x038BF4u);                                        /* 0x038BEE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038BF4:
    return leave(r, 0x037B98u);                                        /* 0x038BF4 bra.w $37b98 */
}
