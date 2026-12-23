/* ROM 0x084BEC: handlers of the object A2 (A2+0x10): 0x084BF2 waits and draws the picture, 0x084C24 clears the palettes, 0x084C70 starts the curtain */
#include "kk_auto.h"



int Kk_084BEC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00084BECu: goto L_084BEC;
    case 0x00084BF2u: goto L_084BF2;
    case 0x00084C24u: goto L_084C24;
    case 0x00084C70u: goto L_084C70;
    case 0x00084C78u: goto L_084C78;
    case 0x00084C86u: goto L_084C86;
    case 0x00084D3Eu: goto L_084D3E;
    case 0x00084D6Au: goto L_084D6A;
    case 0x00084D8Cu: goto L_084D8C;
    case 0x00084DBEu: goto L_084DBE;
    default: return -1;
    }

L_084BEC:
    r->pc = rd32(m, r->a[2] + 0x10u);                                  /* 0x084BEC jmp ([$10, a2]) */
    return 0;
L_084BF2:
    if (rd16(m, r->a[2] + 0x14u) == 0u) goto L_084C00;                 /* 0x084BF2..0x084BF6 tst.w $14(a2) ; beq.b $84c00 */
    wr16(m, r->a[2] + 0x14u, (uint16_t)(rd16(m, r->a[2] + 0x14u) - 0x0001u)); /* 0x084BF8 subq.w #$1, $14(a2) */
    { r->pc = 0x00084D3Eu; return 0; }                                 /* 0x084BFC bra.w $84d3e */
L_084C00:
    r->d[0] = 0x0E80001Fu;                                             /* 0x084C00 move.l #$e80001f, d0 */
    r->d[1] = 0x20080010u;                                             /* 0x084C06 move.l #$20080010, d1 */
    r->a[0] = 0x00084DCAu;                                             /* 0x084C0C lea.l $84dca.l, a0 */
    push_long(m, r, 0x00084C18u);                                      /* 0x084C12 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) return -1;
    wr32(m, r->a[2] + 0x10u, 0x00084C24u);                             /* 0x084C18 move.l #$84c24, $10(a2) */
    { r->pc = 0x00084D3Eu; return 0; }                                 /* 0x084C20 bra.w $84d3e */
L_084C24:
    wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) - 0x0001u)); /* 0x084C24..0x084C28 subq.w #$1, $18(a2) ; bne.w $84d3e */
    if (rd16(m, r->a[2] + 0x18u) != 0u) { r->pc = 0x00084D3Eu; return 0; }
    wr8(m, a5 + 0x75E6u, 0x00u);                                       /* 0x084C2C move.b #$0, $75e6(a5) */
    push_word(m, r, 0x005Du);                                          /* 0x084C32 move.w #$5d, -(a7) */
    push_long(m, r, 0x00084C3Au);                                      /* 0x084C36 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x084C3A addq.l #$2, a7 */
    r->a[0] = 0x0062B000u;                                             /* 0x084C3C lea.l $62b000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x084C42 adda.w -$7ef8(a5), a0 */
    r->d[0] = 0x700E700Eu;                                             /* 0x084C46 move.l #$700e700e, d0 */
    r->d[7] = 3u;                                                      /* 0x084C4C moveq #$3, d7 */
L_084C4E:
    wr32(m, r->a[0], r->d[0]);                                         /* 0x084C4E move.l d0, (a0)+ */
    r->a[0] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x084C50 dbra d7, $84c4e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_084C4E;
    r->d[0] = 0x700F700Fu;                                             /* 0x084C54 move.l #$700f700f, d0 */
    r->d[7] = set_word(r->d[7], 0x006Bu);                              /* 0x084C5A move.w #$6b, d7 */
L_084C5E:
    wr32(m, r->a[0], r->d[0]);                                         /* 0x084C5E move.l d0, (a0)+ */
    r->a[0] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x084C60 dbra d7, $84c5e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_084C5E;
    wr32(m, r->a[2] + 0x10u, 0x00084D3Eu);                             /* 0x084C64 move.l #$84d3e, $10(a2) */
    { r->pc = 0x00084D3Eu; return 0; }                                 /* 0x084C6C bra.w $84d3e */
L_084C70:
    r->d[0] = 0u;                                                      /* 0x084C70 moveq #$0, d0 */
    push_long(m, r, 0x00084C78u);                                      /* 0x084C72 jsr $5fd28.l */
    r->pc = 0x0005FD28u;
    return 0;
L_084C78:
    r->d[0] = set_word(r->d[0], 0xFF8Du);                              /* 0x084C78 move.w #$ff8d, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                         /* 0x084C7C move.b #$0, d1 */
    push_long(m, r, 0x00084C86u);                                      /* 0x084C80 jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    return 0;
L_084C86:
    wr32(m, r->a[2] + 0x10u, 0x00084C98u);                             /* 0x084C86 move.l #$84c98, $10(a2) */
    wr16(m, r->a[2] + 0x14u, 0x0014u);                                 /* 0x084C8E move.w #$14, $14(a2) */
    { r->pc = 0x00084D3Eu; return 0; }                                 /* 0x084C94 bra.w $84d3e */
L_084D3E:    /* the pictures; every step ends here. Calls stop at the callee entry */
    r->d[0] = 3u & rd16(m, r->a[2] + 0xCu);                            /* 0x084D3E..0x084D40 moveq #$3, d0 ; and.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00084DC2u + 2u * r->d[0]));  /* 0x084D44 move.w $7c(pc, d0.w*2), d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0x0150u - rd16(m, a5 - 0x7EC4u))); /* 0x084D4A..0x084D4E move.w #$150, d2 ; sub.w -$7ec4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x0100u - rd16(m, a5 - 0x7ECCu))); /* 0x084D52..0x084D56 move.w #$100, d3 ; sub.w -$7ecc(a5), d3 */
    r->d[4] = 0x0000FFFAu;                                             /* 0x084D5A move.l #$fffa, d4 */
    r->d[5] = set_word(r->d[5], 0x03F8u);                              /* 0x084D60 move.w #$3f8, d5 */
    push_long(m, r, 0x00084D6Au);                                      /* 0x084D64 jsr $3e3c.l */
    r->pc = 0x00003E3Cu;
    return 0;
L_084D6A:
    r->d[0] = set_word(r->d[0], 0x1078u);                              /* 0x084D6A move.w #$1078, d0 */
    r->d[6] = 0x3Fu & rd16(m, r->a[2] + 0xCu);                         /* 0x084D6E..0x084D70 moveq #$3f, d6 ; and.w $c(a2), d6 */
    r->d[6] >>= 1;                                                     /* 0x084D74 asr.w #$1, d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);                    /* 0x084D76 move.w d3, d7 */
    r->d[4] = 0x0000FFFBu;                                             /* 0x084D78 move.l #$fffb, d4 */
    r->d[5] = set_word(r->d[5], 0x03FAu);                              /* 0x084D7E move.w #$3fa, d5 */
L_084D82:
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[7] + r->d[6]));        /* 0x084D82..0x084D84 move.w d7, d3 ; add.w d6, d3 */
    push_long(m, r, 0x00084D8Cu);                                      /* 0x084D86 jsr $3e3c.l */
    r->pc = 0x00003E3Cu;
    return 0;
L_084D8C:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x0020u));        /* 0x084D8C addi.w #$20, d6 */
    if ((uint16_t)r->d[6] < 0x0050u) goto L_084D82;                    /* 0x084D90..0x084D94 cmpi.w #$50, d6 ; bcs.b $84d82 */
    if (rd32(m, r->a[2] + 0x10u) == 0x00084BF2u) goto L_084DC0;        /* 0x084D96..0x084D9E cmpi.l #$84bf2, $10(a2) ; beq.b $84dc0 */
    r->d[0] = 7u & rd16(m, r->a[2] + 0xCu);                            /* 0x084DA0..0x084DA2 moveq #$7, d0 ; and.w $c(a2), d0 */
    if (r->d[0] != 0u) goto L_084DC0;                                  /* 0x084DA6 bne.b $84dc0 */
    r->d[0] = 7u & rd8(m, a5 + 0x5E9Au);                               /* 0x084DA8..0x084DAA moveq #$7, d0 ; and.b $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00084E0Au + 2u * r->d[0]));  /* 0x084DAE move.w $5a(pc, d0.w*2), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_084DC0;                        /* 0x084DB4 beq.b $84dc0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x084DB6 move.w d0, -(a7) */
    push_long(m, r, 0x00084DBEu);                                      /* 0x084DB8 jsr $96d0a.l */
    r->pc = 0x00096D0Au;
    return 0;
L_084DBE:
    r->a[7] += 2u;                                                     /* 0x084DBE addq.l #$2, a7 */
L_084DC0:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x084DC0 rts */
    return 0;
}
