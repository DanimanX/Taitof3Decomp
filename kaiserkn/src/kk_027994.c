/* ROM 0x027994: falling-spark effect task: 16 records of 0x10 bytes in the stack frame, moved by 0x027AFE, drawn by 0x027ABA, new ones
 * from 0x027A74 every 8 frames for 0x80 frames; then it speeds up until all are gone and the height -0x108(a6) passes 0xF0. */
#include "kk_auto.h"

int Kk_027994(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00027994u: goto L_027994;
    case 0x000279DEu: goto L_0279DE;
    case 0x00027A1Au: goto L_027A1A;
    case 0x00027A5Eu: goto L_027A5E;
    default: return -1;
    }

L_027994:
    push_long(m, r, r->a[6]);                                          /* 0x027994 link.w a6, #$fef0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x110u;
    r->d[7] = 7u;                                                      /* 0x027998 moveq #$7, d7 */
    r->a[4] = r->a[6] - 0x100u;                                        /* 0x02799A lea.l -$100(a6), a4 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x02799E moveq #$ff, d0 */
L_0279A0:
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x0279A0 move.w d0, (a4) */
    wr16(m, r->a[4] + 0xCu, 0x14BFu);                                  /* 0x0279A2 move.w #$14bf, $c(a4) */
    r->a[4] += 0x10u;                                                  /* 0x0279A8 lea.l $10(a4), a4 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x0279AC move.w d0, (a4) */
    wr16(m, r->a[4] + 0xCu, 0x14C0u);                                  /* 0x0279AE move.w #$14c0, $c(a4) */
    r->a[4] += 0x10u;                                                  /* 0x0279B4 lea.l $10(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x0279B8 dbra d7, $279a0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0279A0;
    wr32(m, r->a[6] - 0x108u, 0x009C0000u);                            /* 0x0279BC move.l #$9c0000, -$108(a6) */
    wr32(m, r->a[6] - 0x104u, 0u);                                     /* 0x0279C4 clr.l -$104(a6) */
    wr16(m, r->a[6] - 0x10Eu, 0u);                                     /* 0x0279C8 clr.w -$10e(a6) */
    wr16(m, r->a[6] - 0x110u, 0x0007u);                                /* 0x0279CC move.w #$7, -$110(a6) */
L_0279D2:
    push_long(m, r, 0x000279D6u);                                      /* 0x0279D2 jsr $27aba(pc) */
    if (Kk_027ABA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0279D6 move.w #$1, -(a7) */
    push_long(m, r, 0x000279DEu);                                      /* 0x0279DA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0279DE:
    r->a[7] += 2u;                                                     /* 0x0279DE addq.l #$2, a7 */
    wr16(m, r->a[6] - 0x110u, (uint16_t)(rd16(m, r->a[6] - 0x110u) - 0x0001u)); /* 0x0279E0..0x0279E4 subq.w #$1, -$110(a6) ; bpl.b $279d2 */
    if ((int16_t)rd16(m, r->a[6] - 0x110u) >= 0) goto L_0279D2;
    wr32(m, r->a[6] - 0x10Cu, 0x1C2D3E4Fu);                            /* 0x0279E6 move.l #$1c2d3e4f, -$10c(a6) */
    wr16(m, r->a[6] - 0x110u, 0x007Fu);                                /* 0x0279EE move.w #$7f, -$110(a6) */
L_0279F4:
    r->d[7] = 0xFu;                                                    /* 0x0279F4 moveq #$f, d7 */
    r->a[4] = r->a[6] - 0x100u;                                        /* 0x0279F6 lea.l -$100(a6), a4 */
L_0279FA:
    push_long(m, r, 0x000279FEu);                                      /* 0x0279FA jsr $27afe(pc) */
    if (Kk_027AFE(m, r) < 0) return -1;
    r->a[4] += 0x10u;                                                  /* 0x0279FE lea.l $10(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x027A02 dbra d7, $279fa */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0279FA;
    wr32(m, r->a[6] - 0x104u, rd32(m, r->a[6] - 0x104u) + 0x00000020u); /* 0x027A06 addi.l #$20, -$104(a6) */
    push_long(m, r, 0x00027A12u);                                      /* 0x027A0E jsr $27aba(pc) */
    if (Kk_027ABA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x027A12 move.w #$1, -(a7) */
    push_long(m, r, 0x00027A1Au);                                      /* 0x027A16 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_027A1A:
    r->a[7] += 2u;                                                     /* 0x027A1A addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x110u));            /* 0x027A1C move.w -$110(a6), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x027A20..0x027A24 andi.w #$7, d0 ; bne.b $27a2a */
    if ((uint16_t)r->d[0] != 0u) goto L_027A2A;
    push_long(m, r, 0x00027A2Au);                                      /* 0x027A26 jsr $27a74(pc) */
    if (Kk_027A74(m, r) < 0) return -1;
L_027A2A:
    wr16(m, r->a[6] - 0x110u, (uint16_t)(rd16(m, r->a[6] - 0x110u) - 0x0001u)); /* 0x027A2A..0x027A2E subq.w #$1, -$110(a6) ; bpl.b $279f4 */
    if ((int16_t)rd16(m, r->a[6] - 0x110u) >= 0) goto L_0279F4;
L_027A30:
    r->d[7] = 0xFu;                                                    /* 0x027A30 moveq #$f, d7 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[7]);                    /* 0x027A32 move.w d7, d6 */
    r->a[4] = r->a[6] - 0x100u;                                        /* 0x027A34 lea.l -$100(a6), a4 */
L_027A38:
    push_long(m, r, 0x00027A3Cu);                                      /* 0x027A38 jsr $27afe(pc) */
    if (Kk_027AFE(m, r) < 0) return -1;
    if ((int16_t)rd16(m, r->a[4]) >= 0) goto L_027A42;                 /* 0x027A3C..0x027A3E tst.w (a4) ; bpl.b $27a42 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x027A40 subq.w #$1, d6 */
L_027A42:
    r->a[4] += 0x10u;                                                  /* 0x027A42 lea.l $10(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x027A46 dbra d7, $27a38 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_027A38;
    wr32(m, r->a[6] - 0x104u, rd32(m, r->a[6] - 0x104u) + 0x00000180u); /* 0x027A4A addi.l #$180, -$104(a6) */
    push_long(m, r, 0x00027A56u);                                      /* 0x027A52 jsr $27aba(pc) */
    if (Kk_027ABA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x027A56 move.w #$1, -(a7) */
    push_long(m, r, 0x00027A5Eu);                                      /* 0x027A5A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_027A5E:
    r->a[7] += 2u;                                                     /* 0x027A5E addq.l #$2, a7 */
    wr16(m, r->a[6] - 0x110u, (uint16_t)(rd16(m, r->a[6] - 0x110u) - 0x0001u)); /* 0x027A60 subq.w #$1, -$110(a6) */
    if ((int16_t)r->d[6] >= 0) goto L_027A30;                          /* 0x027A64..0x027A66 tst.w d6 ; bpl.b $27a30 */
    if ((int16_t)rd16(m, r->a[6] - 0x108u) <= 240) goto L_027A30;      /* 0x027A68..0x027A6E cmpi.w #$f0, -$108(a6) ; ble.b $27a30 */
    push_long(m, r, 0x00027A74u);                                      /* 0x027A70 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
