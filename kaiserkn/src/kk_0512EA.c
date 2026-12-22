/* ROM 0x0512EA: pointer over the fighter with more energy, task body: slides to it, then blinks (0x051438) */
#include "kk_auto.h"

/* ROM 0x051494: slow down: D7 -= D7 / 32, new speed A5+0x619E */
static int sKk_051494(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[6] = r->d[7];                                                 /* 0x051494 move.l d7, d6 */
    r->d[6] = (uint32_t)((int32_t)r->d[6] >> 5);                       /* 0x051496 asr.l #$5, d6 */
    r->d[7] -= r->d[6];                                                /* 0x051498 sub.l d6, d7 */
    wr32(m, a5 + 0x619Eu, r->d[7]);                                    /* 0x05149A move.l d7, $619e(a5) */
    r->a[7] += 4u;                                                     /* 0x05149E rts  */
    return 0;
}

/* ROM 0x0514A0: next picture of the animation A2 and draw it with its shadow */
static int sKk_0514A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = rd32(m, a5 + 0x619Eu);                                   /* 0x0514A0 move.l $619e(a5), d0 */
    if (r->d[0] >= 0x00028000u) goto L_0514B2;                         /* 0x0514A4..0x0514AA cmpi.l #$28000, d0 ; bcc.b $514b2 */
    r->d[0] = 0x00028000u;                                             /* 0x0514AC move.l #$28000, d0 */
L_0514B2:
    wr32(m, a5 + 0x6190u, rd32(m, a5 + 0x6190u) - r->d[0]);            /* 0x0514B2..0x0514B6 sub.l d0, $6190(a5) ; bpl.b $514c8 */
    if ((int32_t)rd32(m, a5 + 0x6190u) >= 0) goto L_0514C8;
L_0514B8:
    wr32(m, a5 + 0x6190u, 0u);                                         /* 0x0514B8 clr.l $6190(a5) */
    wr32(m, a5 + 0x618Eu, rd32(m, r->a[2]));                           /* 0x0514BC..0x0514C0 move.l (a2)+, $618e(a5) ; bpl.b $514c8 */
    r->a[2] += 4u;
    if ((int32_t)rd32(m, a5 + 0x618Eu) >= 0) goto L_0514C8;
    r->a[2] = rd32(m, a5 + 0x61A2u);                                   /* 0x0514C2 movea.l $61a2(a5), a2 */
    goto L_0514B8;                                                     /* 0x0514C6 bra.b $514b8 */
L_0514C8:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x618Eu));                /* 0x0514C8 move.w $618e(a5), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6196u));                /* 0x0514CC move.w $6196(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x615Eu))); /* 0x0514D0 sub.w $615e(a5), d2 */
    r->d[3] = set_word(r->d[3], 0x002Cu);                              /* 0x0514D4 move.w #$2c, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x0514D8 sub.w -$7ecc(a5), d3 */
    r->d[4] = 8u;                                                      /* 0x0514DC moveq #$8, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x6194u));                /* 0x0514DE move.w $6194(a5), d5 */
    push_long(m, r, 0x000514E8u);                                      /* 0x0514E2 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x12B0u);                              /* 0x0514E8 move.w #$12b0, d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x0Au;                         /* 0x0514EC move.b #$a, d5 */
    r->d[4] = 0x00400007u;                                             /* 0x0514F0 move.l #$400007, d4 */
    push_long(m, r, 0x000514FCu);                                      /* 0x0514F6 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->a[7] += 4u;                                                     /* 0x0514FC rts  */
    return 0;
}

int Kk_0512EA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000512EAu: goto L_0512EA;
    case 0x00051366u: goto L_051366;
    case 0x000513AAu: goto L_0513AA;
    case 0x0005140Cu: goto L_05140C;
    case 0x00051490u: goto L_051490;
    default: return -1;
    }

L_0512EA:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x322Cu));                /* 0x0512EA move.w $322c(a5), d0 */
    if ((int16_t)r->d[0] > (int16_t)rd16(m, a5 + 0x342Cu)) goto L_0512FA; /* 0x0512EE..0x0512F2 cmp.w $342c(a5), d0 ; bgt.b $512fa */
    r->a[3] = a5 + 0x31CCu;                                            /* 0x0512F4 lea.l $31cc(a5), a3 */
    goto L_0512FE;                                                     /* 0x0512F8 bra.b $512fe */
L_0512FA:
    r->a[3] = a5 + 0x33CCu;                                            /* 0x0512FA lea.l $33cc(a5), a3 */
L_0512FE:
    r->a[2] = 0x000514FEu;                                             /* 0x0512FE lea.l $514fe.l, a2 */
    wr32(m, a5 + 0x6196u, 0u);                                         /* 0x051304 clr.l $6196(a5) */
    wr32(m, a5 + 0x619Eu, 0x00040000u);                                /* 0x051308 move.l #$40000, $619e(a5) */
    wr32(m, a5 + 0x61A2u, r->a[2]);                                    /* 0x051310 move.l a2, $61a2(a5) */
    wr32(m, a5 + 0x6190u, 0u);                                         /* 0x051314 clr.l $6190(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x051318 move.w $56(a3), d0 */
    r->d[1] = rd32(m, 0x00051590u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x05131C move.l $272(a16, d0.w * 4), d1 */
    r->d[6] = rd32(m, r->a[3] + 0x4u);                                 /* 0x051322 move.l $4(a3), d6 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_051332;          /* 0x051326..0x05132C btst.b #$0, $c(a3) ; beq.b $51332 */
    r->d[6] += r->d[1];                                                /* 0x05132E add.l d1, d6 */
    goto L_051334;                                                     /* 0x051330 bra.b $51334 */
L_051332:
    r->d[6] -= r->d[1];                                                /* 0x051332 sub.l d1, d6 */
L_051334:
    wr32(m, a5 + 0x619Au, r->d[6]);                                    /* 0x051334 move.l d6, $619a(a5) */
    r->d[0] = rd32(m, a5 + 0x615Eu);                                   /* 0x051338 move.l $615e(a5), d0 */
    r->d[0] += 0x00A00000u;                                            /* 0x05133C addi.l #$a00000, d0 */
    if ((int32_t)r->d[6] > (int32_t)r->d[0]) goto L_05138A;            /* 0x051342..0x051344 cmp.l d0, d6 ; bgt.b $5138a */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x051346 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00D0u)); /* 0x051348 addi.w #$d0, d0 */
    wr16(m, a5 + 0x6196u, (uint16_t)r->d[0]);                          /* 0x05134C move.w d0, $6196(a5) */
    wr16(m, a5 + 0x6194u, 0x0308u);                                    /* 0x051350 move.w #$308, $6194(a5) */
    wr32(m, a5 + 0x618Eu, rd32(m, r->a[2]));                           /* 0x051356 move.l (a2)+, $618e(a5) */
    r->a[2] += 4u;
L_05135A:
    push_long(m, r, 0x0005135Eu);                                      /* 0x05135A jsr $514a0(pc) */
    if (sKk_0514A0(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x05135E move.w #$1, -(a7) */
    push_long(m, r, 0x00051366u);                                      /* 0x051362 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_051366:
    r->a[7] += 2u;                                                     /* 0x051366 addq.l #$2, a7 */
    r->d[7] = rd32(m, a5 + 0x619Eu);                                   /* 0x051368 move.l $619e(a5), d7 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6196u));                /* 0x05136C move.w $6196(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, a5 + 0x619Au))); /* 0x051370 sub.w $619a(a5), d6 */
    if ((uint16_t)r->d[6] < 0x0010u) goto L_0513CE;                    /* 0x051374..0x051378 cmpi.w #$10, d6 ; bcs.b $513ce */
    if ((uint16_t)r->d[6] >= 0x0060u) goto L_051384;                   /* 0x05137A..0x05137E cmpi.w #$60, d6 ; bcc.b $51384 */
    push_long(m, r, 0x00051384u);                                      /* 0x051380 jsr $51494(pc) */
    if (sKk_051494(m, r) < 0) return -1;
L_051384:
    wr32(m, a5 + 0x6196u, rd32(m, a5 + 0x6196u) - r->d[7]);            /* 0x051384 sub.l d7, $6196(a5) */
    goto L_05135A;                                                     /* 0x051388 bra.b $5135a */
L_05138A:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x05138A swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x00D0u)); /* 0x05138C subi.w #$d0, d0 */
    wr16(m, a5 + 0x6196u, (uint16_t)r->d[0]);                          /* 0x051390 move.w d0, $6196(a5) */
    wr16(m, a5 + 0x6194u, 0x0208u);                                    /* 0x051394 move.w #$208, $6194(a5) */
    wr32(m, a5 + 0x618Eu, rd32(m, r->a[2]));                           /* 0x05139A move.l (a2)+, $618e(a5) */
    r->a[2] += 4u;
L_05139E:
    push_long(m, r, 0x000513A2u);                                      /* 0x05139E jsr $514a0(pc) */
    if (sKk_0514A0(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0513A2 move.w #$1, -(a7) */
    push_long(m, r, 0x000513AAu);                                      /* 0x0513A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0513AA:
    r->a[7] += 2u;                                                     /* 0x0513AA addq.l #$2, a7 */
    r->d[7] = rd32(m, a5 + 0x619Eu);                                   /* 0x0513AC move.l $619e(a5), d7 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x619Au));                /* 0x0513B0 move.w $619a(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, a5 + 0x6196u))); /* 0x0513B4 sub.w $6196(a5), d6 */
    if ((uint16_t)r->d[6] < 0x0010u) goto L_0513CE;                    /* 0x0513B8..0x0513BC cmpi.w #$10, d6 ; bcs.b $513ce */
    if ((uint16_t)r->d[6] >= 0x0060u) goto L_0513C8;                   /* 0x0513BE..0x0513C2 cmpi.w #$60, d6 ; bcc.b $513c8 */
    push_long(m, r, 0x000513C8u);                                      /* 0x0513C4 jsr $51494(pc) */
    if (sKk_051494(m, r) < 0) return -1;
L_0513C8:
    wr32(m, a5 + 0x6196u, rd32(m, a5 + 0x6196u) + r->d[7]);            /* 0x0513C8 add.l d7, $6196(a5) */
    goto L_05139E;                                                     /* 0x0513CC bra.b $5139e */
L_0513CE:
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_0513DE;          /* 0x0513CE..0x0513D4 btst.b #$0, $c(a3) ; beq.b $513de */
    wr16(m, a5 + 0x6194u, 0x0208u);                                    /* 0x0513D6 move.w #$208, $6194(a5) */
    goto L_0513E4;                                                     /* 0x0513DC bra.b $513e4 */
L_0513DE:
    wr16(m, a5 + 0x6194u, 0x0308u);                                    /* 0x0513DE move.w #$308, $6194(a5) */
L_0513E4:
    wr32(m, a5 + 0x6196u, rd32(m, a5 + 0x619Au));                      /* 0x0513E4 move.l $619a(a5), $6196(a5) */
    r->a[2] = 0x0005151Au;                                             /* 0x0513EA lea.l $5151a.l, a2 */
    wr32(m, a5 + 0x618Eu, rd32(m, r->a[2]));                           /* 0x0513F0 move.l (a2)+, $618e(a5) */
    r->a[2] += 4u;
    wr32(m, a5 + 0x61A2u, r->a[2]);                                    /* 0x0513F4 move.l a2, $61a2(a5) */
    wr32(m, a5 + 0x619Eu, 0x00040000u);                                /* 0x0513F8 move.l #$40000, $619e(a5) */
L_051400:
    push_long(m, r, 0x00051404u);                                      /* 0x051400 jsr $514a0(pc) */
    if (sKk_0514A0(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x051404 move.w #$1, -(a7) */
    push_long(m, r, 0x0005140Cu);                                      /* 0x051408 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05140C:
    r->a[7] += 2u;                                                     /* 0x05140C addq.l #$2, a7 */
    if (rd16(m, a5 + 0x6190u) < 0x1000u) goto L_051400;                /* 0x05140E..0x051414 cmpi.w #$1000, $6190(a5) ; bcs.b $51400 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x3144u));                /* 0x051416..0x05141A move.w $3144(a5), d6 ; bmi.b $51400 */
    if ((int16_t)r->d[6] < 0) goto L_051400;
    if ((uint16_t)r->d[6] >= 0x0007u) goto L_05142A;                   /* 0x05141C..0x051420 cmpi.w #$7, d6 ; bcc.b $5142a */
    r->a[2] = 0x0005152Eu;                                             /* 0x051422 lea.l $5152e.l, a2 */
    goto L_051430;                                                     /* 0x051428 bra.b $51430 */
L_05142A:
    r->a[2] = 0x00051556u;                                             /* 0x05142A lea.l $51556.l, a2 */
L_051430:
    wr16(m, a5 + 0x6190u, rd16(m, r->a[2]));                           /* 0x051430 move.w (a2)+, $6190(a5) */
    r->a[2] += 2u;
    wr32(m, a5 + 0x61A2u, r->a[2]);                                    /* 0x051434 move.l a2, $61a2(a5) */
L_051438:
    r->a[2] = rd32(m, a5 + 0x61A2u);                                   /* 0x051438 movea.l $61a2(a5), a2 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[2]));                     /* 0x05143C move.w (a2)+, d7 */
    r->a[2] += 2u;
L_05143E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x05143E move.w (a2)+, d0 */
    r->a[2] += 2u;
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6196u));                /* 0x051440 move.w $6196(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x615Eu))); /* 0x051444 sub.w $615e(a5), d2 */
    r->d[3] = set_word(r->d[3], 0x002Cu);                              /* 0x051448 move.w #$2c, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x05144C sub.w -$7ecc(a5), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x6194u));                /* 0x051450 move.w $6194(a5), d5 */
    r->d[4] = 8u;                                                      /* 0x051454 moveq #$8, d4 */
    push_long(m, r, 0x0005145Cu);                                      /* 0x051456 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x05145C dbra d7, $5143e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_05143E;
    r->d[0] = set_word(r->d[0], 0x12B0u);                              /* 0x051460 move.w #$12b0, d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x0Au;                         /* 0x051464 move.b #$a, d5 */
    r->d[4] = 0x00400007u;                                             /* 0x051468 move.l #$400007, d4 */
    push_long(m, r, 0x00051474u);                                      /* 0x05146E jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    wr16(m, a5 + 0x6190u, (uint16_t)(rd16(m, a5 + 0x6190u) - 0x0001u)); /* 0x051474..0x051478 subq.w #$1, $6190(a5) ; bpl.b $51488 */
    if ((int16_t)rd16(m, a5 + 0x6190u) >= 0) goto L_051488;
    wr16(m, a5 + 0x6190u, rd16(m, r->a[2]));                           /* 0x05147A..0x05147E move.w (a2)+, $6190(a5) ; bpl.b $51484 */
    r->a[2] += 2u;
    if ((int16_t)rd16(m, a5 + 0x6190u) >= 0) goto L_051484;
    push_long(m, r, 0x00051484u);                                      /* 0x051480 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_051484:
    wr32(m, a5 + 0x61A2u, r->a[2]);                                    /* 0x051484 move.l a2, $61a2(a5) */
L_051488:
    push_word(m, r, 0x0001u);                                          /* 0x051488 move.w #$1, -(a7) */
    push_long(m, r, 0x00051490u);                                      /* 0x05148C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_051490:
    r->a[7] += 2u;                                                     /* 0x051490 addq.l #$2, a7 */
    goto L_051438;                                                     /* 0x051492 bra.b $51438 */
}
