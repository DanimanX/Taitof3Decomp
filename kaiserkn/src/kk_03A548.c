/* ROM 0x03A548: AI handlers 0x03A548-0x03A56B (reached by jsr 0x03AC06), ending in 0x03A57C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A548(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x03A55Au: goto L_03A55A;   /* other entry of this span */
    default: goto L_03A548;
    }

L_03A548:
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03A548 move.w #$5, d0 */
    r->d[1] = 0x800020u;                                               /* 0x03A54C move.l #$800020, d1 */
    r->d[4] = 0x680048u;                                               /* 0x03A552 move.l #$680048, d4 */
    return leave(r, 0x03A57Cu);                                        /* 0x03A558 bra.b $3a57c */
L_03A55A:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03A55A move.w #$6, d0 */
    r->d[1] = 0x700020u;                                               /* 0x03A55E move.l #$700020, d1 */
    r->d[4] = 0x500048u;                                               /* 0x03A564 move.l #$500048, d4 */
    return leave(r, 0x03A57Cu);                                        /* 0x03A56A bra.b $3a57c */
}
