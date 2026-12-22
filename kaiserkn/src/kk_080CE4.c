#include "kk_auto.h"

/* ROM 0x080CE4: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_080CE4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00080CE4u: goto L080CE4;
    case 0x00080CF4u: goto L080CF4;
    case 0x00080CFEu: goto L080CFE;
    case 0x00080D06u: goto L080D06;
    case 0x00080D10u: goto L080D10;
    case 0x00080D18u: goto L080D18;
    default: return -1;
    }
L080CE4:
    /* 0x080CE4 lea.l $6ddc(a5), a1 */ r->a[1] = r->a[5] + 0x6DDCu;
    /* 0x080CE8 lea.l $61c13a.l, a0 */ r->a[0] = 0x0061C13Au;
    /* 0x080CEE move.w (a1), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1]));
    /* 0x080CF0 jsr $2370.w */ push_long(m, r, 0x00080CF4u); r->pc = 0x2370u; return 0;
L080CF4:
    /* 0x080CF4 clr.w -(a0) */ r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    /* 0x080CF6 move.w $2(a1), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1] + 0x2u));
    /* 0x080CFA jsr $2370.w */ push_long(m, r, 0x00080CFEu); r->pc = 0x2370u; return 0;
L080CFE:
    /* 0x080CFE move.w $4(a1), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1] + 0x4u));
    /* 0x080D02 jsr $2370.w */ push_long(m, r, 0x00080D06u); r->pc = 0x2370u; return 0;
L080D06:
    /* 0x080D06 clr.w -(a0) */ r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    /* 0x080D08 move.w $6(a1), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1] + 0x6u));
    /* 0x080D0C jsr $2370.w */ push_long(m, r, 0x00080D10u); r->pc = 0x2370u; return 0;
L080D10:
    /* 0x080D10 move.w $8(a1), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1] + 0x8u));
    /* 0x080D14 jsr $2370.w */ push_long(m, r, 0x00080D18u); r->pc = 0x2370u; return 0;
L080D18:
    /* 0x080D18 bra.b $80d18 */ r->pc = 0x00080D18u; return 0;
}
