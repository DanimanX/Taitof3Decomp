/* ROM 0x04EBD0: walking background figure (record at A2, script in A2+0xC), object handler; states 0x04EA4E init, 0x04EAA2 / 0x04EAE6 walk right / left, 0x04EB26, 0x04EB4C, 0x04EB6E, 0x04EB98, 0x04EBD0; 0x04EC56 draws it.
 * DATA 0x04EBF0-0x04EBFF: 8 animation words read by 0x04EBB0 */
#include "kk_auto.h"

/* ROM 0x04EC28: next word of the walk script A2+0xC: X limit A2+0x10 */
static int sKk_04EC28(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = rd32(m, r->a[2] + 0xCu);                                 /* 0x04EC28 movea.l $c(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x04EC2C move.w (a0)+, d0 */
    r->a[0] += 2u;
    if (r->a[0] < 0x0004EA4Eu) goto L_04EC3A;                          /* 0x04EC2E..0x04EC34 cmpa.l #$4ea4e, a0 ; bcs.b $4ec3a */
    r->a[0] = 0x0004EA3Eu;                                             /* 0x04EC36 lea.l $4ea3e(pc), a0 */
L_04EC3A:
    wr32(m, r->a[2] + 0xCu, r->a[0]);                                  /* 0x04EC3A move.l a0, $c(a2) */
    if (rd16(m, rd32(m, r->a[2] - 0x8u) + 0x4u) != 0x0DC4u) goto L_04EC4C; /* 0x04EC3E..0x04EC48 cmpi.w #$dc4, ([$fff8, a2], $4) ; bne.b $4ec4c */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04EC4A neg.w d0 */
L_04EC4C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0370u)); /* 0x04EC4C addi.w #$370, d0 */
    wr16(m, r->a[2] + 0x10u, (uint16_t)r->d[0]);                       /* 0x04EC50 move.w d0, $10(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04EC54 rts  */
    return 0;
}

int Kk_04EBD0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004EA4Eu: goto L_04EA4E;
    case 0x0004EAA2u: goto L_04EAA2;
    case 0x0004EAE6u: goto L_04EAE6;
    case 0x0004EB26u: goto L_04EB26;
    case 0x0004EB4Cu: goto L_04EB4C;
    case 0x0004EB6Eu: goto L_04EB6E;
    case 0x0004EB98u: goto L_04EB98;
    default: goto L_04EBD0;
    }

L_04EA4E:
    wr16(m, r->a[2] - 0x4u, 0x0012u);                                  /* 0x04EA4E move.w #$12, -$4(a2) */
    r->a[3] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04EA54 movea.l -$8(a2), a3 */
    wr16(m, r->a[2] + 0x4u, rd16(m, r->a[3]));                         /* 0x04EA58 move.w (a3), $4(a2) */
    wr16(m, r->a[2] + 0x6u, 0u);                                       /* 0x04EA5C clr.w $6(a2) */
    wr16(m, r->a[2] + 0x8u, rd16(m, r->a[3] + 0x2u));                  /* 0x04EA60 move.w $2(a3), $8(a2) */
    wr8(m, r->a[2] + 0xAu, rd8(m, r->a[3] + 0xBu));                    /* 0x04EA66 move.b $b(a3), $a(a2) */
    wr16(m, r->a[2], 0u);                                              /* 0x04EA6C clr.w (a2) */
    wr16(m, r->a[2] + 0x2u, 0u);                                       /* 0x04EA6E clr.w $2(a2) */
    wr8(m, r->a[2] + 0xBu, 0u);                                        /* 0x04EA72 sf.b $b(a2) */
    if (rd8(m, r->a[2] + 0xAu) != 0u) goto L_04EA8A;                   /* 0x04EA76..0x04EA7A tst.b $a(a2) ; bne.w $4ea8a */
    wr32(m, r->a[2] + 0xCu, 0x0004EA3Eu);                              /* 0x04EA7E move.l #$4ea3e, $c(a2) */
    goto L_04EAD6;                                                     /* 0x04EA86 bra.w $4ead6 */
L_04EA8A:
    wr32(m, r->a[2] + 0xCu, 0x0004EA46u);                              /* 0x04EA8A move.l #$4ea46, $c(a2) */
L_04EA92:
    wr8(m, r->a[2] + 0xAu, 0xFFu);                                     /* 0x04EA92 st.b $a(a2) */
    push_long(m, r, 0x0004EA9Au);                                      /* 0x04EA96 jsr $4ec28(pc) */
    if (sKk_04EC28(m, r) < 0) return -1;
L_04EA9A:
    wr32(m, r->a[2] - 0xCu, 0x0004EAA2u);                              /* 0x04EA9A move.l #$4eaa2, -$c(a2) */
L_04EAA2:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EAA2..0x04EAA8 btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x2u));              /* 0x04EAAC move.w $2(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01E0u)); /* 0x04EAB0..0x04EAB4 andi.w #$1e0, d0 ; bne.b $4eac8 */
    if ((uint16_t)r->d[0] != 0u) goto L_04EAC8;
    if (rd8(m, r->a[2] + 0xBu) != 0u) goto L_04EB8A;                   /* 0x04EAB6..0x04EABA tst.b $b(a2) ; bne.w $4eb8a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x04EABE move.w $4(a2), d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x10u)) goto L_04EB1A; /* 0x04EAC2..0x04EAC6 cmp.w $10(a2), d0 ; ble.b $4eb1a */
L_04EAC8:
    push_long(m, r, 0x0004EACCu);                                      /* 0x04EAC8 jsr $4ec00(pc) */
    if (Kk_04EC00(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x2u, (uint16_t)(rd16(m, r->a[2] + 0x2u) + 0x0020u)); /* 0x04EACC addi.w #$20, $2(a2) */
    goto L_04EC56;                                                     /* 0x04EAD2 bra.w $4ec56 */
L_04EAD6:
    wr8(m, r->a[2] + 0xAu, 0u);                                        /* 0x04EAD6 sf.b $a(a2) */
    push_long(m, r, 0x0004EADEu);                                      /* 0x04EADA jsr $4ec28(pc) */
    if (sKk_04EC28(m, r) < 0) return -1;
L_04EADE:
    wr32(m, r->a[2] - 0xCu, 0x0004EAE6u);                              /* 0x04EADE move.l #$4eae6, -$c(a2) */
L_04EAE6:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EAE6..0x04EAEC btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x2u));              /* 0x04EAF0 move.w $2(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01E0u)); /* 0x04EAF4..0x04EAF8 andi.w #$1e0, d0 ; bne.b $4eb0c */
    if ((uint16_t)r->d[0] != 0u) goto L_04EB0C;
    if (rd8(m, r->a[2] + 0xBu) != 0u) goto L_04EB8A;                   /* 0x04EAFA..0x04EAFE tst.b $b(a2) ; bne.w $4eb8a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x04EB02 move.w $4(a2), d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[2] + 0x10u)) goto L_04EB1A; /* 0x04EB06..0x04EB0A cmp.w $10(a2), d0 ; bge.b $4eb1a */
L_04EB0C:
    push_long(m, r, 0x0004EB10u);                                      /* 0x04EB0C jsr $4ec00(pc) */
    if (Kk_04EC00(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x2u, (uint16_t)(rd16(m, r->a[2] + 0x2u) + 0x0020u)); /* 0x04EB10 addi.w #$20, $2(a2) */
    goto L_04EC56;                                                     /* 0x04EB16 bra.w $4ec56 */
L_04EB1A:
    wr16(m, r->a[2], 0x0013u);                                         /* 0x04EB1A move.w #$13, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004EB26u);                              /* 0x04EB1E move.l #$4eb26, -$c(a2) */
L_04EB26:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EB26..0x04EB2C btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04EB30..0x04EB32 subq.w #$1, (a2) ; bpl.w $4ec56 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04EC56;
    wr8(m, r->a[2] + 0xAu, (uint8_t)~rd8(m, r->a[2] + 0xAu));          /* 0x04EB36 not.b $a(a2) */
    wr16(m, r->a[2] + 0x2u, 0x01E0u);                                  /* 0x04EB3A move.w #$1e0, $2(a2) */
    wr16(m, r->a[2], 0x0007u);                                         /* 0x04EB40 move.w #$7, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004EB4Cu);                              /* 0x04EB44 move.l #$4eb4c, -$c(a2) */
L_04EB4C:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EB4C..0x04EB52 btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04EB56..0x04EB58 subq.w #$1, (a2) ; bpl.w $4ec56 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04EC56;
    wr16(m, r->a[2] + 0x2u, 0x02E0u);                                  /* 0x04EB5C move.w #$2e0, $2(a2) */
    wr16(m, r->a[2], 0x0017u);                                         /* 0x04EB62 move.w #$17, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004EB6Eu);                              /* 0x04EB66 move.l #$4eb6e, -$c(a2) */
L_04EB6E:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EB6E..0x04EB74 btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04EB78..0x04EB7A subq.w #$1, (a2) ; bpl.w $4ec56 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04EC56;
    if (rd8(m, r->a[2] + 0xAu) == 0u) goto L_04EAD6;                   /* 0x04EB7E..0x04EB82 tst.b $a(a2) ; beq.w $4ead6 */
    goto L_04EA92;                                                     /* 0x04EB86 bra.w $4ea92 */
L_04EB8A:
    wr8(m, r->a[2] + 0xAu, (uint8_t)~rd8(m, r->a[2] + 0xAu));          /* 0x04EB8A not.b $a(a2) */
    wr16(m, r->a[2], 0u);                                              /* 0x04EB8E clr.w (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004EB98u);                              /* 0x04EB90 move.l #$4eb98, -$c(a2) */
L_04EB98:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EB98..0x04EB9E btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x04EBA2 move.w (a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x001Fu)); /* 0x04EBA4..0x04EBA8 andi.w #$1f, d0 ; bne.b $4ebae */
    if ((uint16_t)r->d[0] != 0u) goto L_04EBAE;
    wr8(m, r->a[2] + 0xAu, (uint8_t)~rd8(m, r->a[2] + 0xAu));          /* 0x04EBAA not.b $a(a2) */
L_04EBAE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));   /* 0x04EBAE lsr.w #$2, d0 */
    wr16(m, r->a[2] + 0x2u, rd16(m, 0x0004EBF0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04EBB0 move.w $4ebf0(pc, d0.w), $2(a2) */
    ;                                                                  /* 0x04EBB6 nop  */
    ;                                                                  /* 0x04EBB8 nop  */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) + 0x0001u));          /* 0x04EBBA addq.w #$1, (a2) */
    if (rd16(m, r->a[2]) < 0x0060u) goto L_04EC56;                     /* 0x04EBBC..0x04EBC0 cmpi.w #$60, (a2) ; bcs.w $4ec56 */
    wr16(m, r->a[2], 0x0017u);                                         /* 0x04EBC4 move.w #$17, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004EBD0u);                              /* 0x04EBC8 move.l #$4ebd0, -$c(a2) */
L_04EBD0:
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04EC56;            /* 0x04EBD0..0x04EBD6 btst.b #$0, $13a9(a5) ; bne.w $4ec56 */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04EBDA..0x04EBDC subq.w #$1, (a2) ; bpl.w $4ec56 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04EC56;
    wr8(m, r->a[2] + 0xBu, 0u);                                        /* 0x04EBE0 sf.b $b(a2) */
    if (rd8(m, r->a[2] + 0xAu) == 0u) goto L_04EADE;                   /* 0x04EBE4..0x04EBE8 tst.b $a(a2) ; beq.w $4eade */
    goto L_04EA9A;                                                     /* 0x04EBEC bra.w $4ea9a */
    if (rd16(m, rd32(m, r->a[2] - 0x8u) + 0x4u) == 0x0DC4u) goto L_04EC14; /* 0x04EC00..0x04EC0A cmpi.w #$dc4, ([$fff8, a2], $4) ; beq.b $4ec14 */
    r->d[0] = 0x00009000u;                                             /* 0x04EC0C move.l #$9000, d0 */
    goto L_04EC1A;                                                     /* 0x04EC12 bra.b $4ec1a */
L_04EC14:
    r->d[0] = 0x0000D000u;                                             /* 0x04EC14 move.l #$d000, d0 */
L_04EC1A:
    if (rd8(m, r->a[2] + 0xAu) == 0u) goto L_04EC22;                   /* 0x04EC1A..0x04EC1E tst.b $a(a2) ; beq.b $4ec22 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x04EC20 neg.l d0 */
L_04EC22:
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[0]);        /* 0x04EC22 add.l d0, $4(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04EC26 rts  */
    return 0;
L_04EC56:
    if (rd8(m, r->a[2] + 0xBu) != 0u) goto L_04EC66;                   /* 0x04EC56..0x04EC5A tst.b $b(a2) ; bne.b $4ec66 */
    if (rd8(m, a5 + 0x5EA2u) == 0u) goto L_04EC66;                     /* 0x04EC5C..0x04EC60 tst.b $5ea2(a5) ; beq.b $4ec66 */
    wr8(m, r->a[2] + 0xBu, 0xFFu);                                     /* 0x04EC62 st.b $b(a2) */
L_04EC66:
    r->a[3] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04EC66 movea.l -$8(a2), a3 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));              /* 0x04EC6A move.w $4(a2), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EC4u))); /* 0x04EC6E sub.w -$7ec4(a5), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04EC72 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0030u)); /* 0x04EC74 addi.w #$30, d0 */
    if ((uint16_t)r->d[0] > 0x01A0u) goto L_04ECB4;                    /* 0x04EC78..0x04EC7C cmpi.w #$1a0, d0 ; bhi.b $4ecb4 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));              /* 0x04EC7E move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x04EC82 sub.w -$7ecc(a5), d3 */
    r->d[4] = 0u;                                                      /* 0x04EC86 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3] + 0x6u));              /* 0x04EC88 move.w $6(a3), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x8u));              /* 0x04EC8C move.w $8(a3), d5 */
    if (rd8(m, r->a[2] + 0xAu) == 0u) goto L_04EC9A;                   /* 0x04EC90..0x04EC94 tst.b $a(a2) ; beq.b $4ec9a */
    r->d[5] = (uint32_t)(r->d[5] ^ 0x100u);                            /* 0x04EC96 bchg.b #$8, d5 */
L_04EC9A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x2u));              /* 0x04EC9A move.w $2(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));   /* 0x04EC9E lsr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x04ECA0 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0004EA36u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04ECA4 move.w $fd90(a16, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3] + 0x4u))); /* 0x04ECAA add.w $4(a3), d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04ECAE jmp $3e3c.l */
L_04ECB4:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04ECB4 rts  */
    return 0;
}
