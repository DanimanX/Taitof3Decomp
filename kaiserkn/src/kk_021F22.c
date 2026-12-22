/* ROM 0x021F22: Object spawn, motion and animation tasks. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_021F22(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002201Au: goto L_02201A;   /* other entry of this span */
    case 0x00022036u: goto L_022036;   /* other entry of this span */
    case 0x00022056u: goto L_022056;   /* other entry of this span */
    case 0x00021FA6u: goto L_021FA6;
    case 0x00021FBCu: goto L_021FBC;
    case 0x00021FC2u: goto L_021FC2;
    case 0x00021FC6u: goto L_021FC6;
    case 0x00022018u: goto L_022018;
    case 0x000220ACu: goto L_0220AC;
    case 0x000220B2u: goto L_0220B2;
    default: goto L_021F22;
    }

L_021F22:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021F22 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x021F24 movea.l $2c(a2), a3 */
    r->d[0] = set_word(r->d[0], 0x6Cu);                                /* 0x021F28 move.w #$6c, d0 */
    wr16(m, r->a[2] + 8u, 0x4Au);                                      /* 0x021F2C move.w #$4a, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x021F32 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x021F36 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021F3A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021F3E clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021F42 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x16u, 0x4E7u);                                  /* 0x021F46 move.w #$4e7, $16(a2) */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 4u)); /* 0x021F4C addq.w #$4, $12(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021F50 clr.w $e(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x20u);                                   /* 0x021F54 move.w #$20, $1c(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021F5A clr.w $62(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021F5E clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0xFFFFu);                                 /* 0x021F62 move.w #$ffff, $6a(a2) */
    r->a[4] = 0x0002353Eu;                                               /* 0x021F68 lea.l $2353e(pc), a4 */
    r->d[7] = set_word(r->d[7], 0x3Cu);                                /* 0x021F6C move.w #$3c, d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x021F70 btst.b #$0, $c(a2); 0x021F76 beq.b $21f7a */
        r->d[0] = set_word(r->d[0], (uint16_t)-(uint16_t)r->d[0]);     /* 0x021F78 neg.w d0 */
    }
    wr16(m, r->a[2] + 4u, (uint16_t)(rd16(m, r->a[2] + 4u) + r->d[0])); /* 0x021F7A add.w d0, $4(a2) */
L_021F7E:
    if ((int16_t)r->d[7] >= 0x32) {                                    /* 0x021F7E cmpi.w #$32, d7; 0x021F82 blt.b $21f8a */
        if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_021FA8;             /* 0x021F84 tst.w $1a(a3); 0x021F88 bne.b $21fa8 */
    }
    if (rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x64u) == 0u) {             /* 0x021F8A tst.w ([$6c, a3], $64); 0x021F92 bne.b $21fa2 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));         /* 0x021F94 subq.w #$1, d7 */
        if ((uint16_t)r->d[7] == 0u) goto L_021FA8;                    /* 0x021F96 beq.b $21fa8 */
        if ((uint16_t)r->d[7] == 0x1Eu) {                              /* 0x021F98 cmpi.w #$1e, d7; 0x021F9C bne.b $21fa2 */
            wr16(m, r->a[2] + 0x54u, 0u);                              /* 0x021F9E clr.w $54(a2) */
        }
    }
    push_long(m, r, 0x00021FA6u);                                        /* 0x021FA2 jsr $220b6(pc) */
    return leave(r, 0x000220B6u);
L_021FA6:
    goto L_021F7E;                                                     /* 0x021FA6 bra.b $21f7e */
L_021FA8:
    r->a[4] = 0x00023740u;                                               /* 0x021FA8 lea.l $23740(pc), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021FAC clr.w $62(a2) */
L_021FB0:
    if (rd16(m, r->a[2] + 0x62u) == 9u) goto L_021FBE;                 /* 0x021FB0 cmpi.w #$9, $62(a2); 0x021FB6 beq.b $21fbe */
    push_long(m, r, 0x00021FBCu);                                        /* 0x021FB8 jsr $220b6(pc) */
    return leave(r, 0x000220B6u);
L_021FBC:
    goto L_021FB0;                                                     /* 0x021FBC bra.b $21fb0 */
L_021FBE:
    push_long(m, r, 0x00021FC2u);                                        /* 0x021FBE jsr $2218a(pc) */
    return leave(r, 0x0002218Au);
L_021FC2:
    push_long(m, r, 0x00021FC6u);                                        /* 0x021FC2 jsr $cfe.w */
    return leave(r, 0x00000CFEu);
L_021FC6:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021FC6 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x021FC8 movea.l $2c(a2), a3 */
    wr16(m, r->a[2] + 8u, 0u);                                         /* 0x021FCC clr.w $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0x60000u);                                /* 0x021FD0 move.l #$60000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021FD8 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x021FDC clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021FE0 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021FE4 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x10u);                                   /* 0x021FE8 move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x16u, 0xBD0u);                                  /* 0x021FEE move.w #$bd0, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021FF4 clr.w $e(a2) */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 4u)); /* 0x021FF8 addq.w #$4, $12(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021FFC clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x022000 clr.w $6a(a2) */
    r->a[4] = 0x00023830u;                                               /* 0x022004 lea.l $23830(pc), a4 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x022008 btst.b #$0, $c(a2); 0x02200E beq.b $22014 */
        wr32(m, r->a[2] + 0x34u, (uint32_t)-rd32(m, r->a[2] + 0x34u)); /* 0x022010 neg.l $34(a2) */
    }
L_022014:
    push_long(m, r, 0x00022018u);                                        /* 0x022014 jsr $220b6(pc) */
    return leave(r, 0x000220B6u);
L_022018:
    goto L_022014;                                                     /* 0x022018 bra.b $22014 */
L_02201A:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x02201A movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = 0x00023916u;                                               /* 0x02201C lea.l $23916(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x60000u);                                /* 0x022020 move.l #$60000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x022028 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02202C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x022030 clr.l $40(a2) */
    goto L_022070;                                                     /* 0x022034 bra.b $22070 */
L_022036:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x022036 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = 0x0002398Eu;                                               /* 0x022038 lea.l $2398e(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x40000u);                                /* 0x02203C move.l #$40000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x022044 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x40000u);                                /* 0x022048 move.l #$40000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x022050 clr.l $40(a2) */
    goto L_022070;                                                     /* 0x022054 bra.b $22070 */
L_022056:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x022056 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = 0x00023A16u;                                               /* 0x022058 lea.l $23a16(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x02205C clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x022060 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x60000u);                                /* 0x022064 move.l #$60000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x02206C clr.l $40(a2) */
L_022070:
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x022070 movea.l $2c(a2), a3 */
    wr16(m, r->a[2] + 8u, 0u);                                         /* 0x022074 clr.w $8(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x022078 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x10u);                                   /* 0x02207C move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x16u, 0xBD0u);                                  /* 0x022082 move.w #$bd0, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x022088 clr.w $e(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x02208C clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x022090 clr.w $6a(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x022094 btst.b #$0, $c(a2); 0x02209A beq.b $220a0 */
        wr32(m, r->a[2] + 0x34u, (uint32_t)-rd32(m, r->a[2] + 0x34u)); /* 0x02209C neg.l $34(a2) */
    }
L_0220A0:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0xD0) goto L_0220AE;         /* 0x0220A0 cmpi.w #$d0, $8(a2); 0x0220A6 bge.b $220ae */
    push_long(m, r, 0x000220ACu);                                        /* 0x0220A8 jsr $220b6(pc) */
    return leave(r, 0x000220B6u);
L_0220AC:
    goto L_0220A0;                                                     /* 0x0220AC bra.b $220a0 */
L_0220AE:
    push_long(m, r, 0x000220B2u);                                        /* 0x0220AE jsr $2218a(pc) */
    return leave(r, 0x0002218Au);
L_0220B2:
    push_long(m, r, 0x000220B6u);                                        /* 0x0220B2 jsr $cfe.w */
    return leave(r, 0x00000CFEu);
    return leave(r, 0x000220B6u);
}
