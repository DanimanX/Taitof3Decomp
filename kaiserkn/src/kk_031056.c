/* ROM 0x031056: task body; return immediately if bit 7 of (A2) is set or A5+0x139A == 0, else clear long A2+0x58 and loop yielding 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_031056(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031056u: break;
    case 0x031074u: goto L_031074;
    default: return -1;
    }

    if ((rd8(m, r->a[2]) & 0x80u) != 0u                            /* 0x031056 btst.b #$1f, $0(a2) ; 0x03105C bne.w $31066 */
        || rd8(m, r->a[5] + 0x139Au) == 0u) {                      /* 0x031060 tst.b $139a(a5) ; 0x031064 bne.b $31068 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x031066 rts */
        return 0;
    }
    wr32(m, r->a[2] + 0x58u, 0u);                                  /* 0x031068 clr.l $58(a2) */
L_03106C:
    push_word(m, r, 1u);                                           /* 0x03106C move.w #$1, -(a7) */
    push_long(m, r, 0x00031074u);                                  /* 0x031070 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_031074:
    r->a[7] += 2u;                                                 /* 0x031074 addq.l #$2, a7 */
    goto L_03106C;                                                 /* 0x031076 bra.w $3106c */
}
