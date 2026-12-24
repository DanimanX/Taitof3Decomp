/* ROM 0x039F0C: AI handlers 0x039F0C-0x039FBF (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_039F0C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039FB0u: goto L_039FB0;
    case 0x039F52u: goto L_039F52;   /* other entry of this span */
    case 0x039F92u: goto L_039F92;   /* other entry of this span */
    case 0x039F32u: goto L_039F32;
    case 0x039F50u: goto L_039F50;
    case 0x039F82u: goto L_039F82;
    case 0x039F8Eu: goto L_039F8E;
    case 0x039FACu: goto L_039FAC;
    default: goto L_039F0C;
    }

L_039F0C:
    push_long(m, r, 0x039F12u);                                        /* 0x039F0C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_039FB0;                        /* 0x039F12 beq.w $39fb0 */
    push_long(m, r, 0x039F1Au);                                        /* 0x039F16 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_039FB0;                           /* 0x039F1A bmi.w $39fb0 */
    push_long(m, r, 0x039F22u);                                        /* 0x039F1E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039F22 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039F36;                        /* 0x039F26 beq.b $39f36 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039F28 move.w #$2e, d0 */
    push_long(m, r, 0x039F32u);                                        /* 0x039F2C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039F32:
    return leave(r, 0x038EBAu);                                        /* 0x039F32 bra.w $38eba */
L_039F36:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x038EBAu);     /* 0x039F36 btst.b #$1d, d6; 0x039F3A beq.w $38eba */
    push_long(m, r, 0x039F44u);                                        /* 0x039F3E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0xCu);                                    /* 0x039F44 move.w #$c, $58(a2) */
    push_long(m, r, 0x039F50u);                                        /* 0x039F4A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039F50:
    goto L_039F36;                                                     /* 0x039F50 bra.b $39f36 */
L_039F52:
    push_long(m, r, 0x039F58u);                                        /* 0x039F52 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_039FB0;                        /* 0x039F58 beq.b $39fb0 */
    push_long(m, r, 0x039F5Eu);                                        /* 0x039F5A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_039FB0;                           /* 0x039F5E bmi.w $39fb0 */
L_039F62:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x038EBAu);  /* 0x039F62 cmpi.w #$e, $5c(a3); 0x039F68 bne.w $38eba */
    if ((uint16_t)r->d[2] <= 0x78u) goto L_039F84;                     /* 0x039F6C cmpi.w #$78, d2; 0x039F70 bls.b $39f84 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039F72 clr.w $58(a2) */
    push_long(m, r, 0x039F7Cu);                                        /* 0x039F76 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x039F82u);                                        /* 0x039F7C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039F82:
    goto L_039F62;                                                     /* 0x039F82 bra.b $39f62 */
L_039F84:
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x039F84 move.w #$18, d0 */
    push_long(m, r, 0x039F8Eu);                                        /* 0x039F88 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039F8E:
    return leave(r, 0x038EBAu);                                        /* 0x039F8E bra.w $38eba */
L_039F92:
    push_long(m, r, 0x039F98u);                                        /* 0x039F92 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_039FB0;                        /* 0x039F98 beq.b $39fb0 */
    push_long(m, r, 0x039F9Eu);                                        /* 0x039F9A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_039FB0;                           /* 0x039F9E bmi.w $39fb0 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039FA2 move.w #$2e, d0 */
    push_long(m, r, 0x039FACu);                                        /* 0x039FA6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039FAC:
    return leave(r, 0x038EBAu);                                        /* 0x039FAC bra.w $38eba */
L_039FB0:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x039FB0 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x039FB4 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x039FC0u + (uint32_t)(int16_t)r->d[0])); /* 0x039FB6 move.w $39fc0(pc, d0.w), $11e(a2) */
    return leave(r, 0x038EBAu);                                        /* 0x039FBC bra.w $38eba */
}
