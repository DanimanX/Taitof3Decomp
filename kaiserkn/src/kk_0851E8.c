#include "kk_auto.h"

/* ROM 0x0851E8: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0851E8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000851E8u: goto L0851E8;
    case 0x000851F8u: goto L0851F8;
    default: return -1;
    }
L0851E8:
    /* 0x0851E8 move.l #$fff8, d4 */ r->d[4] = 0xFFF8u;
    /* 0x0851EE move.w #$3f2, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F2u);
    /* 0x0851F2 jsr $3e3c.l */ push_long(m, r, 0x000851F8u); r->pc = 0x3E3Cu; return 0;
L0851F8:
    /* 0x0851F8 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
