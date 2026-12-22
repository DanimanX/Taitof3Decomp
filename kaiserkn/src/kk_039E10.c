/* ROM 0x039E10: AI handlers 0x039E10-0x039F0B (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_039E10(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039E48u: goto L_039E48;   /* other entry of this span */
    case 0x039E80u: goto L_039E80;   /* other entry of this span */
    case 0x039EBCu: goto L_039EBC;   /* other entry of this span */
    case 0x039E28u: goto L_039E28;
    case 0x039E44u: goto L_039E44;
    case 0x039E60u: goto L_039E60;
    case 0x039E7Cu: goto L_039E7C;
    case 0x039E98u: goto L_039E98;
    case 0x039EB8u: goto L_039EB8;
    case 0x039EE8u: goto L_039EE8;
    case 0x039EF6u: goto L_039EF6;
    case 0x039F04u: goto L_039F04;
    default: goto L_039E10;
    }

L_039E10:
    push_long(m, r, 0x039E16u);                                        /* 0x039E10 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039E16 beq.w $39fb0 */
    push_long(m, r, 0x039E1Eu);                                        /* 0x039E1A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039E1E bmi.w $39fb0 */
L_039E22:
    push_long(m, r, 0x039E28u);                                        /* 0x039E22 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039E28:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_039E22;       /* 0x039E28 cmpi.w #$a, $62(a3); 0x039E2E ble.b $39e22 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x038EBAu); /* 0x039E30 cmpi.w #$18, $62(a3); 0x039E36 bgt.w $38eba */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039E3A move.w #$2e, d0 */
    push_long(m, r, 0x039E44u);                                        /* 0x039E3E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039E44:
    return leave(r, 0x038EBAu);                                        /* 0x039E44 bra.w $38eba */
L_039E48:
    push_long(m, r, 0x039E4Eu);                                        /* 0x039E48 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039E4E beq.w $39fb0 */
    push_long(m, r, 0x039E56u);                                        /* 0x039E52 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039E56 bmi.w $39fb0 */
L_039E5A:
    push_long(m, r, 0x039E60u);                                        /* 0x039E5A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039E60:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_039E5A;         /* 0x039E60 cmpi.w #$5, $62(a3); 0x039E66 ble.b $39e5a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x038EBAu); /* 0x039E68 cmpi.w #$f, $62(a3); 0x039E6E bgt.w $38eba */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039E72 move.w #$2e, d0 */
    push_long(m, r, 0x039E7Cu);                                        /* 0x039E76 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039E7C:
    return leave(r, 0x038EBAu);                                        /* 0x039E7C bra.w $38eba */
L_039E80:
    push_long(m, r, 0x039E86u);                                        /* 0x039E80 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039E86 beq.w $39fb0 */
    push_long(m, r, 0x039E8Eu);                                        /* 0x039E8A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039E8E bmi.w $39fb0 */
L_039E92:
    push_long(m, r, 0x039E98u);                                        /* 0x039E92 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039E98:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x039E98 tst.l d6; 0x039E9A bpl.w $38eba */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x038EBAu); /* 0x039E9E cmpi.w #$16, $62(a3); 0x039EA4 bgt.w $38eba */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_039E92;                      /* 0x039EA8 cmpi.w #$9a, d2; 0x039EAC bhi.b $39e92 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039EAE move.w #$2e, d0 */
    push_long(m, r, 0x039EB8u);                                        /* 0x039EB2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039EB8:
    return leave(r, 0x038EBAu);                                        /* 0x039EB8 bra.w $38eba */
L_039EBC:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_039EEC;                 /* 0x039EBC tst.w $1a(a3); 0x039EC0 bne.b $39eec */
    if ((int32_t)r->d[6] < 0) goto L_039EFA;                           /* 0x039EC2 tst.l d6; 0x039EC4 bmi.b $39efa */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_039EFA;                   /* 0x039EC6 btst.b #$1a, d6; 0x039ECA bne.b $39efa */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x039ECC move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x039ED0 btst.b #$0, $c(a2); 0x039ED6 beq.b $39edc */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x039ED8 move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039EDC swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x039EDE move.w #$8, d0 */
    push_long(m, r, 0x039EE8u);                                        /* 0x039EE2 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039EE8:
    return leave(r, 0x038EBAu);                                        /* 0x039EE8 bra.w $38eba */
L_039EEC:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x039EEC move.w #$6, d0 */
    push_long(m, r, 0x039EF6u);                                        /* 0x039EF0 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_039EF6:
    return leave(r, 0x038EBAu);                                        /* 0x039EF6 bra.w $38eba */
L_039EFA:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039EFA clr.w $58(a2) */
    push_long(m, r, 0x039F04u);                                        /* 0x039EFE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039F04:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x039F04 tst.l d6; 0x039F06 bpl.w $38eba */
    goto L_039EFA;                                                     /* 0x039F0A bra.b $39efa */
}
