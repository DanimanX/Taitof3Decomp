#include "kk_auto.h"

/* ROM 0x0897D6: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0897D6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000897D6u: goto L0897D6;
    case 0x000897F0u: goto L0897F0;
    default: return -1;
    }
L0897D6:
    /* 0x0897D6 move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x0897DA move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0897DE move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0897E2 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0897E4 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0897E8 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0897EC jsr $87558(pc) */ push_long(m, r, 0x000897F0u); r->pc = 0x00087558u; return 0;
L0897F0:
    /* 0x0897F0 move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x0897F4 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0897F8 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x0897FA moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0897FC move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x089800 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x089804 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
