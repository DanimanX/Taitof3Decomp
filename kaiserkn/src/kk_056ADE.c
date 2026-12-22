/* ROM 0x056ADE: fade in, wait, slow fade and fast fade of the sprite 0x144F (0x056A88), a task body: one step per frame; ends the task at 0x056BFC */
#include "kk_auto.h"

int Kk_056ADE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00056ADEu: goto L_056ADE;
    case 0x00056B0Eu: goto L_056B0E;
    case 0x00056B26u: goto L_056B26;
    case 0x00056B52u: goto L_056B52;
    case 0x00056B80u: goto L_056B80;
    case 0x00056BF6u: goto L_056BF6;
    default: break;
    }

L_056ADE:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) & ~0x8u));     /* 0x056ADE bclr.b #$3, $631a(a5) */
    wr32(m, a5 + 0x6320u, 0x00000000u);                                /* 0x056AE4 move.l #$0, $6320(a5) */
    r->d[4] = 0x00FF0000u;                                             /* 0x056AEC move.l #$ff0000, d4 */
L_056AF2:
    push_long(m, r, 0x00056AF6u);                                      /* 0x056AF2 jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], 0x0007u);                              /* 0x056AF6 move.w #$7, d7 */
L_056AFA:
    r->d[4] -= 0x00010000u;                                            /* 0x056AFA..0x056B00 subi.l #$10000, d4 ; beq.b $56b14 */
    if (r->d[4] == 0u) goto L_056B14;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x056B02 dbra d7, $56afa */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_056AFA;
    push_word(m, r, 0x0001u);                                          /* 0x056B06 move.w #$1, -(a7) */
    push_long(m, r, 0x00056B0Eu);                                      /* 0x056B0A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056B0E:
    r->a[7] += 2u;                                                     /* 0x056B0E addq.l #$2, a7 */
    goto L_056AF2;                                                     /* 0x056B10 bra.w $56af2 */
L_056B14:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x8u));      /* 0x056B14 bset.b #$3, $631a(a5) */
L_056B1A:
    push_long(m, r, 0x00056B1Eu);                                      /* 0x056B1A jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x056B1E move.w #$1, -(a7) */
    push_long(m, r, 0x00056B26u);                                      /* 0x056B22 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056B26:
    r->a[7] += 2u;                                                     /* 0x056B26 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) != 0u) goto L_056B36;           /* 0x056B28..0x056B2E btst.b #$6, $6316(a5) ; bne.w $56b36 */
    goto L_056B1A;                                                     /* 0x056B32 bra.w $56b1a */
L_056B36:
    r->d[0] = set_word(r->d[0], 0x0007u);                              /* 0x056B36 move.w #$7, d0 */
L_056B3A:
    r->d[4] = 0u;                                                      /* 0x056B3A moveq #$0, d4 */
    push_long(m, r, 0x00056B40u);                                      /* 0x056B3C jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) return -1;
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_056BFC;           /* 0x056B40..0x056B46 btst.b #$5, $6316(a5) ; bne.w $56bfc */
    push_word(m, r, 0x0001u);                                          /* 0x056B4A move.w #$1, -(a7) */
    push_long(m, r, 0x00056B52u);                                      /* 0x056B4E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056B52:
    r->a[7] += 2u;                                                     /* 0x056B52 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x056B54 dbra d0, $56b3a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_056B3A;
L_056B58:
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) goto L_056BFC;               /* 0x056B58..0x056B5E cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00004000u);        /* 0x056B62 addi.l #$4000, $6320(a5) */
    r->d[4] = rd32(m, a5 + 0x6320u);                                   /* 0x056B6A move.l $6320(a5), d4 */
    r->d[4] &= 0x00FE0000u;                                            /* 0x056B6E andi.l #$fe0000, d4 */
    push_long(m, r, 0x00056B78u);                                      /* 0x056B74 jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x056B78 move.w #$1, -(a7) */
    push_long(m, r, 0x00056B80u);                                      /* 0x056B7C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056B80:
    r->a[7] += 2u;                                                     /* 0x056B80 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_056BFC;           /* 0x056B82..0x056B88 btst.b #$5, $6316(a5) ; bne.w $56bfc */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_056B9A;           /* 0x056B8C..0x056B92 btst.b #$7, $6318(a5) ; bne.w $56b9a */
    goto L_056B58;                                                     /* 0x056B96 bra.w $56b58 */
L_056B9A:
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) goto L_056BFC;               /* 0x056B9A..0x056BA0 cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00008000u);        /* 0x056BA4 addi.l #$8000, $6320(a5) */
    if ((rd8(m, a5 + 0x631Au) & 0x1u) != 0u) goto L_056BBC;            /* 0x056BAC..0x056BB2 btst.b #$0, $631a(a5) ; bne.b $56bbc */
    if ((rd8(m, a5 + 0x631Au) & 0x2u) == 0u) goto L_056BD6;            /* 0x056BB4..0x056BBA btst.b #$1, $631a(a5) ; beq.b $56bd6 */
L_056BBC:
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00008000u);        /* 0x056BBC addi.l #$8000, $6320(a5) */
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) goto L_056BFC;               /* 0x056BC4..0x056BCA cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00010000u);        /* 0x056BCE addi.l #$10000, $6320(a5) */
L_056BD6:
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) goto L_056BFC;               /* 0x056BD6..0x056BDC cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
    r->d[4] = rd32(m, a5 + 0x6320u);                                   /* 0x056BE0 move.l $6320(a5), d4 */
    r->d[4] &= 0x00FE0000u;                                            /* 0x056BE4 andi.l #$fe0000, d4 */
    push_long(m, r, 0x00056BEEu);                                      /* 0x056BEA jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x056BEE move.w #$1, -(a7) */
    push_long(m, r, 0x00056BF6u);                                      /* 0x056BF2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056BF6:
    r->a[7] += 2u;                                                     /* 0x056BF6 addq.l #$2, a7 */
    goto L_056B9A;                                                     /* 0x056BF8 bra.w $56b9a */
L_056BFC:
    push_long(m, r, 0x00056C00u);                                      /* 0x056BFC jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
