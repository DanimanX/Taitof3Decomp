/* ROM 0x01B598: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01B598 (move 3D), 0x01B5AC (move 3E), 0x01B5C0 (move 3F), 0x01B5D2 (move 40), 0x01B5E4 (move 41), 0x01B632 (move
 * 43), 0x01B88C (move 42); other entries 0x01B7C2. */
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

int Kk_01B598(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B5ACu: goto L_01B5AC;
    case 0x01B5C0u: goto L_01B5C0;
    case 0x01B5D2u: goto L_01B5D2;
    case 0x01B5E4u: goto L_01B5E4;
    case 0x01B632u: goto L_01B632;
    case 0x01B7C2u: goto L_01B7C2;
    case 0x01B88Cu: goto L_01B88C;
    case 0x01B718u: goto L_01B718;
    case 0x01B768u: goto L_01B768;
    case 0x01B7A2u: goto L_01B7A2;
    case 0x01B812u: goto L_01B812;
    case 0x01B8A4u: goto L_01B8A4;
    default: goto L_01B598;
    }
L_01B598:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x01B598 move.w #$5d, $5a(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01B59E moveq #$0, d6 */
    r->d[7] = 0x14u;                                                   /* 0x01B5A0 moveq #$14, d7 */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B5A2..0x01B5A8 move.w #$5, $5c(a2) ; bra.w $1b5f4 */
    goto L_01B5F4;
L_01B5AC:
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x01B5AC move.w #$5e, $5a(a2) */
    r->d[6] = 0x1u;                                                    /* 0x01B5B2 moveq #$1, d6 */
    r->d[7] = 0x1Eu;                                                   /* 0x01B5B4 moveq #$1e, d7 */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B5B6..0x01B5BC move.w #$5, $5c(a2) ; bra.w $1b5f4 */
    goto L_01B5F4;
L_01B5C0:
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x01B5C0 move.w #$5f, $5a(a2) */
    r->d[6] = 0x2u;                                                    /* 0x01B5C6 moveq #$2, d6 */
    r->d[7] = 0x28u;                                                   /* 0x01B5C8 moveq #$28, d7 */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B5CA..0x01B5D0 move.w #$5, $5c(a2) ; bra.b $1b5f4 */
    goto L_01B5F4;
L_01B5D2:
    wr16(m, a2 + 0x5Au, 0x0060u);                                      /* 0x01B5D2 move.w #$60, $5a(a2) */
    r->d[6] = 0x3u;                                                    /* 0x01B5D8 moveq #$3, d6 */
    r->d[7] = 0x32u;                                                   /* 0x01B5DA moveq #$32, d7 */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B5DC..0x01B5E2 move.w #$5, $5c(a2) ; bra.b $1b5f4 */
    goto L_01B5F4;
L_01B5E4:
    wr16(m, a2 + 0x5Au, 0x0061u);                                      /* 0x01B5E4 move.w #$61, $5a(a2) */
    r->d[6] = 0x4u;                                                    /* 0x01B5EA moveq #$4, d6 */
    r->d[7] = 0x3Cu;                                                   /* 0x01B5EC moveq #$3c, d7 */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B5EE move.w #$5, $5c(a2) */
L_01B5F4:
    push_long(m, r, 0x01B5F8u);                                        /* 0x01B5F4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01B61E;              /* 0x01B5F8..0x01B5FC cmpi.w #$40, d0 ; bgt.b $1b61e */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x5Au) != 0x000Fu) goto L_01B61E; /* 0x01B5FE..0x01B608 cmpi.w #$f, ([$6c, a2], $5a) ; bne.b $1b61e */
    if (play_sound(m, r, 0x45u, 0x01B618u) < 0) return -1;             /* 0x01B60A..0x01B618 jsr $7c16.l, sound 0x45 */
    goto L_01B64E;                                                     /* 0x01B61C bra.b $1b64e */
L_01B61E:
    if (play_sound(m, r, 0x42u, 0x01B62Cu) < 0) return -1;             /* 0x01B61E..0x01B62C jsr $7c16.l, sound 0x42 */
    goto L_01B64E;                                                     /* 0x01B630 bra.b $1b64e */
L_01B632:
    wr16(m, a2 + 0x5Au, 0x0066u);                                      /* 0x01B632 move.w #$66, $5a(a2) */
    r->d[6] = 0x5u;                                                    /* 0x01B638 moveq #$5, d6 */
    r->d[7] = 0x3Cu;                                                   /* 0x01B63A moveq #$3c, d7 */
    if (play_sound(m, r, 0xC2u, 0x01B64Au) < 0) return -1;             /* 0x01B63C..0x01B64A jsr $7c16.l, sound 0xC2 */
L_01B64E:
    push_long(m, r, 0x01B652u);                                        /* 0x01B64E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01B656u);                                        /* 0x01B652 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01B656 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01B65C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01B660 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B664 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B668 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B66C clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01B670 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01B674 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01B67A clr.w $54(a2) */
L_01B67E:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01B720;                      /* 0x01B67E..0x01B682 tst.w $5e(a2) ; bne.w $1b720 */
    if ((rd8(m, a2 + 0x02u) & 0x08u) != 0u) goto L_01B710;             /* 0x01B686..0x01B68C btst.b #$3, $2(a2) ; bne.w $1b710 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01B710;                  /* 0x01B690..0x01B694 tst.b $6(a4) ; beq.b $1b710 */
    r->a[0] = rd32(m, a2 + 0x2Cu);                                     /* 0x01B696 movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x01B69A move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x01B69E move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_01B6B2;                 /* 0x01B6A4..0x01B6AA cmpi.w #$6, $14(a2) ; beq.b $1b6b2 */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x01B6AC bset.b #$6, $1(a0) */
L_01B6B2:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x01B6B2 move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01B6B8 move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, a2 + 0x12u));                     /* 0x01B6BE move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x56u, (uint16_t)r->d[6]);                       /* 0x01B6C4 move.w d6, $56(a0) */
    wr16(m, r->a[0] + 0x14u, 0x0021u);                                 /* 0x01B6C8 move.w #$21, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x01B6CE clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x01B6D2 move.l a0, -(a7) */
    push_word(m, r, 0x0021u);                                          /* 0x01B6D4 move.w #$21, -(a7) */
    push_long(m, r, 0x01B6DCu);                                        /* 0x01B6D8 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01B6DC addq.l #$6, a7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x08u));         /* 0x01B6DE bset.b #$3, $2(a2) */
    if ((uint16_t)r->d[6] == 0x0005u) goto L_01B6FE;                   /* 0x01B6E4..0x01B6E8 cmpi.w #$5, d6 ; beq.b $1b6fe */
    if (play_sound(m, r, 0xA1u, 0x01B6F8u) < 0) return -1;             /* 0x01B6EA..0x01B6F8 jsr $7c16.l, sound 0xA1 */
    goto L_01B710;                                                     /* 0x01B6FC bra.b $1b710 */
L_01B6FE:
    if (play_sound(m, r, 0xDBu, 0x01B70Cu) < 0) return -1;             /* 0x01B6FE..0x01B70C jsr $7c16.l, sound 0xDB */
L_01B710:
    push_long(m, r, r->d[6]);                                          /* 0x01B710 movem.l d6, -(a7) */
    push_long(m, r, 0x01B718u);                                        /* 0x01B714 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B718:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01B718 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01B67E;                                                     /* 0x01B71C bra.w $1b67e */
L_01B720:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B720 clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B724 clr.w $62(a2) */
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x01B728 move.w #$62, $5a(a2) */
    if (rd16(m, r->a[5] + 0x13A4u) != 0x0004u) goto L_01B746;          /* 0x01B72E..0x01B734 cmpi.w #$4, $13a4(a5) ; bne.b $1b746 */
    push_long(m, r, 0x01B73Au);                                        /* 0x01B736 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x01B73A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01B746;                        /* 0x01B73E bne.b $1b746 */
    wr16(m, a2 + 0x5Au, 0x0065u);                                      /* 0x01B740 move.w #$65, $5a(a2) */
L_01B746:
    push_long(m, r, 0x01B74Au);                                        /* 0x01B746 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
L_01B74A:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x01B74A subq.w #$1, d7 */
    if ((uint16_t)r->d[7] == 0u) goto L_01B76E;                        /* 0x01B74C beq.b $1b76e */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) != 0x0033u) goto L_01B760; /* 0x01B74E..0x01B758 cmpi.w #$33, ([$6c, a2], $1a) ; bne.b $1b760 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x04u));                         /* 0x01B75A bset.b #$2, $0(a2) */
L_01B760:
    push_long(m, r, r->d[6]);                                          /* 0x01B760 movem.l d6, -(a7) */
    push_long(m, r, 0x01B768u);                                        /* 0x01B764 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B768:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01B768 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01B74A;                                                     /* 0x01B76C bra.b $1b74a */
L_01B76E:
    r->d[7] = set_word(r->d[7], 0x0014u);                              /* 0x01B76E move.w #$14, d7 */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0x000Fu) goto L_01B720; /* 0x01B772..0x01B77C cmpi.w #$f, ([$6c, a2], $1a) ; beq.b $1b720 */
    if (rd16(m, rd32(m, a2 + 0x6Cu) + 0x1Au) == 0x0033u) goto L_01B720; /* 0x01B77E..0x01B788 cmpi.w #$33, ([$6c, a2], $1a) ; beq.b $1b720 */
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x01B78A move.w #$63, $5a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B790 clr.w $62(a2) */
    push_long(m, r, 0x01B798u);                                        /* 0x01B794 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
L_01B798:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01B7A4;                      /* 0x01B798..0x01B79C tst.w $5e(a2) ; bne.b $1b7a4 */
    push_long(m, r, 0x01B7A2u);                                        /* 0x01B79E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B7A2:
    goto L_01B798;                                                     /* 0x01B7A2 bra.b $1b798 */
L_01B7A4:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xF7u));         /* 0x01B7A4 bclr.b #$3, $2(a2) */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) ^ 0x01u));         /* 0x01B7AA eori.b #$1, $c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B7B0 clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01B7B4 clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01B7B8..0x01B7BE move.w $bc(a2), $1c(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01B7C2:
    if (play_sound(m, r, 0xB1u, 0x01B7D0u) < 0) return -1;             /* 0x01B7C2..0x01B7D0 jsr $7c16.l, sound 0xB1 */
    wr16(m, a2 + 0x6Au, 0x00A2u);                                      /* 0x01B7D4 move.w #$a2, $6a(a2) */
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x01B7DA move.w #$52, $5a(a2) */
    push_long(m, r, 0x01B7E4u);                                        /* 0x01B7E0 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01B7E4 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B7EA clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01B7EE move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01B7F4..0x01B7F8 clr.w $54(a2) ; bra.b $1b80e */
    goto L_01B80E;
L_01B7FA:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01B814;                      /* 0x01B7FA..0x01B7FE tst.w $54(a2) ; bne.b $1b814 */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01B80E;               /* 0x01B800..0x01B804 tst.l $8(a2) ; bgt.b $1b80e */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01B806..0x01B80A clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01B80E:
    push_long(m, r, 0x01B812u);                                        /* 0x01B80E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B812:
    goto L_01B7FA;                                                     /* 0x01B812 bra.b $1b7fa */
L_01B814:
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x01B814 move.l $48(a2), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01B832;             /* 0x01B818..0x01B81E btst.b #$0, $c(a2) ; beq.b $1b832 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x01B820 move.w $4(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[5] + 0x6156u))); /* 0x01B824 sub.w $6156(a5), d1 */
    if ((int16_t)(uint16_t)r->d[1] <= 0x80) goto L_01B844;             /* 0x01B828..0x01B82C cmpi.w #$80, d1 ; ble.b $1b844 */
L_01B82E:
    r->d[0] = 0u - r->d[0];                                            /* 0x01B82E..0x01B830 neg.l d0 ; bra.b $1b844 */
    goto L_01B844;
L_01B832:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x6158u));           /* 0x01B832 move.w $6158(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0140u)); /* 0x01B836 addi.w #$140, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a2 + 0x04u))); /* 0x01B83A sub.w $4(a2), d1 */
    if ((int16_t)(uint16_t)r->d[1] <= 0x80) goto L_01B82E;             /* 0x01B83E..0x01B842 cmpi.w #$80, d1 ; ble.b $1b82e */
L_01B844:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01B844 move.l d0, $34(a2) */
    wr16(m, a2 + 0x58u, 0x0042u);                                      /* 0x01B848 move.w #$42, $58(a2) */
    wr16(m, a2 + 0x5Au, 0x0064u);                                      /* 0x01B84E move.w #$64, $5a(a2) */
    push_long(m, r, 0x01B858u);                                        /* 0x01B854 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x01B858 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01B85E bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01B864 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x01B868 move.l $4c(a2), $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x01B86E move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01B874 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01B87A move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x01B880 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01B886..0x01B88A clr.w $54(a2) ; bra.b $1b89a */
    goto L_01B89A;
L_01B88C:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01B89A;               /* 0x01B88C..0x01B890 tst.l $8(a2) ; bgt.b $1b89a */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x01B892..0x01B896 clr.l $8(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01B89A:
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                          /* 0x01B89A move.w $a2(a2), $62(a2) */
    push_long(m, r, 0x01B8A4u);                                        /* 0x01B8A0 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B8A4:
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                          /* 0x01B8A4..0x01B8AA move.w $62(a2), $a2(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
}
