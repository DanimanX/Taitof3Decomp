/* ROM 0x0366C2: load word (A0) into D0.w, call Kk_02A96A (stores D0.w to A2+0x58, sets D1=7, yields 1 frame via jsr $A86), then bra.w $337C8 (unreachable after yield). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0366C2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0366CAu: goto L_0366CA;
    default: goto L_0366C2;
    }

L_0366C2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0366C2 move.w (a0), d0 */
    push_long(m, r, 0x0366CAu);                                        /* 0x0366C4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0366CA:
    return leave(r, 0x0337C8u);                                        /* 0x0366CA bra.w $337c8 */
}
