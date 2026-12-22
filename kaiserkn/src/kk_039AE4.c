/* ROM 0x039AE4: AI handlers 0x039AE4-0x039B87 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_039AE4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039B52u: goto L_039B52;   /* other entry of this span */
    case 0x039B10u: goto L_039B10;
    case 0x039B20u: goto L_039B20;
    case 0x039B40u: goto L_039B40;
    case 0x039B4Eu: goto L_039B4E;
    case 0x039B86u: goto L_039B86;
    default: goto L_039AE4;
    }

L_039AE4:
    push_long(m, r, 0x039AEAu);                                        /* 0x039AE4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039AEA beq.w $39fb0 */
    push_long(m, r, 0x039AF4u);                                        /* 0x039AEE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_039AF4:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x038EBAu);    /* 0x039AF4 cmpi.w #$2, $5c(a3); 0x039AFA bne.w $38eba */
    if ((uint16_t)r->d[2] <= 0x44u) goto L_039B12;                     /* 0x039AFE cmpi.w #$44, d2; 0x039B02 bls.b $39b12 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x039B04 move.w #$1, $58(a2) */
    push_long(m, r, 0x039B10u);                                        /* 0x039B0A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039B10:
    goto L_039AF4;                                                     /* 0x039B10 bra.b $39af4 */
L_039B12:
    if ((int32_t)r->d[6] >= 0) goto L_039B22;                          /* 0x039B12 tst.l d6; 0x039B14 bpl.b $39b22 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039B16 clr.w $58(a2) */
    push_long(m, r, 0x039B20u);                                        /* 0x039B1A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039B20:
    goto L_039B12;                                                     /* 0x039B20 bra.b $39b12 */
L_039B22:
    r->d[0] = 0u;                                                      /* 0x039B22 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039B24 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x039B28 btst.b #$0, $c(a2); 0x039B2E beq.b $39b34 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x039B30 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039B34 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x039B36 move.w #$9, d0 */
    push_long(m, r, 0x039B40u);                                        /* 0x039B3A jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039B40:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x039B40 beq.w $38eba */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x039B44 move.w #$6, d0 */
    push_long(m, r, 0x039B4Eu);                                        /* 0x039B48 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_039B4E:
    return leave(r, 0x038EBAu);                                        /* 0x039B4E bra.w $38eba */
L_039B52:
    push_long(m, r, 0x039B58u);                                        /* 0x039B52 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039B58 beq.w $39fb0 */
    push_long(m, r, 0x039B60u);                                        /* 0x039B5C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039B60 bmi.w $39fb0 */
    push_long(m, r, 0x039B68u);                                        /* 0x039B64 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039B68 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039BB2u);           /* 0x039B6C beq.b $39bb2 */
L_039B6E:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x038EBAu);     /* 0x039B6E btst.b #$1d, d6; 0x039B72 beq.w $38eba */
    push_long(m, r, 0x039B7Cu);                                        /* 0x039B76 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039B7C clr.w $58(a2) */
    push_long(m, r, 0x039B86u);                                        /* 0x039B80 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039B86:
    goto L_039B6E;                                                     /* 0x039B86 bra.b $39b6e */
}
