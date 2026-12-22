#include "kk_auto.h"

/* ROM 0x0893D4: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0893D4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000893D4u: goto L0893D4;
    case 0x000893EEu: goto L0893EE;
    default: return -1;
    }
L0893D4:
    /* 0x0893D4 move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x0893D8 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0893DC move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0893E0 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0893E2 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0893E6 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0893EA jsr $87558(pc) */ push_long(m, r, 0x000893EEu); r->pc = 0x00087558u; return 0;
L0893EE:
    /* 0x0893EE move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x0893F2 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0893F6 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x0893F8 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0893FA move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x0893FE move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x089402 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
