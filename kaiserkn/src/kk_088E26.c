#include "kk_auto.h"

/* ROM 0x088E26: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088E26(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00088E26u: goto L088E26;
    case 0x00088E42u: goto L088E42;
    default: return -1;
    }
L088E26:
    /* 0x088E26 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088E2A move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x088E2E sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088E32 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x088E34 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x088E38 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x088E3C jsr $3e3c.l */ push_long(m, r, 0x00088E42u); r->pc = 0x3E3Cu; return 0;
L088E42:
    /* 0x088E42 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088E46 move.w #$28, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x088E4A sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088E4E moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x088E50 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x088E54 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x088E58 jmp $3e3c.l */ r->pc = 0x3E3Cu; return 0;
}
