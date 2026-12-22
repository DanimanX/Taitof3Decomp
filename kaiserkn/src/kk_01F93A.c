/* ROM 0x01F93A, 0x01F96C, 0x01F99E, 0x01F9D0, 0x01FA02, 0x01FACE, 0x01FB00, 0x01FB32, 0x01FB64, 0x01FB96, 0x01FBF6, 0x01FBFA,
 * 0x01FBFE, 0x01FC12, 0x01FC2A, 0x01FC3E: moves 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42 of the fighter
 * move table 0x01F236. */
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

int Kk_01F93A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01F96Cu: goto L_01F96C;
    case 0x01F99Eu: goto L_01F99E;
    case 0x01F9D0u: goto L_01F9D0;
    case 0x01FA02u: goto L_01FA02;
    case 0x01FACEu: goto L_01FACE;
    case 0x01FB00u: goto L_01FB00;
    case 0x01FB32u: goto L_01FB32;
    case 0x01FB64u: goto L_01FB64;
    case 0x01FB96u: goto L_01FB96;
    case 0x01FBF6u: goto L_01FBF6;
    case 0x01FBFAu: goto L_01FBFA;
    case 0x01FBFEu: goto L_01FBFE;
    case 0x01FC12u: goto L_01FC12;
    case 0x01FC2Au: goto L_01FC2A;
    case 0x01FC3Eu: goto L_01FC3E;
    case 0x01FACCu: goto L_01FACC;
    default: goto L_01F93A;
    }
L_01F93A:
    push_long(m, r, 0x01F93Eu);                                        /* 0x01F93A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F950;             /* 0x01F93E..0x01F944 btst.b #$5, $1(a2) ; beq.b $1f950 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F946..0x01F94C bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F950:
    if (play_sound(m, r, 0xABu, 0x01F95Eu) < 0) return -1;             /* 0x01F950..0x01F95E jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x01F962..0x01F968 move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01F96C:
    push_long(m, r, 0x01F970u);                                        /* 0x01F96C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F982;             /* 0x01F970..0x01F976 btst.b #$5, $1(a2) ; beq.b $1f982 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F978..0x01F97E bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F982:
    if (play_sound(m, r, 0xACu, 0x01F990u) < 0) return -1;             /* 0x01F982..0x01F990 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x01F994..0x01F99A move.w #$2f, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F99E:
    push_long(m, r, 0x01F9A2u);                                        /* 0x01F99E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F9B4;             /* 0x01F9A2..0x01F9A8 btst.b #$5, $1(a2) ; beq.b $1f9b4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F9AA..0x01F9B0 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F9B4:
    if (play_sound(m, r, 0xADu, 0x01F9C2u) < 0) return -1;             /* 0x01F9B4..0x01F9C2 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x01F9C6..0x01F9CC move.w #$30, $5a(a2) ; bra.w $1fa34 */
    goto L_01FA34;
L_01F9D0:
    push_long(m, r, 0x01F9D4u);                                        /* 0x01F9D0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F9E6;             /* 0x01F9D4..0x01F9DA btst.b #$5, $1(a2) ; beq.b $1f9e6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F9DC..0x01F9E2 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F9E6:
    if (play_sound(m, r, 0xAEu, 0x01F9F4u) < 0) return -1;             /* 0x01F9E6..0x01F9F4 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x01F9F8..0x01F9FE move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01FA02:
    push_long(m, r, 0x01FA06u);                                        /* 0x01FA02 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01FA18;             /* 0x01FA06..0x01FA0C btst.b #$5, $1(a2) ; beq.b $1fa18 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01FA0E..0x01FA14 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01FA18:
    if (play_sound(m, r, 0xAEu, 0x01FA26u) < 0) return -1;             /* 0x01FA18..0x01FA26 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x01FA2A..0x01FA30 move.w #$32, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01FA34:
    push_long(m, r, 0x01FA38u);                                        /* 0x01FA34 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01FA3Cu);                                        /* 0x01FA38 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0xAAu, 0x01FA4Au) < 0) return -1;             /* 0x01FA3C..0x01FA4A jsr $7c16.l, sound 0xAA */
    wr32(m, a2 + 0x34u, 0xFFF40000u);                                  /* 0x01FA4E move.l #$fff40000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x8000u);                                      /* 0x01FA56 move.l #$8000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01FA5E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01FA62 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x01FA66 move.w #$3, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01FA6C clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01FA70 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01FA76 clr.w $54(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01FA7A moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01FA8C;             /* 0x01FA7C..0x01FA82 btst.b #$0, $c(a2) ; bne.b $1fa8c */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01FA84 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01FA88 neg.l $38(a2) */
L_01FA8C:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x01FA8C addq.w #$1, d7 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01FAA2;                      /* 0x01FA8E..0x01FA92 tst.w $5e(a2) ; beq.b $1faa2 */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01FA94 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01FA98 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01FA9C movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01FAA0 jmp (a0) */
    return 0;
L_01FAA2:
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FAAE;                      /* 0x01FAA2..0x01FAA6 tst.l $34(a2) ; bne.b $1faae */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01FAA8..0x01FAAC clr.l $38(a2) ; bra.b $1fac8 */
    goto L_01FAC8;
L_01FAAE:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01FAAE move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01FAB2 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01FAC8;                        /* 0x01FAB6 bne.b $1fac8 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01FAB8 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x01FABC move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x01FABE move.w #$26, -(a7) */
    push_long(m, r, 0x01FAC6u);                                        /* 0x01FAC2 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01FAC6 addq.l #$6, a7 */
L_01FAC8:
    push_long(m, r, 0x01FACCu);                                        /* 0x01FAC8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01FACC:
    goto L_01FA8C;                                                     /* 0x01FACC bra.b $1fa8c */
L_01FACE:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F7ACu; return 0; }      /* 0x01FACE..0x01FAD0 tst.b (a2) ; bpl.w $1f7ac */
    if (play_sound(m, r, 0xABu, 0x01FAE2u) < 0) return -1;             /* 0x01FAD4..0x01FAE2 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FAF6;                      /* 0x01FAE6..0x01FAEA tst.l $34(a2) ; bne.b $1faf6 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01FAEC..0x01FAF2 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01FAF6:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x01FAF6..0x01FAFC move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01FB00:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F7DEu; return 0; }      /* 0x01FB00..0x01FB02 tst.b (a2) ; bpl.w $1f7de */
    if (play_sound(m, r, 0xACu, 0x01FB14u) < 0) return -1;             /* 0x01FB06..0x01FB14 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FB28;                      /* 0x01FB18..0x01FB1C tst.l $34(a2) ; bne.b $1fb28 */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x01FB1E..0x01FB24 move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01FB28:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01FB28..0x01FB2E move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01FB32:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F840u; return 0; }      /* 0x01FB32..0x01FB34 tst.b (a2) ; bpl.w $1f840 */
    if (play_sound(m, r, 0xADu, 0x01FB46u) < 0) return -1;             /* 0x01FB38..0x01FB46 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FB5A;                      /* 0x01FB4A..0x01FB4E tst.l $34(a2) ; bne.b $1fb5a */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x01FB50..0x01FB56 move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01FB5A:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x01FB5A..0x01FB60 move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01FB64:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F8A2u; return 0; }      /* 0x01FB64..0x01FB66 tst.b (a2) ; bpl.w $1f8a2 */
    if (play_sound(m, r, 0xAEu, 0x01FB78u) < 0) return -1;             /* 0x01FB6A..0x01FB78 jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FB8C;                      /* 0x01FB7C..0x01FB80 tst.l $34(a2) ; bne.b $1fb8c */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x01FB82..0x01FB88 move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01FB8C:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x01FB8C..0x01FB92 move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01FB96:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F8ECu; return 0; }      /* 0x01FB96..0x01FB98 tst.b (a2) ; bpl.w $1f8ec */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x520000) goto L_01FBCA;        /* 0x01FB9C..0x01FBA4 cmpi.l #$520000, $8(a2) ; blt.b $1fbca */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_01FBCA;             /* 0x01FBA6..0x01FBAC btst.b #$1, $3(a2) ; bne.b $1fbca */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x01FBAE move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01FBCA;                        /* 0x01FBB2..0x01FBB6 btst.b #$0, d0 ; bne.b $1fbca */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01FBB8 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01FBBC not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01FBBE andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x01FCAAu; return 0; }      /* 0x01FBC2..0x01FBC6 btst.b #$1, d0 ; bne.w $1fcaa */
L_01FBCA:
    if (play_sound(m, r, 0xAEu, 0x01FBD8u) < 0) return -1;             /* 0x01FBCA..0x01FBD8 jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FBEC;                      /* 0x01FBDC..0x01FBE0 tst.l $34(a2) ; bne.b $1fbec */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01FBE2..0x01FBE8 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01FBEC:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x01FBEC..0x01FBF2 move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01FBF6:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01FBF6 jmp $5fa4.w */
L_01FBFA:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01FBFA jmp $5fa4.w */
L_01FBFE:
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x01FBFE move.w #$10, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01FC04 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01FC08..0x01FC0E move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01FC12:
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x01FC12 move.w #$11, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0x1FC52u);                                     /* 0x01FC18 move.l #$1fc52, $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01FC20..0x01FC26 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01FC2A:
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x01FC2A move.w #$12, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01FC30 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01FC34..0x01FC3A move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01FC3E:
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x01FC3E move.w #$13, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01FC44 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01FC48..0x01FC4E move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
