/* ROM 0x03C2F2: AI handlers 0x03C2F2-0x03C38F (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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

int Kk_03C2F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03C360u: goto L_03C360;   /* other entry of this span */
    case 0x03C31Eu: goto L_03C31E;
    case 0x03C32Eu: goto L_03C32E;
    case 0x03C34Eu: goto L_03C34E;
    case 0x03C35Cu: goto L_03C35C;
    case 0x03C37Eu: goto L_03C37E;
    case 0x03C38Cu: goto L_03C38C;
    default: goto L_03C2F2;
    }

L_03C2F2:
    push_long(m, r, 0x03C2F8u);                                        /* 0x03C2F2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03C52Eu);           /* 0x03C2F8 beq.w $3c52e */
    push_long(m, r, 0x03C302u);                                        /* 0x03C2FC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_03C302:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x03B6E0u);    /* 0x03C302 cmpi.w #$2, $5c(a3); 0x03C308 bne.w $3b6e0 */
    if ((uint16_t)r->d[2] <= 0x44u) goto L_03C320;                     /* 0x03C30C cmpi.w #$44, d2; 0x03C310 bls.b $3c320 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03C312 move.w #$1, $58(a2) */
    push_long(m, r, 0x03C31Eu);                                        /* 0x03C318 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C31E:
    goto L_03C302;                                                     /* 0x03C31E bra.b $3c302 */
L_03C320:
    if ((int32_t)r->d[6] >= 0) goto L_03C330;                          /* 0x03C320 tst.l d6; 0x03C322 bpl.b $3c330 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C324 clr.w $58(a2) */
    push_long(m, r, 0x03C32Eu);                                        /* 0x03C328 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C32E:
    goto L_03C320;                                                     /* 0x03C32E bra.b $3c320 */
L_03C330:
    r->d[0] = 0u;                                                      /* 0x03C330 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03C332 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03C336 btst.b #$0, $c(a2); 0x03C33C beq.b $3c342 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x03C33E move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C342 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03C344 move.w #$18, d0 */
    push_long(m, r, 0x03C34Eu);                                        /* 0x03C348 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C34E:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03C34E beq.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03C352 move.w #$6, d0 */
    push_long(m, r, 0x03C35Cu);                                        /* 0x03C356 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_03C35C:
    return leave(r, 0x03B6E0u);                                        /* 0x03C35C bra.w $3b6e0 */
L_03C360:
    push_long(m, r, 0x03C366u);                                        /* 0x03C360 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03C52Eu);           /* 0x03C366 beq.w $3c52e */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_03C382; /* 0x03C36A tst.b ([$2c, a2], $1); 0x03C372 bmi.b $3c382 */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03C374 move.w #$a, d0 */
    push_long(m, r, 0x03C37Eu);                                        /* 0x03C378 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C37E:
    return leave(r, 0x03B6E0u);                                        /* 0x03C37E bra.w $3b6e0 */
L_03C382:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C382 move.w #$1d, d0 */
    push_long(m, r, 0x03C38Cu);                                        /* 0x03C386 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C38C:
    return leave(r, 0x03B6E0u);                                        /* 0x03C38C bra.w $3b6e0 */
}
