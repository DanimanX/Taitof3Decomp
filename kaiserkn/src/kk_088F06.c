#include "kk_auto.h"

/* ROM 0x088F06: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088F06(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00088F06u: goto L088F06;
    default: return -1;
    }
L088F06:
    /* 0x088F06 link.w a6, #$ff54 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 172u;
    /* 0x088F0A sf.b -$12(a6) */ wr8(m, r->a[6] - 0x12u, 0u);
    /* 0x088F0E moveq #$ff, d0 */ r->d[0] = 0xFFFFFFFFu;
    /* 0x088F10 moveq #$6, d1 */ r->d[1] = 0x6u;
    /* 0x088F12 lea.l -$ac(a6), a4 */ r->a[4] = r->a[6] - 0xACu;
L088F16:
    /* 0x088F16 move.w d0, (a4) */ wr16(m, r->a[4], (uint16_t)r->d[0]);
    /* 0x088F18 lea.l $14(a4), a4 */ r->a[4] = r->a[4] + 0x14u;
    /* 0x088F1C dbra d1, $88f16 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); if ((uint16_t)r->d[1] != 0xFFFFu) goto L088F16;
    /* 0x088F20 move.w #$fffc, -$14(a6) */ wr16(m, r->a[6] - 0x14u, 0xFFFCu);
    /* 0x088F26 move.l #$880000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00880000u);
    /* 0x088F2E move.l #$7a0000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x007A0000u);
    /* 0x088F36 move.l #$4e000, -$18(a6) */ wr32(m, r->a[6] - 0x18u, 0x0004E000u);
    /* 0x088F3E moveq #$0, d7 */ r->d[7] = 0x0u;
    r->pc = 0x00088F40u; return 0;
}
