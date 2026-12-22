/* ROM 0x0378C0: AI handlers 0x0378C0-0x0378CD (reached by call 0x0378C4), ending in 0x0367D6 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0378C0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0378CAu: goto L_0378CA;
    default: goto L_0378C0;
    }

L_0378C0:
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0378C0 move.w #$17, d0 */
    push_long(m, r, 0x0378CAu);                                        /* 0x0378C4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0378CA:
    return leave(r, 0x0367D6u);                                        /* 0x0378CA bra.w $367d6 */
}
