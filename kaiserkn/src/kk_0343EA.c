/* ROM 0x0343EA: AI handlers 0x0343EA-0x034407 (targets of the weight table 0x0340F8), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0343EA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0343F8u: goto L_0343F8;   /* other entry of this span */
    case 0x0343F4u: goto L_0343F4;
    case 0x034404u: goto L_034404;
    default: goto L_0343EA;
    }

L_0343EA:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0343EA move.w #$9, d0 */
    push_long(m, r, 0x0343F4u);                                        /* 0x0343EE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0343F4:
    return leave(r, 0x0337C8u);                                        /* 0x0343F4 bra.w $337c8 */
L_0343F8:
    r->a[0] = 0x034592u;                                               /* 0x0343F8 lea.l $34592.l, a0 */
    push_long(m, r, 0x034404u);                                        /* 0x0343FE jsr $346f6.l */
    return leave(r, 0x0346F6u);
L_034404:
    return leave(r, 0x0337C8u);                                        /* 0x034404 bra.w $337c8 */
}
