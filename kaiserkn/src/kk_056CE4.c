/* ROM 0x056CE4: scrolling text writer at A5+0x670E for the regions other than Japan. D0.w < 0: start message D0.b; else type one more character
 * at 0x61C442 (fade slots 0x05C496); D0.w = 0xFFFF at the end. After 6 lines it clears the text page with the curtain 0x05C360, yielding
 * (jsr $A86) until the curtain ends: a caller must test r->pc == 0xA86, and the task resumes at 0x056E28 */
#include "kk_auto.h"

/* ROM 0x05C3F8: dispatch the curtain animation according to the ROM region. */
/* ROM 0x05C360: update the international curtain and report its completion. */
static int update_curtain(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05C3F8, 0x05C400 */
    const int japanese = rd16(m, 0x1FFFFEu) == 1u;
    const uint32_t curtain = r->a[5] + 0x672Au;
    const unsigned address_regs = japanese ? 4u : 3u;
    const unsigned last_row = japanese ? 10u : 5u;
    const unsigned columns = japanese ? 20u : 40u;
    const unsigned column_step = japanese ? 4u : 2u;
    const uint16_t draw_frame = japanese ? 2u : 4u;
    uint32_t tilemap = 0x61C442u;

    /* 0x05C360 / 0x05C404 */
    for (unsigned i = address_regs; i > 0; --i)
        push_long(m, r, r->a[i - 1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    /* 0x05C364, 0x05C366, 0x05C36A / 0x05C408, 0x05C40A, 0x05C40E */
    if ((int16_t)r->d[0] < 0) {
        /* 0x05C374, 0x05C378, 0x05C37C, 0x05C380, 0x05C384 /
           0x05C418, 0x05C41C, 0x05C420, 0x05C424, 0x05C428 */
        wr16(m, curtain, 0u);
        wr32(m, curtain + 4u, japanese ? 0x05C66Bu : 0x05C67Fu);
    }
    if (japanese) {
        /* 0x05C42C, 0x05C430, 0x05C432, 0x05C434 */
        uint16_t offset = (r->d[0] & 0xFFu) * 4u;
        r->d[0] = set_word(r->d[0], offset);
        tilemap = rd32(m, 0x05C3E8u + offset) + 1u;
    }
    /* 0x05C388, 0x05C38C, 0x05C38E / 0x05C438, 0x05C43C, 0x05C43E */
    int negative = (int32_t)rd32(m, curtain) < 0;
    if (!negative) {
        /* 0x05C390, 0x05C392, 0x05C396 / 0x05C440, 0x05C442, 0x05C446 */
        uint16_t frame = rd16(m, curtain);
        if (frame == draw_frame) {
            /* 0x05C39A..0x05C3BC / 0x05C44A..0x05C46A */
            uint32_t pattern = rd32(m, curtain + 4u);
            for (unsigned row = 0; row <= last_row; ++row) {
                const uint32_t first = tilemap - row * 0x80u;
                for (unsigned col = 0; col < columns; ++col)
                    wr8(m, first - col * column_step, rd8(m, pattern));
            }
            /* 0x05C3C0, 0x05C3C4, 0x05C3C6, 0x05C3C8 /
               0x05C46E, 0x05C472, 0x05C474, 0x05C476 */
            frame = 0;
            negative = rd8(m, ++pattern) == 0;
            if (!negative) {
                /* 0x05C3CC / 0x05C47A */
                wr32(m, curtain + 4u, pattern);
            }
        }
        if (negative) {
            /* 0x05C3DA, 0x05C3E0, 0x05C3E4 / 0x05C488, 0x05C48E, 0x05C492 */
            wr32(m, curtain, 0xFFFFFFFFu);
            r->d[0] = set_word(r->d[0], 0xFFFFu);
        } else {
            /* 0x05C3D0, 0x05C3D2, 0x05C3D6 / 0x05C47E, 0x05C480, 0x05C484 */
            wr16(m, curtain, frame + 1u);
            r->d[0] = set_word(r->d[0], 0u);
        }
    }

    /* 0x05C36E, 0x05C372 / 0x05C412, 0x05C416 */
    r->a[7] += (address_regs + 3u) * 4u;
    return negative;
}

int Kk_056CE4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00056E28u: goto L_056E28;
    default: break;
    }

    push_long(m, r, r->a[3]);                                          /* 0x056CE4 movem.l d1-d4/a0-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int16_t)r->d[0] < 0) goto L_056E58;                           /* 0x056CE8..0x056CEA tst.w d0 ; bmi.w $56e58 */
    goto L_056D0A;                                                     /* 0x056CEE bra.w $56d0a */
L_056CF2:
    push_long(m, r, r->d[0]);                                          /* 0x056CF2 movem.l d0, -(a7) */
    r->d[0] = 0u;                                                      /* 0x056CF6 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x1010u);                              /* 0x056CF8 move.w #$1010, d1 */
    push_long(m, r, 0x00056D00u);                                      /* 0x056CFC jsr $5c496(pc) */
    if (Kk_05C496(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056D00 movem.l (a7)+, d0 */
L_056D04:
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056D04 movem.l (a7)+, d1-d4/a0-a3 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056D08 rts  */
    return 0;
L_056D0A:
    r->a[0] = a5 + 0x670Eu;                                            /* 0x056D0A lea.l $670e(a5), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_056DF8;                  /* 0x056D0E..0x056D10 tst.l (a0) ; bmi.w $56df8 */
    r->d[0] = 0u;                                                      /* 0x056D14 moveq #$0, d0 */
    r->d[1] = 0u;                                                      /* 0x056D16 moveq #$0, d1 */
    if (rd16(m, a5 - 0x1E96u) == 0u) goto L_056D2A;                    /* 0x056D18..0x056D1C tst.w -$1e96(a5) ; beq.b $56d2a */
    if ((int16_t)rd16(m, r->a[0] + 0x4u) >= 1) goto L_056D36;          /* 0x056D1E..0x056D24 cmpi.w #$1, $4(a0) ; bge.b $56d36 */
    goto L_056DAA;                                                     /* 0x056D26 bra.w $56daa */
L_056D2A:
    if ((int16_t)rd16(m, r->a[0] + 0x4u) >= 2) goto L_056D36;          /* 0x056D2A..0x056D30 cmpi.w #$2, $4(a0) ; bge.b $56d36 */
    goto L_056DAA;                                                     /* 0x056D32 bra.w $56daa */
L_056D36:
    r->a[2] = rd32(m, r->a[0]);                                        /* 0x056D36 movea.l (a0), a2 */
    if (rd8(m, r->a[2]) == 0u) goto L_056DBC;                          /* 0x056D38..0x056D3A tst.b (a2) ; beq.w $56dbc */
    r->d[0] = 0u;                                                      /* 0x056D3E moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x056D40 move.b (a2), d0 */
    if ((uint8_t)r->d[0] != 0x25u) goto L_056D4C;                      /* 0x056D42..0x056D46 cmpi.b #$25, d0 ; bne.b $56d4c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x27u;                         /* 0x056D48 move.b #$27, d0 */
L_056D4C:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x6u));              /* 0x056D4C move.w $6(a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xFF00u)); /* 0x056D50 andi.w #$ff00, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x056D54 add.w d1, d0 */
    r->a[1] = rd32(m, r->a[0] + 0x8u);                                 /* 0x056D56 movea.l $8(a0), a1 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x056D5A move.w d0, (a1) */
    wr32(m, r->a[0] + 0x12u, rd32(m, r->a[0] + 0x12u) + 0x00000001u);  /* 0x056D5C addq.l #$1, $12(a0) */
    r->a[1] -= 2u;                                                     /* 0x056D60 subq.l #$2, a1 */
    wr32(m, r->a[0] + 0x8u, r->a[1]);                                  /* 0x056D62 move.l a1, $8(a0) */
    wr32(m, r->a[0], rd32(m, r->a[0]) + 0x00000001u);                  /* 0x056D66 addq.l #$1, (a0) */
    r->a[2] = rd32(m, r->a[0] + 0x12u);                                /* 0x056D68 movea.l $12(a0), a2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x056D6C move.b (a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x056D6E andi.w #$ff, d0 */
    wr16(m, r->a[0] + 0x4u, 0x0000u);                                  /* 0x056D72 move.w #$0, $4(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x056D78 movem.l a0, -(a7) */
    r->d[0] = 0x80008000u;                                             /* 0x056D7C move.l #$80008000, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xEu);        /* 0x056D82 move.b $e(a0), d0 */
    r->d[1] = set_word(r->d[1], 0x1010u);                              /* 0x056D86 move.w #$1010, d1 */
    r->a[0] = r->a[1];                                                 /* 0x056D8A movea.l a1, a0 */
    r->a[0] += 2u;                                                     /* 0x056D8C addq.w #$2, a0 */
    push_long(m, r, 0x00056D94u);                                      /* 0x056D8E jsr $5c496.l */
    if (Kk_05C496(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]);                                        /* 0x056D94 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    wr8(m, r->a[0] + 0xEu, (uint8_t)(rd8(m, r->a[0] + 0xEu) + 0x01u)); /* 0x056D96 addq.b #$1, $e(a0) */
    if (rd8(m, r->a[0] + 0xEu) != 0x0Au) goto L_056DAA;                /* 0x056D9A..0x056DA0 cmpi.b #$a, $e(a0) ; bne.w $56daa */
    wr8(m, r->a[0] + 0xEu, 0x00u);                                     /* 0x056DA4 move.b #$0, $e(a0) */
L_056DAA:
    wr16(m, r->a[0] + 0x4u, (uint16_t)(rd16(m, r->a[0] + 0x4u) + 0x0001u)); /* 0x056DAA addq.w #$1, $4(a0) */
    r->a[3] = rd32(m, r->a[0] + 0x12u);                                /* 0x056DAE movea.l $12(a0), a3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3]);               /* 0x056DB2 move.b (a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x056DB4 andi.w #$ff, d0 */
    goto L_056CF2;                                                     /* 0x056DB8 bra.w $56cf2 */
L_056DBC:
    wr32(m, r->a[0], rd32(m, r->a[0]) + 0x00000001u);                  /* 0x056DBC addq.l #$1, (a0) */
    r->a[1] = rd32(m, r->a[0]);                                        /* 0x056DBE movea.l (a0), a1 */
    if (rd8(m, r->a[1]) == 0u) goto L_056DF8;                          /* 0x056DC0..0x056DC2 tst.b (a1) ; beq.w $56df8 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0xCu));              /* 0x056DC6 move.w $c(a0), d0 */
    r->d[1] = 0u;                                                      /* 0x056DCA moveq #$0, d1 */
L_056DCC:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0080u)); /* 0x056DCC addi.w #$80, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x056DD0 dbra d0, $56dcc */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_056DCC;
    r->a[1] = 0x0061C442u;                                             /* 0x056DD4 movea.l #$61c442, a1 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)r->d[1];                    /* 0x056DDA suba.w d1, a1 */
    wr16(m, r->a[0] + 0xCu, (uint16_t)(rd16(m, r->a[0] + 0xCu) + 0x0001u)); /* 0x056DDC addq.w #$1, $c(a0) */
    if ((int16_t)rd16(m, r->a[0] + 0xCu) >= 6) goto L_056E06;          /* 0x056DE0..0x056DE6 cmpi.w #$6, $c(a0) ; bge.w $56e06 */
L_056DEA:
    wr32(m, r->a[0] + 0x8u, r->a[1]);                                  /* 0x056DEA move.l a1, $8(a0) */
    wr16(m, r->a[0] + 0x4u, 0x0000u);                                  /* 0x056DEE move.w #$0, $4(a0) */
    goto L_056D36;                                                     /* 0x056DF4 bra.w $56d36 */
L_056DF8:
    wr32(m, r->a[0], 0xFFFFFFFFu);                                     /* 0x056DF8 move.l #$ffffffff, (a0) */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x056DFE move.w #$ffff, d0 */
    goto L_056CF2;                                                     /* 0x056E02 bra.w $56cf2 */
L_056E06:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));     /* 0x056E06 bset.b #$6, $67c2(a5) */
    r->d[0] = set_word(r->d[0], 0x8000u);                              /* 0x056E0C move.w #$8000, d0 */
    push_long(m, r, 0x00056E16u);                                      /* 0x056E10 jsr $5c360.l */
    if (update_curtain(m, r) < 0) return -1;
L_056E16:
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x056E16 move.w #$0, d0 */
    push_long(m, r, 0x00056E20u);                                      /* 0x056E1A jsr $5c360.l */
    if (update_curtain(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x056E20 move.w #$1, -(a7) */
    push_long(m, r, 0x00056E28u);                                      /* 0x056E24 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056E28:
    r->a[7] += 2u;                                                     /* 0x056E28 addq.l #$2, a7 */
    if ((int16_t)r->d[0] >= 0) goto L_056E16;                          /* 0x056E2A..0x056E2C tst.w d0 ; bpl.b $56e16 */
    push_long(m, r, r->a[0]);                                          /* 0x056E2E movem.l a0, -(a7) */
    push_long(m, r, 0x00056E38u);                                      /* 0x056E32 jsr $25da.l */
    if (Kk_0025DA(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056E38 movem.l (a7)+, a0 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u));    /* 0x056E3C bclr.b #$6, $67c2(a5) */
    r->a[1] = 0x0061C442u;                                             /* 0x056E42 movea.l #$61c442, a1 */
    wr16(m, r->a[0] + 0xCu, 0x0000u);                                  /* 0x056E48 move.w #$0, $c(a0) */
    wr8(m, r->a[0] + 0xEu, 0x00u);                                     /* 0x056E4E move.b #$0, $e(a0) */
    goto L_056DEA;                                                     /* 0x056E54 bra.w $56dea */
L_056E58:
    wr32(m, a5 - 0x7EA8u, 0x00000000u);                                /* 0x056E58 move.l #$0, -$7ea8(a5) */
    wr32(m, a5 - 0x7EACu, 0x00000000u);                                /* 0x056E60 move.l #$0, -$7eac(a5) */
    r->a[0] = a5 + 0x670Eu;                                            /* 0x056E68 lea.l $670e(a5), a0 */
    r->a[1] = 0x00056EA8u;                                             /* 0x056E6C lea.l $56ea8(pc), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x056E70 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056E74 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056E76 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056E78 add.w d0, d0 */
    wr32(m, r->a[0], rd32(m, r->a[1] + 0x00000000u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x056E7A move.l (a1, d0.w), (a0) */
    wr32(m, r->a[0] + 0x12u, rd32(m, r->a[1] + 0x00000004u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x056E7E move.l $4(a1, d0.w), $12(a0) */
    wr16(m, r->a[0] + 0x6u, 0xD100u);                                  /* 0x056E84 move.w #$d100, $6(a0) */
    wr32(m, r->a[0] + 0x8u, 0x0061C442u);                              /* 0x056E8A move.l #$61c442, $8(a0) */
    wr16(m, r->a[0] + 0xCu, 0x0000u);                                  /* 0x056E92 move.w #$0, $c(a0) */
    wr8(m, r->a[0] + 0xEu, 0x00u);                                     /* 0x056E98 move.b #$0, $e(a0) */
    wr8(m, r->a[0] + 0x4u, 0x02u);                                     /* 0x056E9E move.b #$2, $4(a0) */
    goto L_056D04;                                                     /* 0x056EA4 bra.w $56d04 */
}
