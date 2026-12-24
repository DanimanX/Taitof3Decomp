/* ROM 0x03C484: AI handlers 0x03C484-0x03C53D (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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

int Kk_03C484(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03C52Eu: goto L_03C52E;
    case 0x03C4DCu: goto L_03C4DC;   /* other entry of this span */
    case 0x03C4BAu: goto L_03C4BA;
    case 0x03C4C6u: goto L_03C4C6;
    case 0x03C4D4u: goto L_03C4D4;
    case 0x03C510u: goto L_03C510;
    case 0x03C51Cu: goto L_03C51C;
    case 0x03C52Au: goto L_03C52A;
    default: goto L_03C484;
    }

L_03C484:
    push_long(m, r, 0x03C48Au);                                        /* 0x03C484 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03C52E;                        /* 0x03C48A beq.w $3c52e */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_03C4BE;                 /* 0x03C48E tst.w $1a(a3); 0x03C492 bne.b $3c4be */
    if ((int32_t)r->d[6] < 0) goto L_03C4CA;                           /* 0x03C494 tst.l d6; 0x03C496 bmi.b $3c4ca */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03C4CA;                   /* 0x03C498 btst.b #$1a, d6; 0x03C49C bne.b $3c4ca */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x03C49E move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03C4A2 btst.b #$0, $c(a2); 0x03C4A8 beq.b $3c4ae */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x03C4AA move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C4AE swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03C4B0 move.w #$9, d0 */
    push_long(m, r, 0x03C4BAu);                                        /* 0x03C4B4 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C4BA:
    return leave(r, 0x03B6E0u);                                        /* 0x03C4BA bra.w $3b6e0 */
L_03C4BE:
    r->d[0] = 6u;                                                      /* 0x03C4BE moveq #$6, d0 */
    push_long(m, r, 0x03C4C6u);                                        /* 0x03C4C0 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_03C4C6:
    return leave(r, 0x03B6E0u);                                        /* 0x03C4C6 bra.w $3b6e0 */
L_03C4CA:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C4CA clr.w $58(a2) */
    push_long(m, r, 0x03C4D4u);                                        /* 0x03C4CE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C4D4:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C4D4 tst.l d6; 0x03C4D6 bpl.w $3b6e0 */
    goto L_03C4CA;                                                     /* 0x03C4DA bra.b $3c4ca */
L_03C4DC:
    push_long(m, r, 0x03C4E2u);                                        /* 0x03C4DC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03C52E;                        /* 0x03C4E2 beq.b $3c52e */
L_03C4E4:
    push_long(m, r, 0x03C4E8u);                                        /* 0x03C4E4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03C4E8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03C520;                        /* 0x03C4EC beq.b $3c520 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x03C4EE move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x03C4F2 addi.w #$ec, d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[3] + 0x18u)) goto L_03C512;  /* 0x03C4F6 cmp.w $18(a3), d0; 0x03C4FA beq.b $3c512 */
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x03B6E0u);  /* 0x03C4FC cmpi.w #$f, $5c(a3); 0x03C502 bne.w $3b6e0 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C506 clr.w $58(a2) */
    push_long(m, r, 0x03C510u);                                        /* 0x03C50A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C510:
    goto L_03C4E4;                                                     /* 0x03C510 bra.b $3c4e4 */
L_03C512:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C512 move.w #$1d, d0 */
    push_long(m, r, 0x03C51Cu);                                        /* 0x03C516 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C51C:
    return leave(r, 0x03B6E0u);                                        /* 0x03C51C bra.w $3b6e0 */
L_03C520:
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x03C520 move.w #$1a, d0 */
    push_long(m, r, 0x03C52Au);                                        /* 0x03C524 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C52A:
    return leave(r, 0x03B6E0u);                                        /* 0x03C52A bra.w $3b6e0 */
L_03C52E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x03C52E move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03C532 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x03C53Eu + (uint32_t)(int16_t)r->d[0])); /* 0x03C534 move.w $3c53e(pc, d0.w), $11e(a2) */
    return leave(r, 0x03B6E0u);                                        /* 0x03C53A bra.w $3b6e0 */
}
