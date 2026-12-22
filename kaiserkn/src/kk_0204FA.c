/* ROM 0x0204FA: two effect tasks. 0x0204FA: one puff rising (D2) and drifting left or right (sign of the start argument) for 0x18 frames.
 * 0x020556: two stars thrown to both sides of the fighter A2 (locals at A5+0x3EEE / +0x3F6E), moved and drawn by 0x0205E4. */
#include "kk_auto.h"

int Kk_0204FA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000204FAu: goto L_0204FA;
    case 0x00020546u: goto L_020546;
    case 0x00020556u: goto L_020556;
    case 0x000205E0u: goto L_0205E0;
    default: return -1;
    }

L_0204FA:
    r->d[2] = rd32(m, r->a[7]);                                        /* 0x0204FA move.l (a7)+, d2 */
    r->a[7] += 4u;
    r->d[3] = 0u;                                                      /* 0x0204FC moveq #$0, d3 */
    r->d[4] = 0u;                                                      /* 0x0204FE moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0x000Fu);                              /* 0x020500 move.w #$f, d4 */
    r->d[5] = set_word(r->d[5], 0x0304u);                              /* 0x020504 move.w #$304, d5 */
    r->d[6] = 0u;                                                      /* 0x020508 moveq #$0, d6 */
    r->d[7] = r->d[2];                                                 /* 0x02050A move.l d2, d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x02050C swap d7 */
    if ((int16_t)r->d[7] < 0) goto L_020516;                           /* 0x02050E..0x020510 tst.w d7 ; bmi.b $20516 */
    r->d[7] = 4u;                                                      /* 0x020512 moveq #$4, d7 */
    goto L_020518;                                                     /* 0x020514 bra.b $20518 */
L_020516:
    r->d[7] = 0xFFFFFFFCu;                                             /* 0x020516 moveq #$fc, d7 */
L_020518:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x020518 addq.w #$1, d6 */
    if ((int16_t)r->d[6] >= 24) goto L_020552;                         /* 0x02051A..0x02051E cmpi.w #$18, d6 ; bge.b $20552 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[7])); /* 0x020520 add.w d7, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x020522 addq.w #$1, d3 */
L_020524:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x020524 move.w d6, d0 */
    if ((r->d[0] & 0x1u) != 0u) goto L_02053E;                         /* 0x020526..0x02052A btst.b #$0, d0 ; bne.b $2053e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));   /* 0x02052C lsr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12A8u)); /* 0x02052E addi.w #$12a8, d0 */
    push_long(m, r, r->d[6]);                                          /* 0x020532 movem.l d2-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x0002053Au);                                      /* 0x020536 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x02053A movem.l (a7)+, d2-d6 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
L_02053E:
    push_word(m, r, 0x0001u);                                          /* 0x02053E move.w #$1, -(a7) */
    push_long(m, r, 0x00020546u);                                      /* 0x020542 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020546:
    r->a[7] += 2u;                                                     /* 0x020546 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020524;            /* 0x020548..0x02054E btst.b #$0, $13a9(a5) ; bne.b $20524 */
    goto L_020518;                                                     /* 0x020550 bra.b $20518 */
L_020552:
    push_long(m, r, 0x00020556u);                                      /* 0x020552 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_020556:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020556 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = a5 + 0x3EEEu;                                            /* 0x020558 lea.l $3eee(a5), a4 */
    if (rd16(m, r->a[2] + 0x14u) == 0x0006u) goto L_020568;            /* 0x02055C..0x020562 cmpi.w #$6, $14(a2) ; beq.b $20568 */
    r->a[4] = a5 + 0x3F6Eu;                                            /* 0x020564 lea.l $3f6e(a5), a4 */
L_020568:
    r->a[3] = r->a[4];                                                 /* 0x020568 movea.l a4, a3 */
    wr32(m, r->a[3] + 0x2u, 0x00200000u);                              /* 0x02056A move.l #$200000, $2(a3) */
    wr32(m, r->a[3] + 0x6u, 0x0000E000u);                              /* 0x020572 move.l #$e000, $6(a3) */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[2] + 0x8u));                  /* 0x02057A move.l $8(a2), $a(a3) */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[3] + 0xAu) + 0x00700000u);    /* 0x020580 addi.l #$700000, $a(a3) */
    wr32(m, r->a[3] + 0xEu, 0u);                                       /* 0x020588 clr.l $e(a3) */
    wr32(m, r->a[3] + 0x12u, 0xFFFFE000u);                             /* 0x02058C move.l #$ffffe000, $12(a3) */
    wr16(m, r->a[3] + 0x16u, 0u);                                      /* 0x020594 clr.w $16(a3) */
    r->a[3] = r->a[4] + 0x18u;                                         /* 0x020598 lea.l $18(a4), a3 */
    wr32(m, r->a[3] + 0x2u, 0xFFE00000u);                              /* 0x02059C move.l #$ffe00000, $2(a3) */
    wr32(m, r->a[3] + 0x6u, 0xFFFF2000u);                              /* 0x0205A4 move.l #$ffff2000, $6(a3) */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[2] + 0x8u));                  /* 0x0205AC move.l $8(a2), $a(a3) */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[3] + 0xAu) + 0x00700000u);    /* 0x0205B2 addi.l #$700000, $a(a3) */
    wr32(m, r->a[3] + 0xEu, 0u);                                       /* 0x0205BA clr.l $e(a3) */
    wr32(m, r->a[3] + 0x12u, 0xFFFFE000u);                             /* 0x0205BE move.l #$ffffe000, $12(a3) */
    wr16(m, r->a[3] + 0x16u, 0u);                                      /* 0x0205C6 clr.w $16(a3) */
L_0205CA:
    r->a[3] = r->a[4];                                                 /* 0x0205CA movea.l a4, a3 */
    push_long(m, r, 0x000205D0u);                                      /* 0x0205CC jsr $205e4(pc) */
    r->pc = 0x000205E4u;
    if (Kk_0205E4(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
    r->a[3] = r->a[4] + 0x18u;                                         /* 0x0205D0 lea.l $18(a4), a3 */
    push_long(m, r, 0x000205D8u);                                      /* 0x0205D4 jsr $205e4(pc) */
    r->pc = 0x000205E4u;
    if (Kk_0205E4(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
    push_word(m, r, 0x0001u);                                          /* 0x0205D8 move.w #$1, -(a7) */
    push_long(m, r, 0x000205E0u);                                      /* 0x0205DC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0205E0:
    r->a[7] += 2u;                                                     /* 0x0205E0 addq.l #$2, a7 */
    goto L_0205CA;                                                     /* 0x0205E2 bra.b $205ca */
}
