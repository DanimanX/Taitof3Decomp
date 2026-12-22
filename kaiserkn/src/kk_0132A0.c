/* ROM 0x0132A0: fighter move code reached through the jump table at 0x012392: 0x0132A0 (animation 0x55/0x56, sound
 * 0x8C/0x0F). */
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

int Kk_0132A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x013368u: goto L_013368;
    case 0x0134BEu: goto L_0134BE;
    default: goto L_0132A0;
    }
L_0132A0:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x0132A0 move.w #$55, $5a(a2) */
    push_long(m, r, 0x0132AAu);                                        /* 0x0132A6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0132AA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0002u);                                      /* 0x0132B0 move.w #$2, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0132B6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0132BA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x70000u);                                     /* 0x0132BE move.l #$70000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x0132C6 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0132CE clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0132D2 clr.w $54(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x0132D6 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0132DC move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0132E2 move.w #$b, $10(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x04u) == 0u) goto L_013300;             /* 0x0132E8..0x0132EE btst.b #$2, $67(a2) ; beq.b $13300 */
    if ((rd8(m, a2 + 0x67u) & 0x08u) == 0u) goto L_013322;             /* 0x0132F0..0x0132F6 btst.b #$3, $67(a2) ; beq.b $13322 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_013322;             /* 0x0132F8..0x0132FE btst.b #$0, $c(a2) ; beq.b $13322 */
L_013300:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x013300 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0140u)); /* 0x013304 addi.w #$140, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x013308 sub.w $4(a2), d0 */
    r->d[0] &= 0xFFFFu;                                                /* 0x01330C andi.l #$ffff, d0 */
    { int32_t n = (int32_t)r->d[0], q = n / (int16_t)0x0014u;          /* 0x013312 divs.w #$14, d0 */
      if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)0x0014u) << 16) | (uint16_t)q; }
    wr16(m, a2 + 0x34u, (uint16_t)r->d[0]);                            /* 0x013316 move.w d0, $34(a2) */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & 0xFEu));         /* 0x01331A..0x013320 bclr.b #$0, $c(a2) ; bra.b $1334c */
    goto L_01334C;
L_013322:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x013322 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[5] + 0x615Eu))); /* 0x013326 sub.w $615e(a5), d0 */
    r->d[0] &= 0xFFFFu;                                                /* 0x01332A andi.l #$ffff, d0 */
    { int32_t n = (int32_t)r->d[0], q = n / (int16_t)0x0014u;          /* 0x013330 divs.w #$14, d0 */
      if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)0x0014u) << 16) | (uint16_t)q; }
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x013334 neg.w d0 */
    wr16(m, a2 + 0x34u, (uint16_t)r->d[0]);                            /* 0x013336 move.w d0, $34(a2) */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));         /* 0x01333A..0x013340 bset.b #$0, $c(a2) ; bra.b $1334c */
    goto L_01334C;
L_013342:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01334C;               /* 0x013342..0x013346 tst.l $8(a2) ; bgt.b $1334c */
    r->pc = 0x005A74u; return 0;                                       /* 0x013348 jmp $5a74.w */
L_01334C:
    if ((int32_t)rd32(m, a2 + 0x3Cu) < 0) goto L_01335A;               /* 0x01334C..0x013350 tst.l $3c(a2) ; bmi.b $1335a */
    if ((int16_t)rd16(m, a2 + 0x08u) < 0x40) goto L_013364;            /* 0x013352..0x013358 cmpi.w #$40, $8(a2) ; blt.b $13364 */
L_01335A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x01335A move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x01335E andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_01336A;                         /* 0x013362 bne.b $1336a */
L_013364:
    push_long(m, r, 0x013368u);                                        /* 0x013364 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_013368:
    goto L_013342;                                                     /* 0x013368 bra.b $13342 */
L_01336A:
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x01336A move.w #$56, $5a(a2) */
    push_long(m, r, 0x013374u);                                        /* 0x013370 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x8Cu, 0x013382u) < 0) return -1;             /* 0x013374..0x013382 jsr $7c16.l, sound 0x8C */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x013386 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01338A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01338E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x013392 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x013396 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x01339A move.w #$8, $5c(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x01u) != 0u) goto L_0133B0;             /* 0x0133A0..0x0133A6 btst.b #$0, $1(a2) ; bne.b $133b0 */
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));         /* 0x0133A8..0x0133AE bset.b #$0, $c(a2) ; bra.b $133b6 */
    goto L_0133B6;
L_0133B0:
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & 0xFEu));         /* 0x0133B0 bclr.b #$0, $c(a2) */
L_0133B6:
    if (rd16(m, a2 + 0x54u) != 0u) { r->pc = 0x01353Eu; return 0; }    /* 0x0133B6..0x0133BA tst.w $54(a2) ; bne.w $1353e */
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) { r->pc = 0x0134E0u; return 0; } /* 0x0133BE..0x0133C2 tst.l $8(a2) ; ble.w $134e0 */
    if (rd16(m, a2 + 0x40u) != 0u) goto L_013440;                      /* 0x0133C6..0x0133CA tst.w $40(a2) ; bne.b $13440 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_013468;               /* 0x0133CC..0x0133D2 cmpi.b #$1, $6(a4) ; bne.w $13468 */
    r->a[3] = 0x0134C6u;                                               /* 0x0133D6 lea.l $134c6(pc), a3 */
    wr32(m, a2 + 0x3Cu, 0x40000u);                                     /* 0x0133DA move.l #$40000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x0133E2 move.l #$ffffa000, $40(a2) */
    if ((int16_t)rd16(m, a2 + 0x08u) >= 0x40) goto L_0133FA;           /* 0x0133EA..0x0133F0 cmpi.w #$40, $8(a2) ; bge.b $133fa */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x0133F2 move.l #$80000, $3c(a2) */
L_0133FA:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_013424;             /* 0x0133FA..0x013400 btst.b #$0, $c(a2) ; beq.b $13424 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x013402 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0140u)); /* 0x013406 addi.w #$140, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, rd32(m, a2 + 0x6Cu) + 0x04u))); /* 0x01340A sub.w ([$6c, a2], $4), d0 */
    r->d[0] &= 0xFFFFu;                                                /* 0x013412 andi.l #$ffff, d0 */
    { int32_t n = (int32_t)r->d[0], q = n / (int16_t)0x0028u;          /* 0x013418 divs.w #$28, d0 */
      if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)0x0028u) << 16) | (uint16_t)q; }
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01341C neg.w d0 */
    wr16(m, a2 + 0x34u, (uint16_t)r->d[0]);                            /* 0x01341E..0x013422 move.w d0, $34(a2) ; bra.b $13468 */
    goto L_013468;
L_013424:
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x04u)); /* 0x013424 move.w ([$6c, a2], $4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[5] + 0x615Eu))); /* 0x01342C sub.w $615e(a5), d0 */
    r->d[0] &= 0xFFFFu;                                                /* 0x013430 andi.l #$ffff, d0 */
    { int32_t n = (int32_t)r->d[0], q = n / (int16_t)0x001Eu;          /* 0x013436 divs.w #$1e, d0 */
      if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)0x001Eu) << 16) | (uint16_t)q; }
    wr16(m, a2 + 0x34u, (uint16_t)r->d[0]);                            /* 0x01343A..0x01343E move.w d0, $34(a2) ; bra.b $13468 */
    goto L_013468;
L_013440:
    if ((rd8(m, a2 + 0x67u) & 0x08u) == 0u) goto L_013456;             /* 0x013440..0x013446 btst.b #$3, $67(a2) ; beq.b $13456 */
    if ((rd8(m, a2 + 0x67u) & 0x04u) == 0u) goto L_013460;             /* 0x013448..0x01344E btst.b #$2, $67(a2) ; beq.b $13460 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x013450..0x013454 clr.l $38(a2) ; bra.b $13468 */
    goto L_013468;
L_013456:
    wr32(m, a2 + 0x38u, 0xFFFFA000u);                                  /* 0x013456..0x01345E move.l #$ffffa000, $38(a2) ; bra.b $13468 */
    goto L_013468;
L_013460:
    wr32(m, a2 + 0x38u, 0x6000u);                                      /* 0x013460 move.l #$6000, $38(a2) */
L_013468:
    if (rd16(m, a2 + 0x62u) != 0x0014u) goto L_013482;                 /* 0x013468..0x01346E cmpi.w #$14, $62(a2) ; bne.b $13482 */
    if (play_sound(m, r, 0x0Fu, 0x01347Eu) < 0) return -1;             /* 0x013470..0x01347E jsr $7c16.l, sound 0x0F */
L_013482:
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_0134B6;               /* 0x013482..0x013488 cmpi.b #$2, $6(a4) ; bne.b $134b6 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01348A movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01348E adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x013492 move.w (a3)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0134B6;                        /* 0x013494 beq.b $134b6 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_01349C;                /* 0x013496 bpl.b $1349c */
    r->a[3] = rd32(m, r->a[3]);                                        /* 0x013498 movea.l (a3), a3 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x01349A move.w (a3)+, d0 (no capture reaches it yet, not counted) */
L_01349C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01349C add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0134A0 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0134A2 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0134A6 move.w #$0, (a0)+ */
    wr16(m, r->a[0], rd16(m, a2 + 0x10u)); r->a[0] += 2u;              /* 0x0134AA move.w $10(a2), (a0)+ */
    r->d[0] = 0x6u;                                                    /* 0x0134AE moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0134B0 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0134B4 move.w d0, (a0)+ */
L_0134B6:
    push_long(m, r, r->a[3]);                                          /* 0x0134B6 movem.l a3, -(a7) */
    push_long(m, r, 0x0134BEu);                                        /* 0x0134BA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0134BE:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0134BE movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_0133B6;                                                     /* 0x0134C2 bra.w $133b6 */
}
