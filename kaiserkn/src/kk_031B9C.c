/* ROM 0x031B9C: set fighter action 0x0004 via 0x02AA22 (stores D0.w to A2+0x58, seeds D1=7, yields 1 frame at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031B9C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031BA6u: goto L_031BA6;
    case 0x031BB0u: goto L_031BB0;
    case 0x031BCAu: goto L_031BCA;
    default: goto L_031B9C;
    }

L_031B9C:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x031B9C move.w #$4, d0 */
    push_long(m, r, 0x031BA6u);                                        /* 0x031BA0 jsr $2aa22.l */
    return (r->pc = 0x02AA22u, Kk_02AA22(m, r));
L_031BA6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x031BA6 beq.w $30fbc */
L_031BAA:
    push_long(m, r, 0x031BB0u);                                        /* 0x031BAA jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_031BB0:
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x50) {                       /* 0x031BB0 cmpi.w #$50, $8(a2); 0x031BB6 bge.b $31bc0 */
        if ((int32_t)r->d[7] >= 0) return leave(r, 0x030FBCu);         /* 0x031BB8 tst.l d7; 0x031BBA bpl.w $30fbc */
        goto L_031BAA;                                                 /* 0x031BBE bra.b $31baa */
    }
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x031BC0 move.w #$2c, d0 */
    push_long(m, r, 0x031BCAu);                                        /* 0x031BC4 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_031BCA:
    return leave(r, 0x030FBCu);                                        /* 0x031BCA bra.w $30fbc */
}
