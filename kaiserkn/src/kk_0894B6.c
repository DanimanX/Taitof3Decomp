#include "kk_auto.h"

/* ROM 0x0894B6: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0894B6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000894B6u: goto L0894B6;
    case 0x000894D0u: goto L0894D0;
    default: return -1;
    }
L0894B6:
    /* 0x0894B6 move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x0894BA move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0894BE move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0894C2 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0894C4 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0894C8 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0894CC jsr $87558(pc) */ push_long(m, r, 0x000894D0u); r->pc = 0x00087558u; return 0;
L0894D0:
    /* 0x0894D0 move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x0894D4 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0894D8 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x0894DA move.l #$80a00000, d4 */ r->d[4] = 0x80A00000u;
    /* 0x0894E0 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x0894E4 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x0894E8 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
