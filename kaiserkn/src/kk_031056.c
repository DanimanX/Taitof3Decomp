/* ROM 0x031056: task body; return immediately if bit 7 of (A2) is set or A5+0x139A == 0, else clear long A2+0x58 and loop yielding 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_031056(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031056u:
        goto L_031056;
    case 0x031074u:
        goto L_031074;
    default:
        return -1;
    }

L_031056:
    /* 0x031056  btst.b #$1f, $0(a2) ; 0x03105C  bne.w $31066 */
    /* 0x031060  tst.b $139a(a5)     ; 0x031064  bne.b $31068 */
    if (((rd8(m, r->a[2]) & 0x80u) != 0u) || (rd8(m, r->a[5] + 0x139Au) == 0u)) {
        /* 0x031066  rts (no capture reaches it yet) */
        return -1;
    }
    /* 0x031068  clr.l $58(a2) */
    wr32(m, r->a[2] + 0x58u, 0u);
    goto L_03106C;

L_031074:
    /* 0x031074  addq.l #$2, a7 ; 0x031076  bra.w $3106c */
    r->a[7] += 2u;
    goto L_03106C;

L_03106C:
    /* 0x03106C  move.w #$1, -(a7) ; 0x031070  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x00031074u);
    r->pc = 0x000A86u;
    return 0;
}
