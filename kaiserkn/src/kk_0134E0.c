/* ROM 0x0134E0: fighter move code reached by a branch (ble 0x0133C2): one entry per handler: 0x0134E0 (animation
 * 0x58), 0x01353E (animation 0x57), 0x0135AE (animation 0x59), 0x0135BC (animation 0x5A), 0x0135CA (animation 0x5B),
 * 0x0135D8 (animation 0x5C), 0x0135E6 (animation 0x5D, sound 0x07/0x08/0x8D), 0x0136BA (animation 0x5E), 0x0136C4
 * (animation 0x5F), 0x0136CE (animation 0x60), 0x0136D8 (animation 0x61). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* 0x096C5C: copy length-prefixed sound command packet at A5+0x76A2 into ring buffer at A1. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d0w = rd8(m, a2++);                                   /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        if (d0w-- == 0u) {                                         /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
    }
    r->d[0] = (uint32_t)d0w;                                       /* d0 high word was 0, low ends at 0xFFFF */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
}

/* 0x096ED4: dispatch a sound stop/cleanup command for table entry arg0. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7];
    uint32_t d0_s = r->d[0], d1_s = r->d[1], d2_s = r->d[2];
    uint32_t a0_s = r->a[0], a1_s = r->a[1], a2_s = r->a[2], a3_s = r->a[3];
    uint16_t d0w, d1w;
    uint32_t a0, a1;
    int16_t disp;

    /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    push_long(m, r, a3_s);
    push_long(m, r, a2_s);
    push_long(m, r, a1_s);
    push_long(m, r, a0_s);
    push_long(m, r, d2_s);
    push_long(m, r, d1_s);
    push_long(m, r, d0_s);

    d0w = rd16(m, r->a[7] + 0x20u);                                /* 0x096ED8 move.w $20(a7),d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l,a1 */
    d1w = rd16(m, a1 + 0x480u) >> 1;                               /* 0x096EE2..0x096EE6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);       /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    d0w = rd8(m, a0++);                                            /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    disp = (int16_t)rd16(m, 0x00096F0Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    r->d[0] = (uint32_t)(uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    {
        uint32_t tgt = (uint32_t)(0x00096F0C + disp);
        if (tgt == 0x00096F16u) {
            uint8_t idx = (uint8_t)(rd8(m, r->a[0]) & 0x7Fu);      /* 0x096F16..0x096F1A */
            uint32_t tbl = a5 + 0x7622u;                           /* 0x096F1E lea.l $7622(a5),a2 */
            uint8_t d2b = rd8(m, tbl + idx);                       /* 0x096F22 move.b (a2,d0.w),d2 */
            if (d2b != 0u) {                                       /* 0x096F26 beq.b $96f4c */
                wr8(m, tbl + idx, 0u);                             /* 0x096F28 clr.b (a2,d0.w) */
                wr16(m, a5 + 0x76A2u, 0x0486u);                    /* 0x096F2C..0x096F30 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F34 */
                wr8(m, a5 + 0x76A5u, 0u);                          /* 0x096F36 */
                push_long(m, r, 0x00096F3Eu);                      /* 0x096F3A bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
                wr16(m, a5 + 0x76A2u, 0x0382u);                    /* 0x096F3E..0x096F42 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F46 */
                push_long(m, r, 0x00096F4Cu);                      /* 0x096F48 bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
            }
            r->a[7] += 4u;                                         /* 0x096F4C rts */
        } else if (tgt == 0x00096F4Eu) {
            /* 0x096F4E (no capture reaches it yet, not counted) */
            uint16_t idx = (uint16_t)((((int16_t)rd8(m, r->a[0]) - 1) << 3));
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + rd8(m, r->a[0] + 2u)));
            uint32_t p3 = a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u;
            if (rd16(m, p3) != 0u) {
                uint32_t p2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;
                uint8_t b = rd8(m, p2);
                if (b != 0u) {
                    wr16(m, p3, 0u);
                    wr8(m, p2, 0u);
                    wr16(m, a5 + 0x76A2u, 0x058Fu);
                    wr8(m, a5 + 0x76A4u, rd8(m, r->a[0]));
                    wr8(m, a5 + 0x76A5u, rd8(m, r->a[0] + 2u));
                    wr8(m, a5 + 0x76A6u, b);
                    push_long(m, r, 0x00096F88u);
                    sKk_096C5C(m, r);
                    r->a[7] += 4u;
                }
            }
            r->a[7] += 4u;                                         /* 0x096F88 rts */
        } else if (tgt == 0x00096F8Au) {
            /* 0x096F8A (no capture reaches it yet, not counted) */
            r->a[7] += 4u;                                         /* 0x096F8A rts */
        } else {
            return -1;
        }
    }

    d1w = (uint16_t)(r->d[1] << 1);                                /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                                     /* 0x096F02 move.w d1,$480(a1) */

    /* 0x096F06 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = d0_s;
    r->d[1] = d1_s;
    r->d[2] = d2_s;
    r->a[0] = a0_s;
    r->a[1] = a1_s;
    r->a[2] = a2_s;
    r->a[3] = a3_s;
    r->a[7] = save_sp + 4u;                                        /* 0x096F0A rts */
    return 0;
}
int Kk_0134E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01353Eu: goto L_01353E;
    case 0x0135AEu: goto L_0135AE;
    case 0x0135BCu: goto L_0135BC;
    case 0x0135CAu: goto L_0135CA;
    case 0x0135D8u: goto L_0135D8;
    case 0x0135E6u: goto L_0135E6;
    case 0x0136BAu: goto L_0136BA;
    case 0x0136C4u: goto L_0136C4;
    case 0x0136CEu: goto L_0136CE;
    case 0x0136D8u: goto L_0136D8;
    case 0x01353Cu: goto L_01353C;
    case 0x0135ACu: goto L_0135AC;
    case 0x013694u: goto L_013694;
    default: goto L_0134E0;
    }
L_0134E0:
    wr16(m, a2 + 0x5Au, 0x0058u);                                      /* 0x0134E0 move.w #$58, $5a(a2) */
    push_long(m, r, 0x0134EAu);                                        /* 0x0134E6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x0134EA bclr.b #$7, $0(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x0134F0 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0134F6 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x0134FC clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x013500 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x013504 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x013508 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01350C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x013510 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x013514 clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x013518 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01351E move.w $20(a2), $1e(a2) */
L_013524:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_013532;                      /* 0x013524..0x013528 tst.w $5e(a2) ; beq.b $13532 */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01352A..0x01352E clr.w $5e(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_013532:
    wr16(m, a2 + 0x66u, 0xFFFFu);                                      /* 0x013532 move.w #$ffff, $66(a2) */
    push_long(m, r, 0x01353Cu);                                        /* 0x013538 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01353C:
    goto L_013524;                                                     /* 0x01353C bra.b $13524 */
L_01353E:
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x01353E move.w #$57, $5a(a2) */
    push_long(m, r, 0x013548u);                                        /* 0x013544 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x013548 addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x01354C move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFF000u);                                  /* 0x013554 move.l #$fffff000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x20000u);                                     /* 0x01355C move.l #$20000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x013564 move.l #$ffffa000, $40(a2) */
    wr16(m, a2 + 0x62u, 0x0014u);                                      /* 0x01356C move.w #$14, $62(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x013572 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x013578 clr.w $5c(a2) */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));         /* 0x01357C bset.b #$0, $c(a2) */
    r->d[0] = rd32(m, a2 + 0x04u);                                     /* 0x013582 move.l $4(a2), d0 */
    r->d[0] -= rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                   /* 0x013586 sub.l ([$6c, a2], $4), d0 */
    if ((int32_t)r->d[0] >= 0) goto L_01359E;                          /* 0x01358E bpl.b $1359e */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x013590 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x013594 neg.l $38(a2) */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & 0xFEu));         /* 0x013598 bclr.b #$0, $c(a2) */
L_01359E:
    if ((int16_t)rd16(m, a2 + 0x08u) > 0) goto L_0135A8;               /* 0x01359E..0x0135A2 tst.w $8(a2) ; bgt.b $135a8 */
    r->pc = 0x005A74u; return 0;                                       /* 0x0135A4 jmp $5a74.w */
L_0135A8:
    push_long(m, r, 0x0135ACu);                                        /* 0x0135A8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0135AC:
    goto L_01359E;                                                     /* 0x0135AC bra.b $1359e */
L_0135AE:
    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x0135AE move.w #$59, $5a(a2) */
    r->d[7] = 0x10000u;                                                /* 0x0135B4..0x0135BA move.l #$10000, d7 ; bra.b $135f2 */
    goto L_0135F2;
L_0135BC:
    wr16(m, a2 + 0x5Au, 0x005Au);                                      /* 0x0135BC move.w #$5a, $5a(a2) */
    r->d[7] = 0x14000u;                                                /* 0x0135C2..0x0135C8 move.l #$14000, d7 ; bra.b $135f2 */
    goto L_0135F2;
L_0135CA:
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x0135CA move.w #$5b, $5a(a2) */
    r->d[7] = 0x18000u;                                                /* 0x0135D0..0x0135D6 move.l #$18000, d7 ; bra.b $135f2 */
    goto L_0135F2;
L_0135D8:
    wr16(m, a2 + 0x5Au, 0x005Cu);                                      /* 0x0135D8 move.w #$5c, $5a(a2) */
    r->d[7] = 0x1C000u;                                                /* 0x0135DE..0x0135E4 move.l #$1c000, d7 ; bra.b $135f2 */
    goto L_0135F2;
L_0135E6:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x0135E6 move.w #$5d, $5a(a2) */
    r->d[7] = 0x20000u;                                                /* 0x0135EC move.l #$20000, d7 */
L_0135F2:
    push_long(m, r, 0x0135F6u);                                        /* 0x0135F2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x07u, 0x013604u) < 0) return -1;             /* 0x0135F6..0x013604 jsr $7c16.l, sound 0x07 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x013608 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01360C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x013610 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x013614 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x013618 move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01361E clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x013622 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x013626 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01362C clr.w $54(a2) */
    push_long(m, r, 0x013634u);                                        /* 0x013630 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_013634:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_013696;                      /* 0x013634..0x013638 tst.w $5e(a2) ; bne.b $13696 */
    if (rd16(m, a2 + 0x34u) != 0u) goto L_01367E;                      /* 0x01363A..0x01363E tst.w $34(a2) ; bne.b $1367e */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_013690;               /* 0x013640..0x013646 cmpi.b #$1, $6(a4) ; bne.b $13690 */
    wr32(m, a2 + 0x34u, r->d[7]);                                      /* 0x013648 move.l d7, $34(a2) */
    if (play_sound(m, r, 0x08u, 0x01365Au) < 0) return -1;             /* 0x01364C..0x01365A jsr $7c16.l, sound 0x08 */
    if (play_sound(m, r, 0x8Du, 0x01366Cu) < 0) return -1;             /* 0x01365E..0x01366C jsr $7c16.l, sound 0x8D */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_013690;             /* 0x013670..0x013676 btst.b #$0, $c(a2) ; beq.b $13690 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x013678..0x01367C neg.l $34(a2) ; bra.b $13690 */
    goto L_013690;
L_01367E:
    if (rd16(m, a2 + 0x34u) == 0u) goto L_013690;                      /* 0x01367E..0x013682 tst.w $34(a2) ; beq.b $13690 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_013690;               /* 0x013684..0x01368A cmpi.b #$2, $6(a4) ; bne.b $13690 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01368C clr.l $34(a2) */
L_013690:
    push_long(m, r, 0x013694u);                                        /* 0x013690 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_013694:
    goto L_013634;                                                     /* 0x013694 bra.b $13634 */
L_013696:
    push_word(m, r, 0x008Du);                                          /* 0x013696 move.w #$8d, -(a7) */
    push_long(m, r, 0x0136A0u);                                        /* 0x01369A jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x0136A0 addq.l #$2, a7 */
    push_word(m, r, 0x017Du);                                          /* 0x0136A2 move.w #$17d, -(a7) */
    push_long(m, r, 0x0136ACu);                                        /* 0x0136A6 jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x0136AC addq.l #$2, a7 */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0136AE clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0136B2..0x0136B6 clr.w $5e(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_0136BA:
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x0136BA move.w #$5e, $5a(a2) */
    r->d[7] = 0x1u;                                                    /* 0x0136C0..0x0136C2 moveq #$1, d7 ; bra.b $136ea */
    r->pc = 0x0136EAu; return 0;
L_0136C4:
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x0136C4 move.w #$5f, $5a(a2) */
    r->d[7] = 0x2u;                                                    /* 0x0136CA..0x0136CC moveq #$2, d7 ; bra.b $136ea */
    r->pc = 0x0136EAu; return 0;
L_0136CE:
    wr16(m, a2 + 0x5Au, 0x0060u);                                      /* 0x0136CE move.w #$60, $5a(a2) */
    r->d[7] = 0x3u;                                                    /* 0x0136D4..0x0136D6 moveq #$3, d7 ; bra.b $136ea */
    r->pc = 0x0136EAu; return 0;
L_0136D8:
    wr16(m, a2 + 0x5Au, 0x0061u);                                      /* 0x0136D8 move.w #$61, $5a(a2) */
    r->d[7] = 0x4u;                                                    /* 0x0136DE..0x0136E0 moveq #$4, d7 ; bra.b $136ea */
    r->pc = 0x0136EAu; return 0;
}
