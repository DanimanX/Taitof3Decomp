#include "kk_auto.h"

/* ROM 0x08505E: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08505E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008505Eu: goto L08505E;
    case 0x0008506Eu: goto L08506E;
    case 0x00085092u: goto L085092;
    case 0x000850BCu: goto L0850BC;
    case 0x000850C6u: goto L0850C6;
    case 0x000850CCu: goto L0850CC;
    default: return -1;
    }
L08505E:
    /* 0x08505E move.l #$fff2, d4 */ r->d[4] = 0xFFF2u;
    /* 0x085064 move.w #$3f4, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F4u);
    /* 0x085068 jsr $3e3c.l */ push_long(m, r, 0x0008506Eu); r->pc = 0x3E3Cu; return 0;
L08506E:
    /* 0x08506E move.w #$10a0, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x10A0u);
    /* 0x085072 move.w #$180, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x180u);
    /* 0x085076 sub.w -$7eb4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EB4u));
    /* 0x08507A move.w #$a0, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0xA0u);
    /* 0x08507E sub.w -$7ebc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7EBCu));
    /* 0x085082 move.l #$fff4, d4 */ r->d[4] = 0xFFF4u;
    /* 0x085088 move.w #$3f6, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F6u);
    /* 0x08508C jsr $3e3c.l */ push_long(m, r, 0x00085092u); r->pc = 0x3E3Cu; return 0;
L085092:
    /* 0x085092 lea.l $850d2.l, a4 */ r->a[4] = 0x000850D2u;
    /* 0x085098 move.w #$18, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x18u);
    /* 0x08509C move.l #$fff6, d4 */ r->d[4] = 0xFFF6u;
    /* 0x0850A2 move.w #$3f4, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F4u);
L0850A6:
    /* 0x0850A6 movem.w (a4)+, d0/d2-d3 */ r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[4]);
    r->d[2] = (uint32_t)(int16_t)rd16(m, r->a[4] + 0x2u);
    r->d[3] = (uint32_t)(int16_t)rd16(m, r->a[4] + 0x4u);
    r->a[4] += 6u;
    /* 0x0850AA sub.w -$7eb4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EB4u));
    /* 0x0850AE sub.w -$7ebc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7EBCu));
    /* 0x0850B2 move.w d2, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2]);
    /* 0x0850B4 addq.w #$8, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x8u);
    /* 0x0850B6 cmpi.w #$150, d6 */ take = (uint16_t)r->d[6] >= 0x150u;
    /* 0x0850BA bcc.b $850cc */ if (take) goto L0850CC;
L0850BC:
    /* 0x0850BC move.w d3, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3]);
    /* 0x0850BE addq.w #$8, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x8u);
    /* 0x0850C0 cmpi.w #$110, d6 */ take = (uint16_t)r->d[6] >= 0x110u;
    /* 0x0850C4 bcc.b $850cc */ if (take) goto L0850CC;
L0850C6:
    /* 0x0850C6 jsr $3e3c.l */ push_long(m, r, 0x000850CCu); r->pc = 0x3E3Cu; return 0;
L0850CC:
    /* 0x0850CC dbra d7, $850a6 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L0850A6;
    /* 0x0850D0 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
