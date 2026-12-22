/* ROM 0x02FCA0: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FCA0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002FCD0u: goto L_02FCD0;   /* other entry of this span */
    case 0x0002FCB0u: goto L_02FCB0;
    case 0x0002FCCCu: goto L_02FCCC;
    case 0x0002FCDEu: goto L_02FCDE;
    default: goto L_02FCA0;
    }

L_02FCA0:
    push_long(m, r, 0x0002FCA6u);                                        /* 0x02FCA0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FD90u);           /* 0x02FCA6 beq.w $2fd90 */
    push_long(m, r, 0x0002FCB0u);                                        /* 0x02FCAA jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02FCB0:
    push_long(m, r, 0x0002FCB4u);                                        /* 0x02FCB0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002FD90u);              /* 0x02FCB4 bmi.w $2fd90 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x0002E88Cu); /* 0x02FCB8 cmpi.w #$18, $62(a3); 0x02FCBE bgt.w $2e88c */
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x02FCC2 move.w #$39, d0 */
    push_long(m, r, 0x0002FCCCu);                                        /* 0x02FCC6 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02FCCC:
    return leave(r, 0x0002E88Cu);                                        /* 0x02FCCC bra.w $2e88c */
L_02FCD0:
    push_long(m, r, 0x0002FCD6u);                                        /* 0x02FCD0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FD90u);           /* 0x02FCD6 beq.w $2fd90 */
    push_long(m, r, 0x0002FCDEu);                                        /* 0x02FCDA jsr $2ed28(pc) */
    return leave(r, 0x0002ED28u);
L_02FCDE:
    return leave(r, 0x0002E88Cu);                                        /* 0x02FCDE bra.w $2e88c */
}
