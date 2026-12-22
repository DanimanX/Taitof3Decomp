/* ROM 0x0195C4: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x0195C4 (move 43), 0x019662 (move 38), 0x01966E (move 39), 0x01967A (move 3A), 0x019686 (move 3B), 0x019692 (move
 * 3C); other entries 0x0195C8. */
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

int Kk_0195C4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0195C8u: goto L_0195C8;
    case 0x019662u: goto L_019662;
    case 0x01966Eu: goto L_01966E;
    case 0x01967Au: goto L_01967A;
    case 0x019686u: goto L_019686;
    case 0x019692u: goto L_019692;
    case 0x019654u: goto L_019654;
    case 0x0197D0u: goto L_0197D0;
    case 0x019876u: goto L_019876;
    default: goto L_0195C4;
    }
L_0195C4:
    push_long(m, r, 0x0195C8u);                                        /* 0x0195C4 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_0195C8:
    wr16(m, a2 + 0x5Au, 0x0058u);                                      /* 0x0195C8 move.w #$58, $5a(a2) */
    push_long(m, r, 0x0195D2u);                                        /* 0x0195CE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x54u, 0x0195E0u) < 0) return -1;             /* 0x0195D2..0x0195E0 jsr $7c16.l, sound 0x54 */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0195E4 clr.w $5e(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0195E8 clr.w $54(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0195EC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0195F0 clr.l $38(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Eu);                                      /* 0x0195F4 move.w #$e, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0195FA clr.w $62(a2) */
L_0195FE:
    if (rd32(m, a2 + 0x38u) != 0u) goto L_01962C;                      /* 0x0195FE..0x019602 tst.l $38(a2) ; bne.b $1962c */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_019636;                  /* 0x019604..0x019608 tst.b $6(a4) ; beq.b $19636 */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x01960A move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFF8000u);                                  /* 0x019612 move.l #$ffff8000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019636;             /* 0x01961A..0x019620 btst.b #$0, $c(a2) ; beq.b $19636 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019622 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x019626..0x01962A neg.l $38(a2) ; bra.b $19636 */
    goto L_019636;
L_01962C:
    if (rd32(m, a2 + 0x34u) != 0u) goto L_019636;                      /* 0x01962C..0x019630 tst.l $34(a2) ; bne.b $19636 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019632 clr.l $38(a2) */
L_019636:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_019656;                      /* 0x019636..0x01963A tst.w $5e(a2) ; bne.b $19656 */
    if (rd16(m, a2 + 0x62u) != 0x000Du) goto L_019650;                 /* 0x01963C..0x019642 cmpi.w #$d, $62(a2) ; bne.b $19650 */
    push_long(m, r, a2);                                               /* 0x019644 move.l a2, -(a7) */
    push_word(m, r, 0x004Du);                                          /* 0x019646 move.w #$4d, -(a7) */
    push_long(m, r, 0x01964Eu);                                        /* 0x01964A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01964E addq.l #$6, a7 */
L_019650:
    push_long(m, r, 0x019654u);                                        /* 0x019650 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019654:
    goto L_0195FE;                                                     /* 0x019654 bra.b $195fe */
L_019656:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x019656 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01965A..0x01965E clr.w $5e(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_019662:
    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x019662 move.w #$59, $5a(a2) */
    r->a[3] = 0x0198ACu;                                               /* 0x019668..0x01966C lea.l $198ac(pc), a3 ; bra.b $1969c ; DATA 0x0198AC-0x019919: tables of sprite numbers read through A3 (0xFFFF = go back, 0 = end) */
    goto L_01969C;
L_01966E:
    wr16(m, a2 + 0x5Au, 0x005Au);                                      /* 0x01966E move.w #$5a, $5a(a2) */
    r->a[3] = 0x0198ACu;                                               /* 0x019674..0x019678 lea.l $198ac(pc), a3 ; bra.b $1969c */
    goto L_01969C;
L_01967A:
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x01967A move.w #$5b, $5a(a2) */
    r->a[3] = 0x0198ACu;                                               /* 0x019680..0x019684 lea.l $198ac(pc), a3 ; bra.b $1969c */
    goto L_01969C;
L_019686:
    wr16(m, a2 + 0x5Au, 0x005Cu);                                      /* 0x019686 move.w #$5c, $5a(a2) */
    r->a[3] = 0x0198D0u;                                               /* 0x01968C..0x019690 lea.l $198d0(pc), a3 ; bra.b $1969c */
    goto L_01969C;
L_019692:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x019692 move.w #$5d, $5a(a2) */
    r->a[3] = 0x0198D0u;                                               /* 0x019698 lea.l $198d0(pc), a3 */
L_01969C:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01969C move.w $4(a2), d0 */
    push_long(m, r, 0x0196A6u);                                        /* 0x0196A0 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_0196B6;                         /* 0x0196A6 beq.b $196b6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x0196A8 subq.w #$1, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0196B6;                        /* 0x0196AA bne.b $196b6 */
    wr16(m, a2 + 0x5Au, (uint16_t)(rd16(m, a2 + 0x5Au) + 0x000Fu));    /* 0x0196AC addi.w #$f, $5a(a2) */
    r->a[3] = 0x0198F4u;                                               /* 0x0196B2 lea.l $198f4(pc), a3 */
L_0196B6:
    push_long(m, r, 0x0196BAu);                                        /* 0x0196B6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x55u, 0x0196C8u) < 0) return -1;             /* 0x0196BA..0x0196C8 jsr $7c16.l, sound 0x55 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0196CC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0196D0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0196D4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0196D8 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x0196DC move.w #$4, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0196E2 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0196E6 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0196EA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0196F0 clr.w $54(a2) */
    push_long(m, r, 0x0196F8u);                                        /* 0x0196F4 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[6] = 0x0u;                                                    /* 0x0196F8 moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x0196FA moveq #$0, d7 */
L_0196FC:
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01978A;                  /* 0x0196FC..0x019700 tst.b $6(a4) ; beq.w $1978a */
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_0197F8;               /* 0x019704..0x01970A cmpi.b #$2, $6(a4) ; beq.w $197f8 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_019728;                      /* 0x01970E..0x019712 tst.l $34(a2) ; bne.b $19728 */
    wr32(m, a2 + 0x34u, 0x58000u);                                     /* 0x019714 move.l #$58000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_019728;             /* 0x01971C..0x019722 btst.b #$0, $c(a2) ; beq.b $19728 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019724 neg.l $34(a2) */
L_019728:
    push_long(m, r, 0x01972Cu);                                        /* 0x019728 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x40) goto L_0197E4;             /* 0x01972C..0x019730 cmpi.w #$40, d0 ; ble.w $197e4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x019734 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x019738 andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x01973C move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x01973E lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x019740 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x019742 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x019746 andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x01974A eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_0197E4;                      /* 0x01974C..0x019750 cmpi.b #$2, d0 ; beq.w $197e4 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x019754 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x019758 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01978A;                        /* 0x01975C bne.b $1978a */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01975E move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019762 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x019764 move.w #$26, -(a7) */
    push_long(m, r, 0x01976Cu);                                        /* 0x019768 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01976C addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x009Cu);                              /* 0x01976E move.w #$9c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x019772 add.w d7, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x019774 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                    /* 0x019778 move.w d0, d0 */
    push_long(m, r, 0x019780u);                                        /* 0x01977A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x019780 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x019784 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] & 0x0001u)); /* 0x019786 andi.w #$1, d7 */
L_01978A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01978A move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_019796;       /* 0x01978E..0x019792 cmp.w $62(a2), d0 ; bne.b $19796 */
    r->a[3] += 0x0002u;                                                /* 0x019794 addq.w #$2, a3 */
L_019796:
    if ((r->d[6] & 0x01u) != 0u) goto L_0197C8;                        /* 0x019796..0x01979A btst.b #$0, d6 ; bne.b $197c8 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01979C movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x0197A0 adda.w #$a, a0 */
L_0197A4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x0197A4 move.w (a3), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_0197AC;                /* 0x0197A6 bpl.b $197ac */
    r->a[3] -= 0x0004u;                                                /* 0x0197A8..0x0197AA subq.w #$4, a3 ; bra.b $197a4 */
    goto L_0197A4;
L_0197AC:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x0197AC add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0197B0 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0197B2 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0197B6 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x0197BA move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x0197BE move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0197C2 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0197C6 move.w d0, (a0) */
L_0197C8:
    push_long(m, r, r->a[3]);                                          /* 0x0197C8 movem.l d6/a3, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0197D0u);                                        /* 0x0197CC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0197D0:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x0197D0 movem.l (a7)+, d6/a3 */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    if ((int16_t)rd16(m, a2 + 0x5Au) >= 0x68) goto L_0196FC;           /* 0x0197D4..0x0197DA cmpi.w #$68, $5a(a2) ; bge.w $196fc */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x0197DE..0x0197E0 addq.w #$1, d6 ; bra.w $196fc */
    goto L_0196FC;
L_0197E4:
    wr16(m, a2 + 0x62u, rd16(m, r->a[4]));                             /* 0x0197E4 move.w $0(a4), $62(a2) */
L_0197EA:
    r->a[4] += 0x10u;                                                  /* 0x0197EA lea.l $10(a4), a4 */
    if (rd32(m, r->a[4] + 0x0Cu) == 0u) goto L_0197EA;                 /* 0x0197EE..0x0197F2 tst.l $c(a4) ; beq.b $197ea */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0197F4 clr.w $54(a2) */
L_0197F8:
    wr32(m, a2 + 0x38u, 0xFFFF8000u);                                  /* 0x0197F8 move.l #$ffff8000, $38(a2) */
    if ((int16_t)rd16(m, a2 + 0x5Au) < 0x68) goto L_01980E;            /* 0x019800..0x019806 cmpi.w #$68, $5a(a2) ; blt.b $1980e */
    r->a[3] = 0x0198FEu;                                               /* 0x019808..0x01980C lea.l $198fe(pc), a3 ; bra.b $1981e */
    goto L_01981E;
L_01980E:
    r->a[3] = 0x0198B4u;                                               /* 0x01980E lea.l $198b4(pc), a3 */
    if ((int16_t)rd16(m, a2 + 0x5Cu) < 0x5C) goto L_01981E;            /* 0x019812..0x019818 cmpi.w #$5c, $5c(a2) ; blt.b $1981e */
    r->a[3] = 0x0198D8u;                                               /* 0x01981A lea.l $198d8(pc), a3 */
L_01981E:
    r->d[6] = 0x0u;                                                    /* 0x01981E moveq #$0, d6 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01982C;             /* 0x019820..0x019826 btst.b #$0, $c(a2) ; beq.b $1982c */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x019828 neg.l $38(a2) */
L_01982C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01987C;                      /* 0x01982C..0x019830 tst.w $5e(a2) ; bne.b $1987c */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01983C;                      /* 0x019832..0x019836 tst.l $34(a2) ; bne.b $1983c */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019838 clr.l $38(a2) */
L_01983C:
    if ((uint16_t)r->d[6] != 0u) goto L_01986E;                        /* 0x01983C..0x01983E tst.w d6 ; bne.b $1986e */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x019840 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x019844 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x019848 move.w (a3)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_01986E;                        /* 0x01984A beq.b $1986e */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01986C;                 /* 0x01984C bmi.b $1986c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01984E add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019852 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x019854 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x019858 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x01985C move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x019860 move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x019864 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x019868..0x01986A move.w d0, (a0) ; bra.b $1986e */
    goto L_01986E;
L_01986C:
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x01986C moveq #$ff, d6 */
L_01986E:
    push_long(m, r, r->a[3]);                                          /* 0x01986E movem.l d6/a3, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x019876u);                                        /* 0x019872 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019876:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x019876 movem.l (a7)+, d6/a3 */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_01982C;                                                     /* 0x01987A bra.b $1982c */
L_01987C:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01987C clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019880..0x019884 clr.w $5e(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
}
