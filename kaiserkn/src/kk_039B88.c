/* ROM 0x039B88: AI handlers 0x039B88-0x039C31 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_039B88(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039BB2u: goto L_039BB2;
    case 0x039BA4u: goto L_039BA4;
    case 0x039BC8u: goto L_039BC8;   /* other entry of this span */
    case 0x039BAEu: goto L_039BAE;
    case 0x039BC6u: goto L_039BC6;
    case 0x039C00u: goto L_039C00;
    case 0x039C0Cu: goto L_039C0C;
    case 0x039C2Eu: goto L_039C2E;
    default: goto L_039B88;
    }

L_039B88:
    push_long(m, r, 0x039B8Eu);                                        /* 0x039B88 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039B8E beq.w $39fb0 */
    push_long(m, r, 0x039B96u);                                        /* 0x039B92 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039B96 bmi.w $39fb0 */
    push_long(m, r, 0x039B9Eu);                                        /* 0x039B9A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039B9E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_039BB2;                        /* 0x039BA2 bne.b $39bb2 */
L_039BA4:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039BA4 move.w #$2e, d0 */
    push_long(m, r, 0x039BAEu);                                        /* 0x039BA8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039BAE:
    return leave(r, 0x038EBAu);                                        /* 0x039BAE bra.w $38eba */
L_039BB2:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x038EBAu);     /* 0x039BB2 btst.b #$1d, d6; 0x039BB6 beq.w $38eba */
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x039BBA move.w #$1b, $58(a2) */
    push_long(m, r, 0x039BC6u);                                        /* 0x039BC0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039BC6:
    goto L_039BB2;                                                     /* 0x039BC6 bra.b $39bb2 */
L_039BC8:
    push_long(m, r, 0x039BCEu);                                        /* 0x039BC8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039BCE beq.w $39fb0 */
    push_long(m, r, 0x039BD6u);                                        /* 0x039BD2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039BD6 bmi.w $39fb0 */
    push_long(m, r, 0x039BDEu);                                        /* 0x039BDA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039BDE andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039C02;                        /* 0x039BE2 beq.w $39c02 */
L_039BE6:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x038EBAu);    /* 0x039BE6 cmpi.w #$4, $5c(a3); 0x039BEC bne.w $38eba */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_039BB2;                     /* 0x039BF0 cmpi.w #$80, d2; 0x039BF4 bls.b $39bb2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039BF6 clr.w $58(a2) */
    push_long(m, r, 0x039C00u);                                        /* 0x039BFA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039C00:
    goto L_039BE6;                                                     /* 0x039C00 bra.b $39be6 */
L_039C02:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039C02 clr.w $58(a2) */
    push_long(m, r, 0x039C0Cu);                                        /* 0x039C06 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039C0C:
    if ((int16_t)r->d[2] > 0x78) {                                     /* 0x039C0C cmpi.w #$78, d2; 0x039C10 ble.b $39c1e */
        if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x038EBAu); /* 0x039C12 cmpi.w #$4, $5c(a3); 0x039C18 bne.w $38eba */
        goto L_039C02;                                                 /* 0x039C1C bra.b $39c02 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039C1E move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039C22 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x039C24 move.w #$18, d0 */
    push_long(m, r, 0x039C2Eu);                                        /* 0x039C28 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C2E:
    return leave(r, 0x038EBAu);                                        /* 0x039C2E bra.w $38eba */
}
