/* ROM 0x02FAFA: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FAFA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002FB2Cu: goto L_02FB2C;
    case 0x0002FB32u: goto L_02FB32;
    default: goto L_02FAFA;
    }

L_02FAFA:
    push_long(m, r, 0x0002FB00u);                                        /* 0x02FAFA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FD90u);           /* 0x02FB00 beq.w $2fd90 */
    push_long(m, r, 0x0002FB08u);                                        /* 0x02FB04 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02FB08 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002FA60u);           /* 0x02FB0C beq.w $2fa60 */
L_02FB10:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x0002E88Cu);    /* 0x02FB10 cmpi.w #$4, $5c(a3); 0x02FB16 bne.w $2e88c */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_02FB2E;                     /* 0x02FB1A cmpi.w #$40, d2; 0x02FB1E bls.w $2fb2e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02FB22 clr.w $58(a2) */
    push_long(m, r, 0x0002FB2Cu);                                        /* 0x02FB26 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02FB2C:
    goto L_02FB10;                                                     /* 0x02FB2C bra.b $2fb10 */
L_02FB2E:
    push_long(m, r, 0x0002FB32u);                                        /* 0x02FB2E jsr $2ed28(pc) */
    return leave(r, 0x0002ED28u);
L_02FB32:
    goto L_02FB10;                                                     /* 0x02FB32 bra.b $2fb10 */
}
