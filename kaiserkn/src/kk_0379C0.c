/* ROM 0x0379C0: AI handlers 0x0379C0-0x037AF5 (targets of the jump table 0x036F1A), ending in 0x0367D6, 0x037610, 0x037B4A */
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

int Kk_0379C0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037A26u: goto L_037A26;   /* other entry of this span */
    case 0x037A66u: goto L_037A66;   /* other entry of this span */
    case 0x037AC4u: goto L_037AC4;   /* other entry of this span */
    case 0x0379F6u: goto L_0379F6;
    case 0x037A02u: goto L_037A02;
    case 0x037A10u: goto L_037A10;
    case 0x037A22u: goto L_037A22;
    case 0x037A44u: goto L_037A44;
    case 0x037A62u: goto L_037A62;
    case 0x037A98u: goto L_037A98;
    case 0x037AB2u: goto L_037AB2;
    case 0x037AC0u: goto L_037AC0;
    case 0x037AE6u: goto L_037AE6;
    case 0x037AF2u: goto L_037AF2;
    default: goto L_0379C0;
    }

L_0379C0:
    push_long(m, r, 0x0379C6u);                                        /* 0x0379C0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x0379C6 beq.w $37b4a */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_0379FA;                 /* 0x0379CA tst.w $1a(a3); 0x0379CE bne.b $379fa */
    if ((int32_t)r->d[6] < 0) goto L_037A06;                           /* 0x0379D0 tst.l d6; 0x0379D2 bmi.b $37a06 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_037A18;                   /* 0x0379D4 btst.b #$1a, d6; 0x0379D8 bne.b $37a18 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x0379DA move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) {                       /* 0x0379DE btst.b #$0, $c(a2); 0x0379E4 bne.b $379ea */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x0379E6 move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0379EA swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0379EC move.w #$9, d0 */
    push_long(m, r, 0x0379F6u);                                        /* 0x0379F0 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0379F6:
    return leave(r, 0x0367D6u);                                        /* 0x0379F6 bra.w $367d6 */
L_0379FA:
    r->d[0] = 6u;                                                      /* 0x0379FA moveq #$6, d0 */
    push_long(m, r, 0x037A02u);                                        /* 0x0379FC jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_037A02:
    return leave(r, 0x0367D6u);                                        /* 0x037A02 bra.w $367d6 */
L_037A06:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037A06 clr.w $58(a2) */
    push_long(m, r, 0x037A10u);                                        /* 0x037A0A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037A10:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x037A10 tst.l d6; 0x037A12 bpl.w $367d6 */
    goto L_037A06;                                                     /* 0x037A16 bra.b $37a06 */
L_037A18:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037A18 move.w #$33, d0 */
    push_long(m, r, 0x037A22u);                                        /* 0x037A1C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037A22:
    return leave(r, 0x0367D6u);                                        /* 0x037A22 bra.w $367d6 */
L_037A26:
    push_long(m, r, 0x037A2Cu);                                        /* 0x037A26 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037A2C beq.w $37b4a */
    push_long(m, r, 0x037A34u);                                        /* 0x037A30 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037A34 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037A48;                        /* 0x037A38 beq.b $37a48 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037A3A move.w #$33, d0 */
    push_long(m, r, 0x037A44u);                                        /* 0x037A3E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037A44:
    return leave(r, 0x0367D6u);                                        /* 0x037A44 bra.w $367d6 */
L_037A48:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0367D6u);     /* 0x037A48 btst.b #$1d, d6; 0x037A4C beq.w $367d6 */
    push_long(m, r, 0x037A56u);                                        /* 0x037A50 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0xCu);                                    /* 0x037A56 move.w #$c, $58(a2) */
    push_long(m, r, 0x037A62u);                                        /* 0x037A5C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037A62:
    return leave(r, 0x037610u);                                        /* 0x037A62 bra.w $37610 */
L_037A66:
    push_long(m, r, 0x037A6Cu);                                        /* 0x037A66 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037A6C beq.w $37b4a */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_037AB6;                     /* 0x037A70 cmpi.w #$70, d2; 0x037A74 bls.b $37ab6 */
L_037A76:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x037A76 move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xEAu));          /* 0x037A7A addi.w #$ea, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_037A9A; /* 0x037A7E cmp.w $18(a3), d0; 0x037A82 ble.b $37a9a */
L_037A84:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x0367D6u);  /* 0x037A84 cmpi.w #$f, $5c(a3); 0x037A8A bne.w $367d6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037A8E clr.w $58(a2) */
    push_long(m, r, 0x037A98u);                                        /* 0x037A92 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037A98:
    goto L_037A76;                                                     /* 0x037A98 bra.b $37a76 */
L_037A9A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x037A9A move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x037A9E addi.w #$ec, d0 */
    if ((int16_t)r->d[0] < (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_037A84; /* 0x037AA2 cmp.w $18(a3), d0; 0x037AA6 blt.b $37a84 */
    r->d[0] = set_word(r->d[0], 0x3Bu);                                /* 0x037AA8 move.w #$3b, d0 */
    push_long(m, r, 0x037AB2u);                                        /* 0x037AAC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037AB2:
    return leave(r, 0x0367D6u);                                        /* 0x037AB2 bra.w $367d6 */
L_037AB6:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037AB6 move.w #$33, d0 */
    push_long(m, r, 0x037AC0u);                                        /* 0x037ABA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037AC0:
    return leave(r, 0x0367D6u);                                        /* 0x037AC0 bra.w $367d6 */
L_037AC4:
    push_long(m, r, 0x037ACAu);                                        /* 0x037AC4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037ACA beq.b $37b4a */
L_037ACC:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x0367D6u);  /* 0x037ACC cmpi.w #$e, $5c(a3); 0x037AD2 bne.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_037AE8;                     /* 0x037AD6 cmpi.w #$70, d2; 0x037ADA bls.b $37ae8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037ADC clr.w $58(a2) */
    push_long(m, r, 0x037AE6u);                                        /* 0x037AE0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037AE6:
    goto L_037ACC;                                                     /* 0x037AE6 bra.b $37acc */
L_037AE8:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037AE8 move.w #$33, d0 */
    push_long(m, r, 0x037AF2u);                                        /* 0x037AEC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037AF2:
    return leave(r, 0x0367D6u);                                        /* 0x037AF2 bra.w $367d6 */
}
