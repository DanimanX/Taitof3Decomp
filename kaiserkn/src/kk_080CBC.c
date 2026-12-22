#include "kk_auto.h"

/* ROM 0x080CBC: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_080CBC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00080CBCu: goto L080CBC;
    default: return -1;
    }
L080CBC:
    /* 0x080CBC move.w #$9500, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x9500u);
    /* 0x080CC0 lea.l $61c1be.l, a0 */ r->a[0] = 0x0061C1BEu;
    /* 0x080CC6 jsr $22b2.w */ push_long(m, r, 0x00080CCAu); r->pc = 0x22B2u; return 0;
}
