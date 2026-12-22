/* ROM 0x031CCE: AI handlers 0x031CCE-0x031D35 (targets of the weight table 0x03137A), ending in 0x030FBC, 0x030FFC, 0x032C3A */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031CCE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031CE8u: goto L_031CE8;   /* other entry of this span */
    case 0x031D32u: goto L_031D32;   /* other entry of this span */
    case 0x031CDAu: goto L_031CDA;
    case 0x031CF4u: goto L_031CF4;
    case 0x031D12u: goto L_031D12;
    case 0x031D2Au: goto L_031D2A;
    default: goto L_031CCE;
    }

L_031CCE:
    r->a[0] = 0x031E9Eu;                                               /* 0x031CCE lea.l $31e9e.l, a0 */
    push_long(m, r, 0x031CDAu);                                        /* 0x031CD4 jsr $31fac.l */
    return leave(r, 0x031FACu);
L_031CDA:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031CDA tst.b d0; 0x031CDC beq.w $30ffc */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031CE0 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031CE4 bra.w $30fbc */
L_031CE8:
    r->a[0] = 0x031EA4u;                                               /* 0x031CE8 lea.l $31ea4.l, a0 */
    push_long(m, r, 0x031CF4u);                                        /* 0x031CEE jsr $31fac.l */
    return leave(r, 0x031FACu);
L_031CF4:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031CF4 tst.b d0; 0x031CF6 beq.w $30ffc */
    if ((r->d[6] & 0x40000u) != 0u) goto L_031D2A;                     /* 0x031CFA btst.b #$12, d6; 0x031CFE bne.w $31d2a */
    if ((uint16_t)r->d[2] > 0xC0u) goto L_031D2A;                      /* 0x031D02 cmpi.w #$c0, d2; 0x031D06 bhi.b $31d2a */
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x031D08 move.w #$1f, d0 */
    push_long(m, r, 0x031D12u);                                        /* 0x031D0C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031D12:
    push_long(m, r, 0x031D18u);                                        /* 0x031D12 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x031D18 btst.b #$0, d0; 0x031D1C beq.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x1Bu);                                /* 0x031D20 move.w #$1b, d0 */
    push_long(m, r, 0x031D2Au);                                        /* 0x031D24 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031D2A:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031D2A clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031D2E bra.w $30fbc */
L_031D32:
    return leave(r, 0x032C3Au);                                        /* 0x031D32 bra.w $32c3a */
}
