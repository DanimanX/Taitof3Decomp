/* ROM 0x0190D0: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x0190D0 (move 2B), 0x0190D4 (move 2C); other entries 0x0191C0. */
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

int Kk_0190D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0190D4u: goto L_0190D4;
    case 0x0191C0u: goto L_0191C0;
    case 0x019138u: goto L_019138;
    case 0x0191ACu: goto L_0191AC;
    default: goto L_0190D0;
    }
L_0190D0:
    r->pc = 0x00609Cu; return 0;                                       /* 0x0190D0 jmp $609c.w */
L_0190D4:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x0190D4 move.w #$48, $5a(a2) */
    push_long(m, r, 0x0190DEu);                                        /* 0x0190DA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0190DE bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0190E4 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0190E8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x50000u);                                     /* 0x0190EC move.l #$50000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0190F4 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x0190F8 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0190FE clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x019102 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x019108 clr.w $54(a2) */
L_01910C:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_01913A;                  /* 0x01910C..0x019110 tst.b $6(a4) ; bne.b $1913a */
    if (rd16(m, a2 + 0x3Cu) == 0u) goto L_019134;                      /* 0x019112..0x019116 tst.w $3c(a2) ; beq.b $19134 */
    if ((int16_t)rd16(m, a2 + 0x08u) < 0x70) goto L_019134;            /* 0x019118..0x01911E cmpi.w #$70, $8(a2) ; blt.b $19134 */
    wr32(m, a2 + 0x08u, 0x800000u);                                    /* 0x019120 move.l #$800000, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x019128 clr.l $3c(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01912C lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019130 clr.w $62(a2) */
L_019134:
    push_long(m, r, 0x019138u);                                        /* 0x019134 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_019138:
    goto L_01910C;                                                     /* 0x019138 bra.b $1910c */
L_01913A:
    if (play_sound(m, r, 0x54u, 0x019148u) < 0) return -1;             /* 0x01913A..0x019148 jsr $7c16.l, sound 0x54 */
    if (play_sound(m, r, 0xB2u, 0x01915Au) < 0) return -1;             /* 0x01914C..0x01915A jsr $7c16.l, sound 0xB2 */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x01915E move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFA0000u);                                  /* 0x019166 move.l #$fffa0000, $3c(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01917A;             /* 0x01916E..0x019174 btst.b #$0, $c(a2) ; beq.b $1917a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x019176 neg.l $34(a2) */
L_01917A:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_0191AE;                      /* 0x01917A..0x01917E tst.w $5e(a2) ; bne.b $191ae */
    if (rd32(m, a2 + 0x38u) != 0u) goto L_0191A8;                      /* 0x019180..0x019184 tst.l $38(a2) ; bne.b $191a8 */
    if (rd32(m, a2 + 0x08u) != 0u) goto L_0191A8;                      /* 0x019186..0x01918A tst.l $8(a2) ; bne.b $191a8 */
    r->a[4] += 0x1Au;                                                  /* 0x01918C lea.l $1a(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019190 clr.w $62(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x019194 move.l #$ffffe000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0191A8;             /* 0x01919C..0x0191A2 btst.b #$0, $c(a2) ; beq.b $191a8 */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x0191A4 neg.l $38(a2) */
L_0191A8:
    push_long(m, r, 0x0191ACu);                                        /* 0x0191A8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0191AC:
    goto L_01917A;                                                     /* 0x0191AC bra.b $1917a */
L_0191AE:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0191AE clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0191B2 clr.w $5e(a2) */
    wr16(m, a2 + 0x5Au, 0x000Au);                                      /* 0x0191B6..0x0191BC move.w #$a, $5a(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_0191C0:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x0191C0 bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x0191C6 move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x0191CC eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x0023u);                                 /* 0x0191D2 move.w #$23, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Au);                                      /* 0x0191D8 move.w #$4a, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x0191DE clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0191E2 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x0191E8 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x0191EE clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x0191F2 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x19202u);                                     /* 0x0191F6..0x0191FE move.l #$19202, $b8(a2) ; jmp $5d7a.w */
    r->pc = 0x005D7Au; return 0;
}
