/* ROM 0x028608: logo wave of the Japanese attract mode: a script at 0x02872C of (delay, tile, wait) triples, each run through a
 * 16-step colour fade in and out with 0x0286D2. Only for region word 0x1FFFFE == 1 (this ROM has 3: it ends at once). */
#include "kk_auto.h"

int Kk_028608(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00028608u: goto L_028608;
    case 0x00028614u: goto L_028614;
    case 0x0002862Au: goto L_02862A;
    case 0x00028666u: goto L_028666;
    case 0x00028684u: goto L_028684;
    case 0x000286C0u: goto L_0286C0;
    default: goto L_028608;
    }

L_028608:
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_0286CE;                /* 0x028608..0x028610 cmpi.w #$1, $1ffffe.l ; bne.w $286ce */
L_028614:
    r->a[4] = 0x0002872Cu;                                             /* 0x028614 lea.l $2872c(pc), a4 */
    push_long(m, r, r->a[6]);                                          /* 0x028618 link.w a6, #$ff80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;
L_02861C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x02861C..0x028622 move.w (a4)+, d0 ; bmi.w $286ce ; beq.b $2862c */
    r->a[4] += 2u;
    if ((int16_t)r->d[0] < 0) goto L_0286CE;
    if ((uint16_t)r->d[0] == 0u) goto L_02862C;
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x028624 move.w d0, -(a7) */
    push_long(m, r, 0x0002862Au);                                      /* 0x028626 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02862A:
    r->a[7] += 2u;                                                     /* 0x02862A addq.l #$2, a7 */
L_02862C:
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4]));                     /* 0x02862C move.w (a4)+, d4 */
    r->a[4] += 2u;
    r->d[7] = 0xFu;                                                    /* 0x02862E moveq #$f, d7 */
L_028630:
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[7]);                    /* 0x028630 move.w d7, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 2));   /* 0x028632 lsl.w #$2, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x028634 move.w d2, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x028636 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x028638 add.w d0, d2 */
    r->d[0] = set_word(r->d[0], 0x6C84u);                              /* 0x02863A move.w #$6c84, d0 */
    r->a[0] = 0x000289C0u;                                             /* 0x02863E lea.l $289c0(pc), a0 */
    r->d[1] = 0u;                                                      /* 0x028642 moveq #$0, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x028644 lea.l -$80(a6), a1 */
    push_long(m, r, 0x0002864Cu);                                      /* 0x028648 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, 0x000286FCu + (uint32_t)(int32_t)(int16_t)r->d[7]); /* 0x02864C move.b $ae(a16, d7.w), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0002870Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x028652 move.w $b8(a16, d7.w * 2), d1 */
    ;                                                                  /* 0x028658 nop  */
    push_long(m, r, 0x0002865Eu);                                      /* 0x02865A jsr $286d2(pc) */
    if (Kk_0286D2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x02865E move.w #$1, -(a7) */
    push_long(m, r, 0x00028666u);                                      /* 0x028662 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_028666:
    r->a[7] += 2u;                                                     /* 0x028666 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x028668 dbra d7, $28630 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_028630;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                     /* 0x02866C move.w (a4)+, d7 */
    r->a[4] += 2u;
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0021u)); /* 0x02866E..0x028672 subi.w #$21, d7 ; bmi.b $2868a */
    if ((int16_t)r->d[7] < 0) goto L_02868A;
    r->d[5] = 0u;                                                      /* 0x028674 moveq #$0, d5 */
    r->d[1] = 0u;                                                      /* 0x028676 moveq #$0, d1 */
L_028678:
    push_long(m, r, 0x0002867Cu);                                      /* 0x028678 jsr $286d2(pc) */
    if (Kk_0286D2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x02867C move.w #$1, -(a7) */
    push_long(m, r, 0x00028684u);                                      /* 0x028680 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_028684:
    r->a[7] += 2u;                                                     /* 0x028684 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x028686 dbra d7, $28678 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_028678;
L_02868A:
    r->d[7] = 0u;                                                      /* 0x02868A moveq #$0, d7 */
L_02868C:
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[7]);                    /* 0x02868C move.w d7, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 2));   /* 0x02868E lsl.w #$2, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x028690 move.w d2, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x028692 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x028694 add.w d0, d2 */
    r->d[0] = set_word(r->d[0], 0x6C84u);                              /* 0x028696 move.w #$6c84, d0 */
    r->a[0] = 0x000289C0u;                                             /* 0x02869A lea.l $289c0(pc), a0 */
    r->d[1] = 0u;                                                      /* 0x02869E moveq #$0, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0286A0 lea.l -$80(a6), a1 */
    push_long(m, r, 0x000286A8u);                                      /* 0x0286A4 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, 0x000286FCu + (uint32_t)(int32_t)(int16_t)r->d[7]); /* 0x0286A8 move.b $286fc(pc, d7.w), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0002870Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x0286AC move.w $2870c(pc, d7.w), d1 */
    ;                                                                  /* 0x0286B0 nop  */
    ;                                                                  /* 0x0286B2 nop  */
    push_long(m, r, 0x000286B8u);                                      /* 0x0286B4 jsr $286d2(pc) */
    if (Kk_0286D2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0286B8 move.w #$1, -(a7) */
    push_long(m, r, 0x000286C0u);                                      /* 0x0286BC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0286C0:
    r->a[7] += 2u;                                                     /* 0x0286C0 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x0286C2 addq.w #$1, d7 */
    if ((uint16_t)r->d[7] <= 0x000Fu) goto L_02868C;                   /* 0x0286C4..0x0286C8 cmpi.w #$f, d7 ; bls.b $2868c */
    goto L_02861C;                                                     /* 0x0286CA bra.w $2861c */
L_0286CE:
    push_long(m, r, 0x000286D2u);                                      /* 0x0286CE jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
