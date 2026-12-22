/* ROM 0x014306: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x014306
 * (animation 0x30, sound 0xAD/0x21), 0x01434A (animation 0x31, sound 0xAE/0x18), 0x01438E (animation 0x32, sound
 * 0xAE/0x19), 0x0143D2, 0x014450 (animation 0x38/0x42, sound 0xAB), 0x014482 (animation 0x39/0x43, sound 0xAC). */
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

int Kk_014306(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01434Au: goto L_01434A;
    case 0x01438Eu: goto L_01438E;
    case 0x0143D2u: goto L_0143D2;
    case 0x014450u: goto L_014450;
    case 0x014482u: goto L_014482;
    case 0x01444Eu: goto L_01444E;
    default: goto L_014306;
    }
L_014306:
    push_long(m, r, 0x01430Au);                                        /* 0x014306 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01431C;             /* 0x01430A..0x014310 btst.b #$5, $1(a2) ; beq.b $1431c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x014312..0x014318 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_01431C:
    if (play_sound(m, r, 0xADu, 0x01432Au) < 0) return -1;             /* 0x01431C..0x01432A jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x21u, 0x01433Cu) < 0) return -1;             /* 0x01432E..0x01433C jsr $7c16.l, sound 0x21 */
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x014340..0x014346 move.w #$30, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01434A:
    push_long(m, r, 0x01434Eu);                                        /* 0x01434A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_014360;             /* 0x01434E..0x014354 btst.b #$5, $1(a2) ; beq.b $14360 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x014356..0x01435C bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_014360:
    if (play_sound(m, r, 0xAEu, 0x01436Eu) < 0) return -1;             /* 0x014360..0x01436E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x18u, 0x014380u) < 0) return -1;             /* 0x014372..0x014380 jsr $7c16.l, sound 0x18 */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x014384..0x01438A move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01438E:
    push_long(m, r, 0x014392u);                                        /* 0x01438E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0143A4;             /* 0x014392..0x014398 btst.b #$5, $1(a2) ; beq.b $143a4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01439A..0x0143A0 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_0143A4:
    if (play_sound(m, r, 0xAEu, 0x0143B2u) < 0) return -1;             /* 0x0143A4..0x0143B2 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x19u, 0x0143C4u) < 0) return -1;             /* 0x0143B6..0x0143C4 jsr $7c16.l, sound 0x19 */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x0143C8..0x0143CE move.w #$32, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_0143D2:
    push_long(m, r, 0x0143D6u);                                        /* 0x0143D2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x0143DAu);                                        /* 0x0143D6 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x0143DA move.l #$50000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFC000u);                                  /* 0x0143E2 move.l #$ffffc000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0143EA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0143EE clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0143F2 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0143F6 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0143FC clr.w $54(a2) */
    r->d[7] = 0x0u;                                                    /* 0x014400 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_014412;             /* 0x014402..0x014408 btst.b #$0, $c(a2) ; beq.b $14412 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01440A neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01440E neg.l $38(a2) */
L_014412:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x014412 addq.w #$1, d7 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_014436;                      /* 0x014414..0x014418 tst.w $5e(a2) ; beq.b $14436 */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01441A clr.w $5e(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01441E clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) == 0u) goto L_014430;                     /* 0x014422..0x014428 btst.b #$6, $0(a2) ; beq.b $14430 */
    wr16(m, a2 + 0x9Au, 0x0032u);                                      /* 0x01442A move.w #$32, $9a(a2) */
L_014430:
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x014430 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x014434 jmp (a0) */
    return 0;
L_014436:
    if (rd32(m, a2 + 0x38u) == 0u) goto L_01444A;                      /* 0x014436..0x01443A tst.l $38(a2) ; beq.b $1444a */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01444A;                  /* 0x01443C..0x014440 tst.b $6(a4) ; beq.b $1444a */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x014442 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014446 clr.l $38(a2) */
L_01444A:
    push_long(m, r, 0x01444Eu);                                        /* 0x01444A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01444E:
    goto L_014412;                                                     /* 0x01444E bra.b $14412 */
L_014450:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0140CAu; return 0; }      /* 0x014450..0x014452 tst.b (a2) ; bpl.w $140ca */
    if (play_sound(m, r, 0xABu, 0x014464u) < 0) return -1;             /* 0x014456..0x014464 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_014478;                      /* 0x014468..0x01446C tst.l $34(a2) ; bne.b $14478 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01446E..0x014474 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_014478:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x014478..0x01447E move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_014482:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x014114u; return 0; }      /* 0x014482..0x014484 tst.b (a2) ; bpl.w $14114 */
    if (play_sound(m, r, 0xACu, 0x014496u) < 0) return -1;             /* 0x014488..0x014496 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0144AA;                      /* 0x01449A..0x01449E tst.l $34(a2) ; bne.b $144aa */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x0144A0..0x0144A6 move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_0144AA:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x0144AA..0x0144B0 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
