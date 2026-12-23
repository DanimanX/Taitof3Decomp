/* ROM 0x04E4D2: 16 depth-scaled sprites thrown in bursts (0x18-byte slots at A2+4), object handler: burst timer 0x04E4D2, idle state 0x04E4A0, new slot 0x04E4E0, update 0x04E57E */
#include "kk_auto.h"

int Kk_04E4D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004E4A0u: goto L_04E4A0;
    case 0x0004E476u: goto L_04E476;
    default: goto L_04E4D2;
    }

L_04E476:
    wr16(m, r->a[2] - 0x4u, 0x0184u);                                  /* 0x04E476 move.w #$184, -$4(a2) */
    wr16(m, r->a[2], 0u);                                              /* 0x04E47C clr.w (a2) */
    wr8(m, r->a[2] + 0x2u, 0u);                                        /* 0x04E47E sf.b $2(a2) */
    wr8(m, r->a[2] + 0x3u, 0u);                                        /* 0x04E482 sf.b $3(a2) */
    r->d[7] = 0xFu;                                                    /* 0x04E486 moveq #$f, d7 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04E488 moveq #$ff, d0 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E48A lea.l $4(a2), a4 */
L_04E48E:
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E48E move.w d0, (a4) */
    r->a[4] += 0x18u;                                                  /* 0x04E490 lea.l $18(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E494 dbra d7, $4e48e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E48E;
L_04E498:
    wr32(m, r->a[2] - 0xCu, 0x0004E4A0u);                              /* 0x04E498 move.l #$4e4a0, -$c(a2) */
L_04E4A0:
    if (rd8(m, a5 + 0x5EA2u) != 0u) goto L_04E4AA;                     /* 0x04E4A0..0x04E4A4 tst.b $5ea2(a5) ; bne.b $4e4aa */
    goto L_04E57E;                                                     /* 0x04E4A6 bra.w $4e57e */
L_04E4AA:
    wr8(m, r->a[2] + 0x3u, 0x0Fu);                                     /* 0x04E4AA move.b #$f, $3(a2) */
    wr8(m, r->a[2] + 0x2u, ((rd16(m, a5 - 0x7EC4u) >= 0x0170u) ? 0xFFu : 0u)); /* 0x04E4B0..0x04E4B6 cmpi.w #$170, -$7ec4(a5) ; scc.b $2(a2) */
L_04E4BA:
    push_long(m, r, 0x0004E4BEu);                                      /* 0x04E4BA jsr $4e4e0(pc) */
    if (Kk_04E4E0(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Bu));                /* 0x04E4BE move.w $5e9b(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x04E4C2 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0003u)); /* 0x04E4C6 addq.w #$3, d0 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                               /* 0x04E4C8 move.w d0, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004E4D2u);                              /* 0x04E4CA move.l #$4e4d2, -$c(a2) */
L_04E4D2:
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04E4D2..0x04E4D4 subq.w #$1, (a2) ; bpl.w $4e57e */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04E57E;
    wr8(m, r->a[2] + 0x3u, (uint8_t)(rd8(m, r->a[2] + 0x3u) - 0x01u)); /* 0x04E4D8..0x04E4DC subq.b #$1, $3(a2) ; bpl.b $4e4ba */
    if ((int8_t)rd8(m, r->a[2] + 0x3u) >= 0) goto L_04E4BA;
    goto L_04E498;                                                     /* 0x04E4DE bra.b $4e498 */
    r->d[0] = 0xFu;                                                    /* 0x04E4E0 moveq #$f, d0 */
    r->a[0] = r->a[2] + 0x4u;                                          /* 0x04E4E2 lea.l $4(a2), a0 */
L_04E4E6:
    if ((int16_t)rd16(m, r->a[0]) < 0) goto L_04E4F4;                  /* 0x04E4E6..0x04E4E8 tst.w (a0) ; bmi.b $4e4f4 */
    r->a[0] += 0x18u;                                                  /* 0x04E4EA lea.l $18(a0), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x04E4EE dbra d0, $4e4e6 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04E4E6;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E4F2 rts  */
    return 0;
L_04E4F4:
    wr16(m, r->a[0], 0u);                                              /* 0x04E4F4 clr.w (a0) */
    wr16(m, r->a[0] + 0xEu, 0x0F42u);                                  /* 0x04E4F6 move.w #$f42, $e(a0) */
    if ((rd8(m, r->a[2] + 0x3u) & 0x2u) != 0u) goto L_04E51E;          /* 0x04E4FC..0x04E502 btst.b #$1, $3(a2) ; bne.b $4e51e */
    wr8(m, r->a[0] + 0x16u, 0u);                                       /* 0x04E504 sf.b $16(a0) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x5E9Au);          /* 0x04E508 move.b $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x001Fu)); /* 0x04E50C andi.w #$1f, d0 */
    if ((rd8(m, r->a[2] + 0x3u) & 0x1u) == 0u) goto L_04E52C;          /* 0x04E510..0x04E516 btst.b #$0, $3(a2) ; beq.b $4e52c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0060u)); /* 0x04E518 addi.w #$60, d0 */
    goto L_04E52C;                                                     /* 0x04E51C bra.b $4e52c */
L_04E51E:
    wr8(m, r->a[0] + 0x16u, 0xFFu);                                    /* 0x04E51E st.b $16(a0) */
    r->d[0] = 0u;                                                      /* 0x04E522 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x5E9Au);          /* 0x04E524 move.b $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E528 addi.w #$100, d0 */
L_04E52C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E52C addi.w #$100, d0 */
    wr16(m, r->a[0] + 0x2u, (uint16_t)r->d[0]);                        /* 0x04E530 move.w d0, $2(a0) */
    r->d[1] = 0x00010000u;                                             /* 0x04E534 move.l #$10000, d1 */
    if ((uint16_t)r->d[0] == 0u) return -1; /* zero divide exception */ /* 0x04E53A divs.w d0, d1 */ /* impossible, at least 0x100 has just been added to D0, no zero divide */
    {
        const int32_t n = (int32_t)r->d[1], q = n / (int16_t)r->d[0];
        if (q == (int16_t)q) r->d[1] = ((uint32_t)(n % (int16_t)r->d[0]) << 16) | (uint16_t)q;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04E53C neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0100u)); /* 0x04E53E addi.w #$100, d1 */
    wr8(m, r->a[0] + 0xCu, (uint8_t)r->d[1]);                          /* 0x04E542 move.b d1, $c(a0) */
    wr8(m, r->a[0] + 0xDu, (uint8_t)r->d[1]);                          /* 0x04E546 move.b d1, $d(a0) */
    wr32(m, r->a[0] + 0x8u, 0xFFFFC000u);                              /* 0x04E54A move.l #$ffffc000, $8(a0) */
    wr32(m, r->a[0] + 0x10u, 0u);                                      /* 0x04E552 clr.l $10(a0) */
    r->d[0] = set_word(r->d[0], 0xF600u);                              /* 0x04E556 move.w #$f600, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5E9Cu));                /* 0x04E55A move.w $5e9c(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x01FFu)); /* 0x04E55E andi.w #$1ff, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0080u)); /* 0x04E562 subi.w #$80, d1 */
    if (rd8(m, r->a[2] + 0x2u) != 0u) goto L_04E570;                   /* 0x04E566..0x04E56A tst.b $2(a2) ; bne.b $4e570 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04E56C neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04E56E neg.w d1 */
L_04E570:
    wr16(m, r->a[0] + 0x14u, (uint16_t)r->d[0]);                       /* 0x04E570 move.w d0, $14(a0) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E574 ext.l d1 */
    r->d[1] = (uint32_t)(r->d[1] << 8);                                /* 0x04E576 asl.l #$8, d1 */
    wr32(m, r->a[0] + 0x4u, r->d[1]);                                  /* 0x04E578 move.l d1, $4(a0) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E57C rts  */
    return 0;
L_04E57E:
    r->d[7] = 0xFu;                                                    /* 0x04E57E moveq #$f, d7 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E580 lea.l $4(a2), a4 */
L_04E584:
    if ((int16_t)rd16(m, r->a[4]) < 0) goto L_04E600;                  /* 0x04E584..0x04E586 tst.w (a4) ; bmi.w $4e600 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04E5DA;            /* 0x04E58A..0x04E590 btst.b #$0, $13a9(a5) ; bne.b $4e5da */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14u));             /* 0x04E592 move.w $14(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));             /* 0x04E596 move.w $10(a4), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1])); /* 0x04E59A sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 7));    /* 0x04E59C asr.w #$7, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x04E59E add.w d0, d1 */
    wr16(m, r->a[4] + 0x10u, (uint16_t)r->d[1]);                       /* 0x04E5A0 move.w d1, $10(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E5A4 ext.l d1 */
    wr32(m, r->a[4] + 0x4u, rd32(m, r->a[4] + 0x4u) + r->d[1]);        /* 0x04E5A6 add.l d1, $4(a4) */
    r->d[0] = set_word(r->d[0], 0x0500u);                              /* 0x04E5AA move.w #$500, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x12u));             /* 0x04E5AE move.w $12(a4), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1])); /* 0x04E5B2 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 8));    /* 0x04E5B4 asr.w #$8, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x04E5B6 add.w d0, d1 */
    wr16(m, r->a[4] + 0x12u, (uint16_t)r->d[1]);                       /* 0x04E5B8 move.w d1, $12(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E5BC ext.l d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[1]);        /* 0x04E5BE add.l d1, $8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x04E5C2 move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0033u)); /* 0x04E5C4 addi.w #$33, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x04E5C8 andi.w #$3ff, d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E5CC move.w d0, (a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));   /* 0x04E5CE lsr.w #$8, d0 */
    wr16(m, r->a[4] + 0xEu, rd16(m, 0x0004E60Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04E5D0 move.w $4e60a(pc, d0.w), $e(a4) */
    ;                                                                  /* 0x04E5D6 nop  */
    ;                                                                  /* 0x04E5D8 nop  */
L_04E5DA:
    r->d[5] = set_word(r->d[5], 0x03B2u);                              /* 0x04E5DA move.w #$3b2, d5 */
    if ((int16_t)rd16(m, r->a[4] + 0x14u) >= 0) goto L_04E5E8;         /* 0x04E5DE..0x04E5E2 tst.w $14(a4) ; bpl.b $4e5e8 */
    r->d[5] = set_word(r->d[5], 0x02B2u);                              /* 0x04E5E4 move.w #$2b2, d5 */
L_04E5E8:
    if (rd8(m, r->a[4] + 0x16u) == 0u) goto L_04E5FC;                  /* 0x04E5E8..0x04E5EC tst.b $16(a4) ; beq.b $4e5fc */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0xF0u;                         /* 0x04E5EE move.b #$f0, d5 */
    push_long(m, r, 0x0004E600u);                                      /* 0x04E5F2 pea.l $4e600.l */
    if (Kk_04E9AA(m, r) < 0) return -1;                                /* 0x04E5F8 bra.w $4e9aa */
    goto L_04E600; /* the return address pushed by pea */
L_04E5FC:
    push_long(m, r, 0x0004E600u);                                      /* 0x04E5FC jsr $4e9a4(pc) */
    if (Kk_04E9A4(m, r) < 0) return -1;
L_04E600:
    r->a[4] += 0x18u;                                                  /* 0x04E600 lea.l $18(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E604 dbra d7, $4e584 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E584;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E608 rts  */
    return 0;
}
