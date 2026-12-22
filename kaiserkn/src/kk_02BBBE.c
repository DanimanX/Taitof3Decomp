/* ROM 0x02BBBE: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02BBBE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002BBEAu: goto L_02BBEA;
    default: goto L_02BBBE;
    }

L_02BBBE:
    push_long(m, r, 0x0002BBC4u);                                        /* 0x02BBBE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BBC4 beq.w $2c01a */
    push_long(m, r, 0x0002BBCCu);                                        /* 0x02BBC8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02BBCC andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002BBECu);           /* 0x02BBD0 beq.b $2bbec */
L_02BBD2:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002AE64u);     /* 0x02BBD2 btst.b #$1d, d6; 0x02BBD6 beq.w $2ae64 */
    push_long(m, r, 0x0002BBE0u);                                        /* 0x02BBDA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BBE0 clr.w $58(a2) */
    push_long(m, r, 0x0002BBEAu);                                        /* 0x02BBE4 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BBEA:
    goto L_02BBD2;                                                     /* 0x02BBEA bra.b $2bbd2 */
}
