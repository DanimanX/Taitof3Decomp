#include "kk_auto.h"

/* ROM 0x089712: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089712(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00089712u: goto L089712;
    default: return -1;
    }
L089712:
    /* 0x089712 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089716 move.l #$2100000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x02100000u);
    /* 0x08971E move.l #$300000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00300000u);
    /* 0x089726 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x08972C move.w #$310, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x310u);
    /* 0x089732 lea.l $897a8(pc), a4 */ r->a[4] = 0x000897A8u;
    r->pc = 0x00089736u; return 0;
}
