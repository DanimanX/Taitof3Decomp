/* ROM 0x011380: start fighter move 0x57 (lookup script A4, SFX 0x37/0x94, orient facing from X vel, set dash velocity -0x60000 in A2+0x34, advance 0x0066DE until yield at 0x000A86). */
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

int Kk_011380(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01138Cu: goto L_01138C;
    case 0x011472u: goto L_011472;
    default: goto L_011380;
    }
L_011380:
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x011380 move.w #$57, $5a(a2) */
    r->d[0] = 0xFFFA0000u;                                             /* 0x011386 move.l #$fffa0000, d0 */
L_01138C:
    push_long(m, r, 0x011390u);                                        /* 0x01138C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x37u, 0x01139Eu) < 0) return -1;             /* 0x011390..0x01139E jsr $7c16.l, sound 0x37 */
    if (play_sound(m, r, 0x94u, 0x0113B0u) < 0) return -1;             /* 0x0113A2..0x0113B0 jsr $7c16.l, sound 0x94 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0113B4 bclr.b #$2, $3(a2) */
    if (rd32(m, a2 + 0x34u) == 0u) goto L_0113E0;                      /* 0x0113BA..0x0113BE tst.l $34(a2) ; beq.b $113e0 */
    if ((int32_t)rd32(m, a2 + 0x34u) < 0) goto L_0113D2;               /* 0x0113C0 bmi.b $113d2 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0113E0;             /* 0x0113C2..0x0113C8 btst.b #$0, $c(a2) ; beq.b $113e0 */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x0113CA..0x0113D0 eori.w #$100, $c(a2) ; bra.b $113e0 */
    goto L_0113E0;
L_0113D2:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0113E0;             /* 0x0113D2..0x0113D8 btst.b #$0, $c(a2) ; bne.b $113e0 */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x0113DA eori.w #$100, $c(a2) */
L_0113E0:
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0113E0 clr.l $3c(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0113E4 move.w #$30, $a8(a2) */
    r->d[7] = 0x1u;                                                    /* 0x0113EA moveq #$1, d7 */
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x0113EC move.l d0, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0113F0 clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0113F4 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0113F8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0113FE move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x011404 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x011408 clr.w $54(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011418;             /* 0x01140C..0x011412 btst.b #$0, $c(a2) ; bne.b $11418 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x011414 neg.l $34(a2) */
L_011418:
    if ((uint16_t)r->d[7] != 0u) goto L_01142C;                        /* 0x011418..0x01141A tst.w d7 ; bne.b $1142c */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01146E;               /* 0x01141C..0x011422 cmpi.b #$1, $6(a4) ; bne.b $1146e */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011424 clr.l $3c(a2) */
    r->d[7] = 0x1u;                                                    /* 0x011428..0x01142A moveq #$1, d7 ; bra.b $1146e */
    goto L_01146E;
L_01142C:
    if ((uint16_t)r->d[7] != 0x0002u) goto L_011448;                   /* 0x01142C..0x011430 cmpi.w #$2, d7 ; bne.b $11448 */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01146E;               /* 0x011432..0x011436 tst.l $8(a2) ; bgt.b $1146e */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x011438 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01143C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x011440..0x011444 clr.l $40(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_011448:
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01146E;               /* 0x011448..0x01144E cmpi.b #$2, $6(a4) ; bne.b $1146e */
    wr32(m, a2 + 0x38u, 0x2000u);                                      /* 0x011450 move.l #$2000, $38(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x011458 move.l #$ffffa000, $40(a2) */
    r->d[7] = 0x2u;                                                    /* 0x011460 moveq #$2, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01146E;             /* 0x011462..0x011468 btst.b #$0, $c(a2) ; bne.b $1146e */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01146A neg.l $38(a2) */
L_01146E:
    push_long(m, r, 0x011472u);                                        /* 0x01146E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_011472:
    goto L_011418;                                                     /* 0x011472 bra.b $11418 */
}
