/* ROM 0x018F54: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x018F54 (move 25), 0x01906E (move 2D). */
#include "kk_auto.h"

int Kk_018F54(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01906Eu: goto L_01906E;
    case 0x018FCAu: goto L_018FCA;
    case 0x019008u: goto L_019008;
    case 0x01906Cu: goto L_01906C;
    case 0x0190BAu: goto L_0190BA;
    default: goto L_018F54;
    }
L_018F54:
    r->a[3] = rd32(m, a2 + 0x2Cu);                                     /* 0x018F54 movea.l $2c(a2), a3 */
    wr32(m, r->a[3] + 0x2Cu, a2);                                      /* 0x018F58 move.l a2, $2c(a3) */
    wr16(m, r->a[3] + 0x56u, 0u);                                      /* 0x018F5C clr.w $56(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x018F60 move.l a3, -(a7) */
    push_word(m, r, 0x004Au);                                          /* 0x018F62 move.w #$4a, -(a7) */
    push_long(m, r, 0x018F6Au);                                        /* 0x018F66 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x018F6A addq.l #$6, a7 */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x018F6C move.w #$c, $10(a2) */
    push_word(m, r, 0x0010u);                                          /* 0x018F72 move.w #$10, -(a7) */
    push_long(m, r, 0x018F7Au);                                        /* 0x018F76 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x018F7A addq.l #$2, a7 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x018F7C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x018F80 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x018F84 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x018F88 clr.l $40(a2) */
    if (rd16(m, a2 + 0x14u) != 0x0006u) goto L_018FA4;                 /* 0x018F8C..0x018F92 cmpi.w #$6, $14(a2) ; bne.b $18fa4 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_018FCC;             /* 0x018F94..0x018F9A btst.b #$0, $c(a2) ; beq.b $18fcc */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & 0xFEu));         /* 0x018F9C..0x018FA2 bclr.b #$0, $c(a2) ; bra.b $18fb2 */
    goto L_018FB2;
L_018FA4:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_018FCC;             /* 0x018FA4..0x018FAA btst.b #$0, $c(a2) ; bne.b $18fcc */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));         /* 0x018FAC bset.b #$0, $c(a2) */
L_018FB2:
    wr16(m, a2 + 0x5Au, 0x0009u);                                      /* 0x018FB2 move.w #$9, $5a(a2) */
    push_long(m, r, 0x018FBCu);                                        /* 0x018FB8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018FBC clr.w $62(a2) */
L_018FC0:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_018FCC;                      /* 0x018FC0..0x018FC4 tst.w $5e(a2) ; bne.b $18fcc */
    push_long(m, r, 0x018FCAu);                                        /* 0x018FC6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_018FCA:
    goto L_018FC0;                                                     /* 0x018FCA bra.b $18fc0 */
L_018FCC:
    wr16(m, a2 + 0x5Au, 0u);                                           /* 0x018FCC clr.w $5a(a2) */
    push_long(m, r, 0x018FD4u);                                        /* 0x018FD0 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018FD4 clr.w $62(a2) */
    r->d[7] = 0x0u;                                                    /* 0x018FD8 moveq #$0, d7 */
L_018FDA:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x018FDA addq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0x4) goto L_019004;               /* 0x018FDC..0x018FE0 cmpi.w #$4, d7 ; blt.b $19004 */
    r->a[3] = rd32(m, a2 + 0x2Cu);                                     /* 0x018FE2 movea.l $2c(a2), a3 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_018FFA;             /* 0x018FE6..0x018FEC btst.b #$0, $c(a2) ; beq.b $18ffa */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x04u));             /* 0x018FEE move.w $4(a3), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)rd16(m, a2 + 0x04u)) goto L_01900E; /* 0x018FF2..0x018FF6 cmp.w $4(a2), d0 ; bge.b $1900e */
    goto L_019004;                                                     /* 0x018FF8 bra.b $19004 */
L_018FFA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x04u));             /* 0x018FFA move.w $4(a3), d0 */
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a2 + 0x04u)) goto L_01900E; /* 0x018FFE..0x019002 cmp.w $4(a2), d0 ; ble.b $1900e */
L_019004:
    push_long(m, r, 0x019008u);                                        /* 0x019004 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019008:
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019008..0x01900C clr.w $62(a2) ; bra.b $18fda */
    goto L_018FDA;
L_01900E:
    push_word(m, r, 0x004Au);                                          /* 0x01900E move.w #$4a, -(a7) */
    push_long(m, r, 0x019016u);                                        /* 0x019012 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 0x2u;                                                   /* 0x019016 addq.l #$2, a7 */
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x019018 move.w #$10, $5a(a2) */
    push_long(m, r, 0x019022u);                                        /* 0x01901E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019022 clr.w $62(a2) */
    wr32(m, a2 + 0xB8u, 0x18F48u);                                     /* 0x019026 move.l #$18f48, $b8(a2) */
    r->d[7] = set_word(r->d[7], 0x00FBu);                              /* 0x01902E move.w #$fb, d7 */
L_019032:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x019032 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01903E;       /* 0x019036..0x01903A cmp.w $62(a2), d0 ; bne.b $1903e */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x01903C addq.w #$1, d7 */
L_01903E:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01903E movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x019042 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x019046 move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x019048 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01904C move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01904E move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x019052 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Du); r->a[0] += 2u;                          /* 0x019056 move.w #$d, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x01905A move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01905E or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x019062 move.w d0, (a0) */
    push_long(m, r, 0x019068u);                                        /* 0x019064 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01906Cu);                                        /* 0x019068 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01906C:
    goto L_019032;                                                     /* 0x01906C bra.b $19032 */
L_01906E:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01906E move.w #$14, $5a(a2) */
    push_long(m, r, 0x019078u);                                        /* 0x019074 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x019078 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01907C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x019080 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x019084 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019088 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01908C move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x190C4u);                                     /* 0x019092 move.l #$190c4, $b8(a2) */
    if (rd16(m, 0x1FFFFEu) == 0x0001u) goto L_0190AC;                  /* 0x01909A..0x0190A2 cmpi.w #$1, $1ffffe.l ; beq.b $190ac */
    wr32(m, a2 + 0xB8u, 0x190CAu);                                     /* 0x0190A4 move.l #$190ca, $b8(a2) */
L_0190AC:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_0190BC;                      /* 0x0190AC..0x0190B0 tst.w $5e(a2) ; bne.b $190bc */
    push_long(m, r, 0x0190B6u);                                        /* 0x0190B2 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x0190BAu);                                        /* 0x0190B6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0190BA:
    goto L_0190AC;                                                     /* 0x0190BA bra.b $190ac */
L_0190BC:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0190BC..0x0190C0 clr.w $5e(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
}
