/* ROM 0x0182D8: fighter code reached from 0x018242. */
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

int Kk_0182D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018300u: goto L_018300;
    case 0x018334u: goto L_018334;
    case 0x0183A0u: goto L_0183A0;
    case 0x0183C0u: goto L_0183C0;
    default: goto L_0182D8;
    }
L_0182D8:
    if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x10u) == 0u) goto L_018302;    /* 0x0182D8..0x0182E2 btst.b #$4, ([$6c, a2]) ; beq.b $18302 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0182E4 clr.l $34(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0182E8 clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, rd16(m, r->a[4]));                             /* 0x0182EC move.w $0(a4), $62(a2) */
    r->a[4] += 0x1Au;                                                  /* 0x0182F2 lea.l $1a(a4), a4 */
L_0182F6:
    if (rd16(m, a2 + 0x5Eu) != 0u) { r->pc = 0x0182BEu; return 0; }    /* 0x0182F6..0x0182FA tst.w $5e(a2) ; bne.b $182be */
    push_long(m, r, 0x018300u);                                        /* 0x0182FC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_018300:
    goto L_0182F6;                                                     /* 0x018300 bra.b $182f6 */
L_018302:
    wr16(m, a2 + 0x5Au, 0x0064u);                                      /* 0x018302 move.w #$64, $5a(a2) */
    push_long(m, r, 0x01830Cu);                                        /* 0x018308 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x60u, 0x01831Au) < 0) return -1;             /* 0x01830C..0x01831A jsr $7c16.l, sound 0x60 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01831E clr.l $34(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x018322 clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018326 clr.w $62(a2) */
L_01832A:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_018336;                  /* 0x01832A..0x01832E tst.b $6(a4) ; bne.b $18336 */
    push_long(m, r, 0x018334u);                                        /* 0x018330 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_018334:
    goto L_01832A;                                                     /* 0x018334 bra.b $1832a */
L_018336:
    if (play_sound(m, r, 0x5Du, 0x018344u) < 0) return -1;             /* 0x018336..0x018344 jsr $7c16.l, sound 0x5D */
    if (play_sound(m, r, 0xA8u, 0x018356u) < 0) return -1;             /* 0x018348..0x018356 jsr $7c16.l, sound 0xA8 */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x01835A move.l #$50000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x018362 move.l #$ffffe000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x01836A move.l #$80000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x018372 move.l #$ffffb000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01837A move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x018380 move.w #$30, $a8(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_018396;             /* 0x018386..0x01838C btst.b #$0, $c(a2) ; beq.b $18396 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01838E neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x018392 neg.l $38(a2) */
L_018396:
    if ((int16_t)rd16(m, a2 + 0x3Cu) < 0) goto L_0183A2;               /* 0x018396..0x01839A tst.w $3c(a2) ; bmi.b $183a2 */
    push_long(m, r, 0x0183A0u);                                        /* 0x01839C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0183A0:
    goto L_018396;                                                     /* 0x0183A0 bra.b $18396 */
L_0183A2:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0183A2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0183A6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0183AA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x0183AE move.l #$ffffa000, $40(a2) */
L_0183B6:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_0183C2;              /* 0x0183B6..0x0183BA tst.l $8(a2) ; ble.b $183c2 */
    push_long(m, r, 0x0183C0u);                                        /* 0x0183BC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0183C0:
    goto L_0183B6;                                                     /* 0x0183C0 bra.b $183b6 */
L_0183C2:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0183C2..0x0183C6 clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
