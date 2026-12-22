#include "kk_auto.h"

/* ROM 0x084E1A: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_084E1A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00084E1Au: goto L084E1A;
    case 0x00084E26u: goto L084E26;
    default: return -1;
    }
L084E1A:
    /* 0x084E1A move.w #$26, $6732(a5) */ wr16(m, r->a[5] + 0x6732u, 0x26u);
    /* 0x084E20 jsr $5c570.l */ push_long(m, r, 0x00084E26u); r->pc = 0x0005C570u; return 0;
L084E26:
    /* 0x084E26 jsr $cfe.w */ push_long(m, r, 0x00084E2Au); r->pc = 0xCFEu; return 0;
}
