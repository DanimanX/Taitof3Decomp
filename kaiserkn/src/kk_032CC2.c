/* ROM 0x032CC2: AI handlers 0x032CC2-0x032E19 (bmi 032CCC), ending in 0x030FBC, 0x032C46, 0x0336D0 */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_032CC2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032CDEu: goto L_032CDE;   /* other entry of this span */
    case 0x032D0Eu: goto L_032D0E;   /* other entry of this span */
    case 0x032D36u: goto L_032D36;   /* other entry of this span */
    case 0x032D76u: goto L_032D76;
    case 0x032D94u: goto L_032D94;
    case 0x032DB2u: goto L_032DB2;
    case 0x032DD2u: goto L_032DD2;
    case 0x032E08u: goto L_032E08;
    case 0x032E16u: goto L_032E16;
    default: goto L_032CC2;
    }

L_032CC2:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032CC2 clr.w $138(a2) */
    push_long(m, r, 0x032CCCu);                                        /* 0x032CC6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032CCC bmi.w $32cda */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032CD0 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032CD6 bra.w $30fbc */
    }
    return leave(r, 0x0336D0u);                                        /* 0x032CDA bra.w $336d0 */
L_032CDE:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032CDE clr.w $138(a2) */
    push_long(m, r, 0x032CE8u);                                        /* 0x032CE2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032CE8 bmi.w $32cf6 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032CEC move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032CF2 bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] < 0x90u) return leave(r, 0x0336D0u);         /* 0x032CF6 cmpi.w #$90, d2; 0x032CFA bcs.w $336d0 */
    push_long(m, r, 0x032D02u);                                        /* 0x032CFE jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x03370Cu);            /* 0x032D02 btst.b #$0, d0; 0x032D06 beq.w $3370c */
    return leave(r, 0x0336D0u);                                        /* 0x032D0A bra.w $336d0 */
L_032D0E:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032D0E clr.w $138(a2) */
    push_long(m, r, 0x032D18u);                                        /* 0x032D12 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032D18 bmi.w $32d26 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032D1C move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032D22 bra.w $30fbc */
    }
    push_long(m, r, 0x032D2Au);                                        /* 0x032D26 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x0336EEu);            /* 0x032D2A btst.b #$0, d0; 0x032D2E beq.w $336ee */
    return leave(r, 0x0336E4u);                                        /* 0x032D32 bra.w $336e4 */
L_032D36:
    push_long(m, r, 0x032D3Cu);                                        /* 0x032D36 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) {                                     /* 0x032D3C bne.b $32d4c */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032D3E move.w #$60, $13b(a2) */
        wr16(m, r->a[2] + 0x138u, 0u);                                 /* 0x032D44 clr.w $138(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032D48 bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] > 0x70u) goto L_032DA6;                      /* 0x032D4C cmpi.w #$70, d2; 0x032D50 bhi.w $32da6 */
L_032D54:
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x032D54 move.w #$1e, d0 */
L_032D58:
    if (rd16(m, r->a[3] + 0x62u) == 0x3Cu) goto L_032D82;              /* 0x032D58 cmpi.w #$3c, $62(a3); 0x032D5E beq.w $32d82 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032D62 clr.w $58(a2) */
    push_long(m, r, r->d[0]);                                          /* 0x032D66 movem.l d0, -(a7) */
    push_long(m, r, 0x032D70u);                                        /* 0x032D6A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x032D76u);                                        /* 0x032D70 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032D76:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x032D76 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x032D7A dbra d0, $32d58 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_032D58;                   /* 0x032D7A dbra d0, $32d58 */
    return leave(r, 0x030FBCu);                                        /* 0x032D7E bra.w $30fbc */
L_032D82:
    if ((r->d[6] & 0x80000000u) == 0u) goto L_032D98;                  /* 0x032D82 btst.b #$1f, d6; 0x032D86 beq.w $32d98 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032D8A clr.w $58(a2) */
    push_long(m, r, 0x032D94u);                                        /* 0x032D8E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032D94:
    goto L_032D82;                                                     /* 0x032D94 bra.w $32d82 */
L_032D98:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032D98 clr.w $138(a2) */
    wr16(m, r->a[2] + 0x13Bu, 0x60u);                                  /* 0x032D9C move.w #$60, $13b(a2) */
    return leave(r, 0x032C46u);                                        /* 0x032DA2 bra.w $32c46 */
L_032DA6:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x032DA6 move.w #$1, $58(a2) */
    push_long(m, r, 0x032DB2u);                                        /* 0x032DAC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032DB2:
    if ((int16_t)rd16(m, r->a[3] + 0x3Cu) >= 0) {                      /* 0x032DB2 tst.w $3c(a3); 0x032DB6 bmi.w $32dc6 */
        if ((uint16_t)r->d[2] < 0x70u) goto L_032D54;                  /* 0x032DBA cmpi.w #$70, d2; 0x032DBE bcs.w $32d54 */
        goto L_032DA6;                                                 /* 0x032DC2 bra.w $32da6 */
    }
L_032DC6:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x032DC6 move.w #$1, $58(a2) */
    push_long(m, r, 0x032DD2u);                                        /* 0x032DCC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032DD2:
    if ((r->d[6] & 0x80000000u) == 0u) {                               /* 0x032DD2 btst.b #$1f, d6; 0x032DD6 bne.w $32de6 */
        if ((uint16_t)r->d[2] < 0x40u) goto L_032D82;                  /* 0x032DDA cmpi.w #$40, d2; 0x032DDE bcs.w $32d82 */
        goto L_032DC6;                                                 /* 0x032DE2 bra.w $32dc6 */
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x032DE6 cmpi.w #$a0, d2; 0x032DEA bhi.w $32dfa */
        if ((uint16_t)r->d[2] > 0x72u) goto L_032E0C;                  /* 0x032DEE cmpi.w #$72, d2; 0x032DF2 bhi.w $32e0c */
        goto L_032D98;                                                 /* 0x032DF6 bra.w $32d98 */
    }
L_032DFA:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032DFA btst.b #$1d, d6; 0x032DFE beq.w $30fbc */
    push_long(m, r, 0x032E08u);                                        /* 0x032E02 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032E08:
    goto L_032DFA;                                                     /* 0x032E08 bra.w $32dfa */
L_032E0C:
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x032E0C move.w #$10, d0 */
    push_long(m, r, 0x032E16u);                                        /* 0x032E10 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032E16:
    return leave(r, 0x030FBCu);                                        /* 0x032E16 bra.w $30fbc */
}
