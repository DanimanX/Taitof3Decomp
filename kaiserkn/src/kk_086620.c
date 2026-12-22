#include "kk_auto.h"

/* ROM 0x086620: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_086620(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00086620u: goto L086620;
    case 0x00086638u: goto L086638;
    case 0x0008663Au: goto L08663A;
    case 0x0008664Cu: goto L08664C;
    default: return -1;
    }
L086620:
    /* 0x086620 move.l #$e60001f, d0 */ r->d[0] = 0x0E60001Fu;
    /* 0x086626 move.l #$10100010, d1 */ r->d[1] = 0x10100010u;
    /* 0x08662C lea.l $86708.l, a0 */ r->a[0] = 0x00086708u;
    /* 0x086632 jsr $28aa.l */ push_long(m, r, 0x00086638u); r->pc = 0x28AAu; return 0;
L086638:
    /* 0x086638 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L08663A:
    /* 0x08663A move.l #$e60001f, d0 */ r->d[0] = 0x0E60001Fu;
    /* 0x086640 lea.l $86708.l, a0 */ r->a[0] = 0x00086708u;
    /* 0x086646 jsr $27fa.l */ push_long(m, r, 0x0008664Cu); r->pc = 0x27FAu; return 0;
L08664C:
    /* 0x08664C rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
