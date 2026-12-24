/* ROM 0x0300B8: AI handlers 0x0300B8-0x0300E9 (targets of the weight table 0x02FE3A), ending in 0x02FDDE */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0300B8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0300CAu: goto L_0300CA;
    case 0x0300E2u: goto L_0300E2;
    case 0x0300FCu: goto L_0300FC;
    default: goto L_0300B8;
    }

L_0300B8:
    if ((uint16_t)r->d[2] >= 0x4Eu) goto L_0300D0;                     /* 0x0300B8 cmpi.w #$4e, d2; 0x0300BC bcc.b $300d0 */
    r->d[0] = 0x120004Eu;                                              /* 0x0300BE move.l #$120004e, d0 */
    push_long(m, r, 0x0300CAu);                                        /* 0x0300C4 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    /* not counted: impossible, D2 is 0..0x4D here, nearer than the 0x4E asked, so the callee always waits: 0x02ABB0 reaches jsr $2a8a2 */
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300CA:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02FDDEu);                /* 0x0300CA beq.w $2fdde */
    goto L_0300E6;                                                     /* 0x0300CE bra.b $300e6 */
L_0300D0:
    if ((uint16_t)r->d[2] <= 0x9Eu) goto L_0300E6;                     /* 0x0300D0 cmpi.w #$9e, d2; 0x0300D4 bls.b $300e6 */
    r->d[0] = 0x120009Eu;                                              /* 0x0300D6 move.l #$120009e, d0 */
    push_long(m, r, 0x0300E2u);                                        /* 0x0300DC jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300E2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02FDDEu);                /* 0x0300E2 beq.w $2fdde */
L_0300E6:
    push_long(m, r, 0x0300EAu);                                        /* 0x0300E6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x0300EA andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x02FDDEu);           /* 0x0300EE bne.w $2fdde */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x0300F2 move.w #$e, d0 */
    push_long(m, r, 0x0300FCu);                                        /* 0x0300F6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300FC:
    return leave(r, 0x02FDDEu);                                        /* 0x0300FC bra.w $2fdde */
}
