/* ROM 0x018B9E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x018B9E (move 1B), 0x018BD0 (move 1C), 0x018C02 (move 1D), 0x018C34 (move 1E), 0x018C78 (move 1F), 0x018D64 (move
 * 20), 0x018D96 (move 21), 0x018DC8 (move 22), 0x018DFA (move 23), 0x018E3E (move 24); other entries 0x018CBC. */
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

int Kk_018B9E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018BD0u: goto L_018BD0;
    case 0x018C02u: goto L_018C02;
    case 0x018C34u: goto L_018C34;
    case 0x018C78u: goto L_018C78;
    case 0x018CBCu: goto L_018CBC;
    case 0x018D64u: goto L_018D64;
    case 0x018D96u: goto L_018D96;
    case 0x018DC8u: goto L_018DC8;
    case 0x018DFAu: goto L_018DFA;
    case 0x018E3Eu: goto L_018E3E;
    case 0x018CF6u: goto L_018CF6;
    case 0x018D56u: goto L_018D56;
    default: goto L_018B9E;
    }
L_018B9E:
    push_long(m, r, 0x018BA2u);                                        /* 0x018B9E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018BB4;             /* 0x018BA2..0x018BA8 btst.b #$5, $1(a2) ; beq.b $18bb4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018BAA..0x018BB0 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018BB4:
    if (play_sound(m, r, 0xAFu, 0x018BC2u) < 0) return -1;             /* 0x018BB4..0x018BC2 jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x018BC6..0x018BCC move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_018BD0:
    push_long(m, r, 0x018BD4u);                                        /* 0x018BD0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018BE6;             /* 0x018BD4..0x018BDA btst.b #$5, $1(a2) ; beq.b $18be6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018BDC..0x018BE2 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018BE6:
    if (play_sound(m, r, 0xB0u, 0x018BF4u) < 0) return -1;             /* 0x018BE6..0x018BF4 jsr $7c16.l, sound 0xB0 */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x018BF8..0x018BFE move.w #$2f, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_018C02:
    push_long(m, r, 0x018C06u);                                        /* 0x018C02 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018C18;             /* 0x018C06..0x018C0C btst.b #$5, $1(a2) ; beq.b $18c18 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018C0E..0x018C14 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018C18:
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x018C18 move.w #$30, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x018C1E move.w #$3, $5c(a2) */
    r->d[6] = 0x50000u;                                                /* 0x018C24 move.l #$50000, d6 */
    r->d[7] = 0xFFFFC000u;                                             /* 0x018C2A..0x018C30 move.l #$ffffc000, d7 ; bra.w $18cbc */
    goto L_018CBC;
L_018C34:
    push_long(m, r, 0x018C38u);                                        /* 0x018C34 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018C4A;             /* 0x018C38..0x018C3E btst.b #$5, $1(a2) ; beq.b $18c4a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018C40..0x018C46 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018C4A:
    if (play_sound(m, r, 0x54u, 0x018C58u) < 0) return -1;             /* 0x018C4A..0x018C58 jsr $7c16.l, sound 0x54 */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x018C5C move.w #$31, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x018C62 move.w #$3, $5c(a2) */
    r->d[6] = 0x60000u;                                                /* 0x018C68 move.l #$60000, d6 */
    r->d[7] = 0xFFFFC000u;                                             /* 0x018C6E..0x018C74 move.l #$ffffc000, d7 ; bra.w $18cbc */
    goto L_018CBC;
L_018C78:
    push_long(m, r, 0x018C7Cu);                                        /* 0x018C78 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018C8E;             /* 0x018C7C..0x018C82 btst.b #$5, $1(a2) ; beq.b $18c8e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018C84..0x018C8A bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018C8E:
    if (play_sound(m, r, 0x54u, 0x018C9Cu) < 0) return -1;             /* 0x018C8E..0x018C9C jsr $7c16.l, sound 0x54 */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x018CA0 move.w #$32, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x018CA6 move.w #$3, $5c(a2) */
    r->d[6] = 0x70000u;                                                /* 0x018CAC move.l #$70000, d6 */
    r->d[7] = 0xFFFFC000u;                                             /* 0x018CB2..0x018CB8 move.l #$ffffc000, d7 ; bra.w $18cbc */
    goto L_018CBC;
L_018CBC:
    push_long(m, r, 0x018CC0u);                                        /* 0x018CBC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x018CC0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x018CC4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x018CC8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x018CCC clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x018CD0 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x018CD6 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018CDC clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x018CE0 clr.w $54(a2) */
    push_long(m, r, 0x018CE8u);                                        /* 0x018CE4 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_018CE8:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_018CFC;                  /* 0x018CE8..0x018CEC tst.b $6(a4) ; bne.b $18cfc */
    push_long(m, r, r->d[6]);                                          /* 0x018CEE movem.l d6, -(a7) */
    push_long(m, r, 0x018CF6u);                                        /* 0x018CF2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_018CF6:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x018CF6 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_018CE8;                                                     /* 0x018CFA bra.b $18ce8 */
L_018CFC:
    if (play_sound(m, r, 0x9Bu, 0x018D0Au) < 0) return -1;             /* 0x018CFC..0x018D0A jsr $7c16.l, sound 0x9B */
    wr32(m, a2 + 0x34u, r->d[6]);                                      /* 0x018D0E move.l d6, $34(a2) */
    wr32(m, a2 + 0x38u, r->d[7]);                                      /* 0x018D12 move.l d7, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_018D26;             /* 0x018D16..0x018D1C btst.b #$0, $c(a2) ; beq.b $18d26 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x018D1E neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x018D22 neg.l $38(a2) */
L_018D26:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_018D58;                      /* 0x018D26..0x018D2A tst.w $5e(a2) ; bne.b $18d58 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018D38;                      /* 0x018D2C..0x018D30 tst.l $34(a2) ; bne.b $18d38 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x018D32..0x018D36 clr.l $38(a2) ; bra.b $18d52 */
    goto L_018D52;
L_018D38:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x018D38 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x018D3C andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_018D52;                        /* 0x018D40 bne.b $18d52 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x018D42 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x018D46 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x018D48 move.w #$26, -(a7) */
    push_long(m, r, 0x018D50u);                                        /* 0x018D4C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x018D50 addq.l #$6, a7 */
L_018D52:
    push_long(m, r, 0x018D56u);                                        /* 0x018D52 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_018D56:
    goto L_018D26;                                                     /* 0x018D56 bra.b $18d26 */
L_018D58:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x018D58 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x018D5C..0x018D60 clr.w $5e(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018D64:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018A38u; return 0; }      /* 0x018D64..0x018D66 tst.b (a2) ; bpl.w $18a38 */
    if (play_sound(m, r, 0xAFu, 0x018D78u) < 0) return -1;             /* 0x018D6A..0x018D78 jsr $7c16.l, sound 0xAF */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018D8C;                      /* 0x018D7C..0x018D80 tst.l $34(a2) ; bne.b $18d8c */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x018D82..0x018D88 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_018D8C:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x018D8C..0x018D92 move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_018D96:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018A82u; return 0; }      /* 0x018D96..0x018D98 tst.b (a2) ; bpl.w $18a82 */
    if (play_sound(m, r, 0xB0u, 0x018DAAu) < 0) return -1;             /* 0x018D9C..0x018DAA jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018DBE;                      /* 0x018DAE..0x018DB2 tst.l $34(a2) ; bne.b $18dbe */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x018DB4..0x018DBA move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_018DBE:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x018DBE..0x018DC4 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_018DC8:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018ACCu; return 0; }      /* 0x018DC8..0x018DCA tst.b (a2) ; bpl.w $18acc */
    if (play_sound(m, r, 0xB1u, 0x018DDCu) < 0) return -1;             /* 0x018DCE..0x018DDC jsr $7c16.l, sound 0xB1 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018DF0;                      /* 0x018DE0..0x018DE4 tst.l $34(a2) ; bne.b $18df0 */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x018DE6..0x018DEC move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_018DF0:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x018DF0..0x018DF6 move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_018DFA:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018B16u; return 0; }      /* 0x018DFA..0x018DFC tst.b (a2) ; bpl.w $18b16 */
    if (play_sound(m, r, 0xB2u, 0x018E0Eu) < 0) return -1;             /* 0x018E00..0x018E0E jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x54u, 0x018E20u) < 0) return -1;             /* 0x018E12..0x018E20 jsr $7c16.l, sound 0x54 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018E34;                      /* 0x018E24..0x018E28 tst.l $34(a2) ; bne.b $18e34 */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x018E2A..0x018E30 move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_018E34:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x018E34..0x018E3A move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_018E3E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018B5Au; return 0; }      /* 0x018E3E..0x018E40 tst.b (a2) ; bpl.w $18b5a */
    if (play_sound(m, r, 0x54u, 0x018E52u) < 0) return -1;             /* 0x018E44..0x018E52 jsr $7c16.l, sound 0x54 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x400000) goto L_018E84;        /* 0x018E56..0x018E5E cmpi.l #$400000, $8(a2) ; blt.b $18e84 */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_018E84;             /* 0x018E60..0x018E66 btst.b #$1, $3(a2) ; bne.b $18e84 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x018E68 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_018E84;                        /* 0x018E6C..0x018E70 btst.b #$0, d0 ; bne.b $18e84 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x018E72 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x018E76 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x018E78 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x0190D4u; return 0; }      /* 0x018E7C..0x018E80 btst.b #$1, d0 ; bne.w $190d4 */
L_018E84:
    if (play_sound(m, r, 0xB2u, 0x018E92u) < 0) return -1;             /* 0x018E84..0x018E92 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x54u, 0x018EA4u) < 0) return -1;             /* 0x018E96..0x018EA4 jsr $7c16.l, sound 0x54 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018EB8;                      /* 0x018EA8..0x018EAC tst.l $34(a2) ; bne.b $18eb8 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x018EAE..0x018EB4 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_018EB8:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x018EB8..0x018EBE move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
