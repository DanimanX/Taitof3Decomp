/* ROM 0x033A82: AI handlers 0x033A82-0x033A8D (reached by call 0x033A84), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033A82(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033A8Au: goto L_033A8A;
    default: goto L_033A82;
    }

L_033A82:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x033A82 move.w (a0), d0 */
    push_long(m, r, 0x033A8Au);                                        /* 0x033A84 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033A8A:
    return leave(r, 0x0337C8u);                                        /* 0x033A8A bra.w $337c8 */
}
