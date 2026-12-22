#include "kk_auto.h"

/* ROM 0x089FA6: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089FA6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00089FA6u: goto L089FA6;
    case 0x00089FAEu: goto L089FAE;
    case 0x00089FB6u: goto L089FB6;
    case 0x00089FBEu: goto L089FBE;
    case 0x00089FC6u: goto L089FC6;
    case 0x00089FCEu: goto L089FCE;
    case 0x00089FD6u: goto L089FD6;
    case 0x00089FDEu: goto L089FDE;
    default: return -1;
    }
L089FA6:
    /* 0x089FA6 move.w #$4, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x4u);
    /* 0x089FAA jsr $a86.w */ push_long(m, r, 0x00089FAEu); r->pc = 0xA86u; return 0;
L089FAE:
    /* 0x089FAE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089FB0 lea.l $89f66(pc), a1 */ r->a[1] = 0x00089F66u;
    /* 0x089FB4 bra.b $89fe4 */ goto L089FE4;
L089FB6:
    /* 0x089FB6 move.w #$28, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x28u);
    /* 0x089FBA jsr $a86.w */ push_long(m, r, 0x00089FBEu); r->pc = 0xA86u; return 0;
L089FBE:
    /* 0x089FBE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089FC0 lea.l $89f76(pc), a1 */ r->a[1] = 0x00089F76u;
    /* 0x089FC4 bra.b $89fe4 */ goto L089FE4;
L089FC6:
    /* 0x089FC6 move.w #$34, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x34u);
    /* 0x089FCA jsr $a86.w */ push_long(m, r, 0x00089FCEu); r->pc = 0xA86u; return 0;
L089FCE:
    /* 0x089FCE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089FD0 lea.l $89f86(pc), a1 */ r->a[1] = 0x00089F86u;
    /* 0x089FD4 bra.b $89fe4 */ goto L089FE4;
L089FD6:
    /* 0x089FD6 move.w #$50, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x50u);
    /* 0x089FDA jsr $a86.w */ push_long(m, r, 0x00089FDEu); r->pc = 0xA86u; return 0;
L089FDE:
    /* 0x089FDE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089FE0 lea.l $89f96(pc), a1 */ r->a[1] = 0x00089F96u;
L089FE4:
    /* 0x089FE4 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089FE8 move.l #$400000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00400000u);
    /* 0x089FF0 move.w (a1)+, -$1c(a6) */ wr16(m, r->a[6] - 0x1Cu, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x089FF4 clr.w -$1a(a6) */ wr16(m, r->a[6] - 0x1Au, 0u);
    /* 0x089FF8 move.w (a1)+, -$16(a6) */ wr16(m, r->a[6] - 0x16u, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x089FFC move.w (a1)+, -$18(a6) */ wr16(m, r->a[6] - 0x18u, rd16(m, r->a[1])); r->a[1] += 2u;
    r->pc = 0x0008A000u; return 0;
}
