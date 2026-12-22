/* ROM 0x011A8C: airborne throw and follow-up movement, segmented at helper calls. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_011A8C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x011BF6u: goto L_011BF6;   /* other entry of this span */
    case 0x011B02u: goto L_011B02;   /* other entry of this span */
    case 0x011C3Au: goto L_011C3A;   /* other entry of this span */
    case 0x011A96u: goto L_011A96;
    case 0x011AA4u: goto L_011AA4;
    case 0x011AB6u: goto L_011AB6;
    case 0x011B46u: goto L_011B46;
    case 0x011B7Au: goto L_011B7A;
    case 0x011B82u: goto L_011B82;
    case 0x011B8Cu: goto L_011B8C;
    case 0x011BB6u: goto L_011BB6;
    case 0x011BCCu: goto L_011BCC;
    case 0x011BD8u: goto L_011BD8;
    case 0x011C00u: goto L_011C00;
    case 0x011C60u: goto L_011C60;
    case 0x011CAAu: goto L_011CAA;
    default: goto L_011A8C;
    }

L_011A8C:
    wr16(m, r->a[2] + 0x5Au, 0x5Cu);                                   /* 0x011A8C move.w #$5c, $5a(a2) */
    push_long(m, r, 0x011A96u);                                        /* 0x011A92 jsr $66d0.w */
    return leave(r, 0x0066D0u);
L_011A96:
    push_long(m, r, r->d[0]);                                          /* 0x011A96 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x011A9A move.w $14(a3), d0 */
    push_long(m, r, 0x011AA4u);                                        /* 0x011A9E jsr $7c2e.l */
    return leave(r, 0x007C2Eu);
L_011AA4:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011AA4 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x011AA8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x011AAC move.w #$39, d0 */
    push_long(m, r, 0x011AB6u);                                        /* 0x011AB0 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_011AB6:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011AB6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 4u));                  /* 0x011ABA bset.b #$2, $0(a3) */
    wr8(m, r->a[2] + 2u, (uint8_t)(rd8(m, r->a[2] + 2u) | 4u));        /* 0x011AC0 bset.b #$2, $2(a2) */
    wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) & ~ 4u));      /* 0x011AC6 bclr.b #$2, $3(a2) */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));                      /* 0x011ACC move.l $4(a2), $4(a3) */
    wr16(m, r->a[2] + 8u, (uint16_t)(rd16(m, r->a[2] + 8u) + 8u));     /* 0x011AD2 addq.w #$8, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x011AD6 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x011ADA clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x011ADE clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x011AE2 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x011AE6 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x011AEA move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xAu);                                    /* 0x011AF0 move.w #$a, $10(a3) */
    wr16(m, r->a[3] + 0xCu, rd16(m, r->a[2] + 0xCu));                  /* 0x011AF6 move.w $c(a2), $c(a3) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                      /* 0x011AFC clr.w $1e(a2) */
    r->d[7] = 0u;                                                      /* 0x011B00 moveq #$0, d7 */
L_011B02:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) {                         /* 0x011B02 tst.l $8(a2); 0x011B06 bgt.b $11b12 */
        wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) & ~ 1u));  /* 0x011B08 bclr.b #$0, $3(a2) */
        return leave(r, 0x005A70u);                                    /* 0x011B0E jmp $5a70.w */
    }
    if (rd32(m, r->a[2] + 0x40u) == 0u) {                              /* 0x011B12 tst.l $40(a2); 0x011B16 bne.b $11b28 */
        if (rd8(m, r->a[4] + 6u) == 3u) {                              /* 0x011B18 cmpi.b #$3, $6(a4); 0x011B1E bne.b $11b28 */
            wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                     /* 0x011B20 move.l #$ffffc000, $40(a2) */
        }
    }
    if ((uint16_t)r->d[7] != 0u) goto L_011BB6;                        /* 0x011B28 tst.w d7; 0x011B2A bne.w $11bb6 */
    if (rd8(m, r->a[4] + 6u) != 1u) goto L_011B9A;                     /* 0x011B2E cmpi.b #$1, $6(a4); 0x011B34 bne.b $11b9a */
    r->a[0] = r->a[4];                                                 /* 0x011B36 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x011B38 movem.l a1, -(a7) */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                                /* 0x011B3C movea.l $6c(a2), a1 */
    push_long(m, r, 0x011B46u);                                        /* 0x011B40 jsr $3cf3e.l */
    return leave(r, 0x03CF3Eu);
L_011B46:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x011B46 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr16(m, r->a[3] + 0x1Au, 0x26u);                                   /* 0x011B4A move.w #$26, $1a(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 4u));                /* 0x011B50 move.w $4(a1), d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) {                       /* 0x011B54 btst.b #$0, $c(a2); 0x011B5A bne.b $11b5e */
        r->d[0] = set_word(r->d[0], (uint16_t)-(uint16_t)r->d[0]);     /* 0x011B5C neg.w d0 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 4u))); /* 0x011B5E add.w $4(a2), d0 */
    wr16(m, r->a[3] + 4u, (uint16_t)r->d[0]);                          /* 0x011B62 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));                /* 0x011B66 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[1] + 6u))); /* 0x011B6A add.w $6(a1), d0 */
    wr16(m, r->a[3] + 8u, (uint16_t)r->d[0]);                          /* 0x011B6E move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x011B72 move.w #$32, d0 */
    push_long(m, r, 0x011B7Au);                                        /* 0x011B76 jsr $7c68.w */
    return leave(r, 0x007C68u);
L_011B7A:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x011B7A move.w #$3c, d0 */
    push_long(m, r, 0x011B82u);                                        /* 0x011B7E jsr $7c6e.w */
    return leave(r, 0x007C6Eu);
L_011B82:
    push_long(m, r, r->a[3]);                                          /* 0x011B82 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x011B84 move.w $14(a3), -(a7) */
    push_long(m, r, 0x011B8Cu);                                        /* 0x011B88 jsr $c34.w */
    return leave(r, 0x000C34u);
L_011B8C:
    r->a[7] += 6u;                                                     /* 0x011B8C addq.l #$6, a7 */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));                /* 0x011B8E move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x011B94 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x011B96 st.b $3c25(a5) */
L_011B9A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011B9A move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[2] + 0x62u)) {               /* 0x011B9E cmp.w $62(a2), d0; 0x011BA2 bne.b $11ba8 */
        r->a[1] += 0xCu;                                               /* 0x011BA4 lea.l $c(a1), a1 */
    }
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[1] + 8u));                   /* 0x011BA8 move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                                /* 0x011BAE movea.l $aa(a2), a0 */
    push_long(m, r, 0x011BB6u);                                        /* 0x011BB2 jsr $75f8.w */
    return leave(r, 0x0075F8u);
L_011BB6:
    if (rd16(m, r->a[2] + 0x62u) != 0xBu) goto L_011BD0;               /* 0x011BB6 cmpi.w #$b, $62(a2); 0x011BBC bne.b $11bd0 */
    push_long(m, r, r->d[0]);                                          /* 0x011BBE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xB2u);                                /* 0x011BC2 move.w #$b2, d0 */
    push_long(m, r, 0x011BCCu);                                        /* 0x011BC6 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_011BCC:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011BCC movem.l (a7)+, d0 */
    r->a[7] += 4u;
L_011BD0:
    push_long(m, r, r->a[3]);                                          /* 0x011BD0 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x011BD8u);                                        /* 0x011BD4 jsr $66de.w */
    return leave(r, 0x0066DEu);
L_011BD8:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x011BD8 movem.l (a7)+, d6/a1/a3 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_011B02;                   /* 0x011BDC cmpi.w #$ffff, d7; 0x011BE0 bne.w $11b02 */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x011BE4 moveq #$fe, d7 */
    wr8(m, r->a[2] + 2u, (uint8_t)(rd8(m, r->a[2] + 2u) & ~ 4u));      /* 0x011BE6 bclr.b #$2, $2(a2) */
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));                /* 0x011BEC move.w $bc(a2), $1c(a2) */
    goto L_011B02;                                                     /* 0x011BF2 bra.w $11b02 */
L_011BF6:
    wr16(m, r->a[2] + 0x5Au, 0x48u);                                   /* 0x011BF6 move.w #$48, $5a(a2) */
    push_long(m, r, 0x011C00u);                                        /* 0x011BFC jsr $66d0.w */
    return leave(r, 0x0066D0u);
L_011C00:
    wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) & ~ 4u));      /* 0x011C00 bclr.b #$2, $3(a2) */
    wr16(m, r->a[2] + 8u, 0x66u);                                      /* 0x011C06 move.w #$66, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x011C0C clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x011C10 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x011C14 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x011C18 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x5Cu, 6u);                                      /* 0x011C1C move.w #$6, $5c(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x011C22 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x011C26 move.w #$b, $10(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x011C2C clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0xA2u);                                   /* 0x011C30 move.w #$a2, $6a(a2) */
    r->a[1] = 0x011CC0u;                                               /* 0x011C36 lea.l $11cc0(pc), a1 */
L_011C3A:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_011CB8;                 /* 0x011C3A tst.w $54(a2); 0x011C3E bne.b $11cb8 */
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_011CB0;            /* 0x011C40 tst.l $8(a2); 0x011C44 ble.b $11cb0 */
    if (rd16(m, r->a[2] + 0x3Cu) != 0u) goto L_011CA2;                 /* 0x011C46 tst.w $3c(a2); 0x011C4A bne.b $11ca2 */
    if (rd8(m, r->a[4] + 6u) == 0u) goto L_011C86;                     /* 0x011C4C tst.b $6(a4); 0x011C50 beq.b $11c86 */
    push_long(m, r, r->d[0]);                                          /* 0x011C52 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xB2u);                                /* 0x011C56 move.w #$b2, d0 */
    push_long(m, r, 0x011C60u);                                        /* 0x011C5A jsr $7c16.l */
    return leave(r, 0x007C16u);
L_011C60:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011C60 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr32(m, r->a[2] + 0x3Cu, 0xFFFA0000u);                             /* 0x011C64 move.l #$fffa0000, $3c(a2) */
    wr32(m, r->a[2] + 0x34u, 0xFFF40000u);                             /* 0x011C6C move.l #$fff40000, $34(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_011CA2;          /* 0x011C74 btst.b #$0, $c(a2); 0x011C7A bne.b $11ca2 */
    wr32(m, r->a[2] + 0x34u, 0xC0000u);                                /* 0x011C7C move.l #$c0000, $34(a2) */
    goto L_011CA2;                                                     /* 0x011C84 bra.b $11ca2 */
L_011C86:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011C86 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[2] + 0x62u)) {               /* 0x011C8A cmp.w $62(a2), d0; 0x011C8E bne.b $11ca2 */
        r->a[1] += 2u;                                                 /* 0x011C90 addq.w #$2, a1 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                 /* 0x011C92 move.w (a1), d0 */
        if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) {                   /* 0x011C94 btst.b #$0, $c(a2); 0x011C9A bne.b $11c9e */
            r->d[0] = set_word(r->d[0], (uint16_t)-(uint16_t)r->d[0]); /* 0x011C9C neg.w d0 */
        }
        wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) + r->d[0])); /* 0x011C9E add.w d0, $4(a2) */
    }
L_011CA2:
    push_long(m, r, r->a[1]);                                          /* 0x011CA2 movem.l a1, -(a7) */
    push_long(m, r, 0x011CAAu);                                        /* 0x011CA6 jsr $66de.w */
    return leave(r, 0x0066DEu);
L_011CAA:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x011CAA movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_011C3A;                                                     /* 0x011CAE bra.b $11c3a */
L_011CB0:
    wr16(m, r->a[2] + 0x5Cu, 0u);                                      /* 0x011CB0 clr.w $5c(a2) */
    return leave(r, 0x005A70u);                                        /* 0x011CB4 jmp $5a70.w */
L_011CB8:
    wr16(m, r->a[2] + 0x5Cu, 0u);                                      /* 0x011CB8 clr.w $5c(a2) */
    return leave(r, 0x005D4Au);                                        /* 0x011CBC jmp $5d4a.w */
}
