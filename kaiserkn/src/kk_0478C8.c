/* ROM 0x0478C8: task (table 0x051AE8) that shows the pictures of the list 0x0472B0 one by one: the stick moves the picture (D2, D3), buttons 1 and 2 go through the list (D7), 3 and 4 change the colour (D6), and bit 6 slides it to the middle by its size ((A6), $2(a6), 0x047A06) */
#include "kk_auto.h"

/* DATA 0x0472B0-0x0478C7: list of 390 (0x186, the limit in D4) pointers to pictures; read by 0x047988 pea ([$472b0,pc,d7.w*4]), 0x0479DE movea.l $472b0(pc,d7.w*4),a1 and 0x047A88 in Kk_047A7C */

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x000478: fill one line table with D0, A1 += 0x200 */
static int sKk_000478(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x000478 move.w #$df,d1 */
L_00047C:
    wr16(m, r->a[1], (uint16_t)r->d[0]); r->a[1] += 2u;                 /* 0x00047C move.w d0,(a1)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x00047E dbra d1,$47c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00047C;                    /* dbra taken */
    r->a[1] = r->a[1] + 0x40u;                                          /* 0x000482 lea $40(a1),a1 */
    r->a[7] += 4u; return 0;                                            /* 0x000486 rts */
}

/* ROM 0x00041A: reset the line tables and the row tables of the layers */
static int sKk_00041A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00000488u;                                              /* 0x00041A lea $488(pc),a0 */
    r->a[1] = 0x00624000u;                                              /* 0x00041E movea.l #$624000,a1 */
    r->d[3] = 7u;                                                       /* 0x000424 moveq #$7,d3 */
    r->d[0] = 2u;                                                       /* 0x000426 moveq #$2,d0 */
    if (rd8(m, r->a[5] - 0x7EFAu) != 0u) goto L_000430;                 /* 0x000428 tst.b -$7efa(a5); 0x00042C bne $430 */
    r->d[0] = 0x0000003Eu;                                              /* 0x00042E moveq #$3e,d0 */
L_000430:
    r->a[1] += r->d[0];                                                 /* 0x000430 adda.l d0,a1 */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]);                      /* 0x000432 move.w d0,-$7ef8(a5) */
L_000436:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x000436 move.w (a0)+,d0 */
    push_long(m, r, 0x0000043Au); if (sKk_000478(m, r) < 0) return -1;  /* 0x000438 bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x00043A move.w (a0)+,d0 */
    push_long(m, r, 0x0000043Eu); if (sKk_000478(m, r) < 0) return -1;  /* 0x00043C bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x00043E move.w (a0)+,d0 */
    push_long(m, r, 0x00000442u); if (sKk_000478(m, r) < 0) return -1;  /* 0x000440 bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x000442 move.w (a0)+,d0 */
    push_long(m, r, 0x00000446u); if (sKk_000478(m, r) < 0) return -1;  /* 0x000444 bsr $478 */
    r->a[1] = r->a[1] + 0x800u;                                         /* 0x000446 lea $800(a1),a1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));              /* 0x00044A dbra d3,$436 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_000436;                    /* dbra taken */
    r->a[1] = 0x00620000u;                                              /* 0x00044E movea.l #$620000,a1 */
    r->d[3] = 7u;                                                       /* 0x000454 moveq #$7,d3 */
    r->d[0] = set_word(r->d[0], 0x100Fu);                               /* 0x000456 move.w #$100f,d0 */
L_00045A:
    r->d[1] = set_word(r->d[1], 0x00FFu);                               /* 0x00045A move.w #$ff,d1 */
L_00045E:
    wr16(m, r->a[1], (uint16_t)r->d[0]); r->a[1] += 2u;                 /* 0x00045E move.w d0,(a1)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x000460 dbra d1,$45e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00045E;                    /* dbra taken */
    r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);                         /* 0x000464 ror.l #4,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0400u)); /* 0x000466 addi.w #$400,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));              /* 0x00046A dbra d3,$45a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_00045A;                    /* dbra taken */
    wr16(m, 0x00626000u, 0x0800u);                                      /* 0x00046E move.w #$800,$626000.l */
    r->a[7] += 4u; return 0;                                            /* 0x000476 rts */
}

int Kk_0478C8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x047912u: goto L_047912;
    case 0x047940u: goto L_047940;
    default: goto L_0478C8;
    }
L_0478C8:
    r->a[7] -= 4u;                                                      /* 0x0478C8 lea.l -$4(a7), a7 */
    r->a[6] = r->a[7];                                                  /* 0x0478CC movea.l a7, a6 */
    wr16(m, r->a[6], 0u);                                               /* 0x0478CE clr.w (a6) */
    wr16(m, r->a[6] + 2u, 0u);                                          /* 0x0478D0 clr.w $2(a6) */
    push_long(m, r, 0x0478D8u);                                         /* 0x0478D4 jsr $41a.w */
    if (sKk_00041A(m, r) < 0) return -1;
    push_long(m, r, 0x0478DCu);                                         /* 0x0478D8 jsr $25da.w */
    if (Kk_0025DA(m, r) < 0) return -1;
    push_long(m, r, 0x0478E0u);                                         /* 0x0478DC jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x0478E4u);                                         /* 0x0478E0 jsr $2640.w */
    if (Kk_002640(m, r) < 0) return -1;
    push_long(m, r, 0x0478E8u);                                         /* 0x0478E4 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x0478ECu);                                         /* 0x0478E8 jsr $47a3e(pc) */
    if (Kk_047A3E(m, r) < 0) return -1;
    r->d[0] = 0x00888888u;                                              /* 0x0478EC move.l #$888888, d0 */
    r->d[1] = 0x1Fu;                                                    /* 0x0478F2 moveq #$1f, d1 */
    r->a[0] = 0x00447F80u;                                              /* 0x0478F4 lea.l $447f80.l, a0 */
L_0478FA:
    wr32(m, r->a[0], r->d[0]);                                          /* 0x0478FA move.l d0, (a0)+ */
    r->a[0] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x0478FC dbra d1, $478fa */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0478FA;
    r->d[7] = 0u;                                                       /* 0x047900 moveq #$0, d7 */
    r->d[6] = 8u;                                                       /* 0x047902 moveq #$8, d6 */
    r->d[4] = set_word(r->d[4], 0x0186u);                               /* 0x047904 move.w #$186, d4 */
    goto L_047964;                                                      /* 0x047908 bra.b $47964 */
L_04790A:
    push_word(m, r, 1u);                                                /* 0x04790A move.w #$1, -(a7) */
    push_long(m, r, 0x047912u);                                         /* 0x04790E jsr $a86.w */
    return leave(r, 0x00000A86u);
L_047912:
    r->a[7] += 2u;                                                      /* 0x047912 addq.l #$2, a7 */
    push_long(m, r, 0x047918u);                                         /* 0x047914 jsr $47a56(pc) */
    if (Kk_047A56(m, r) < 0) return -1;
    push_long(m, r, 0x04791Eu);                                         /* 0x047918 jsr $4534a.l */
    if (Kk_04534A(m, r) < 0) return -1;
    push_long(m, r, 0x047922u);                                         /* 0x04791E jsr $47a06(pc) */
    if (Kk_047A06(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[0]));                   /* 0x047922 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x7Fu));           /* 0x047924 andi.w #$7f, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_047930;                         /* 0x047928 beq.b $47930 */
    wr16(m, r->a[6], 0u);                                               /* 0x04792A clr.w (a6) */
    wr16(m, r->a[6] + 2u, 0u);                                          /* 0x04792C clr.w $2(a6) */
L_047930:
    if ((r->d[0] & 0x40u) != 0u) goto L_0479DE;                         /* 0x047930 btst.b #$6, d0 ; 0x047934 bne.w $479de */
    r->d[5] = 1u;                                                       /* 0x047938 moveq #$1, d5 */
    if ((r->d[5] & 0x40u) == 0u) goto L_047942;                         /* 0x04793A btst.b #$6, d5 ; 0x04793E beq.b $47942 */
L_047940: /* the test above is on D5 = 1 (not on D0), so the fast step 8 is never taken: entered by injecting the PC */
    r->d[5] = 8u;                                                       /* 0x047940 moveq #$8, d5 */
L_047942:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);              /* 0x047942 move.b d0, d1 */
    r->d[1] &= 0xFFFFFF0Fu;                                             /* 0x047944 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] != 0u) goto L_04799A;                          /* 0x047948 bne.b $4799a */
    if ((r->d[0] & 0x10u) != 0u) goto L_0479BE;                         /* 0x04794A btst.b #$4, d0 ; 0x04794E bne.b $479be */
    if ((r->d[0] & 0x20u) != 0u) goto L_0479C8;                         /* 0x047950 btst.b #$5, d0 ; 0x047954 bne.b $479c8 */
    if ((r->d[0] & 0x100u) != 0u) goto L_0479D4;                        /* 0x047956 btst.b #$8, d0 ; 0x04795A bne.b $479d4 */
    if ((r->d[0] & 0x200u) != 0u) goto L_0479D2;                        /* 0x04795C btst.b #$9, d0 ; 0x047960 bne.b $479d2 */
    goto L_04790A;                                                      /* 0x047962 bra.b $4790a */
L_047964:
    r->d[2] = set_word(r->d[2], 0x00C0u);                               /* 0x047964 move.w #$c0, d2 */
    r->d[3] = set_word(r->d[3], 0x0110u);                               /* 0x047968 move.w #$110, d3 */
    wr16(m, r->a[5] - 0x7EE4u, (uint16_t)r->d[2]);                      /* 0x04796C move.w d2, -$7ee4(a5) */
    wr16(m, r->a[5] - 0x7EECu, (uint16_t)r->d[3]);                      /* 0x047970 move.w d3, -$7eec(a5) */
    push_long(m, r, 0x047978u);                                         /* 0x047974 jsr $47a26(pc) */
    if (Kk_047A26(m, r) < 0) return -1;
    push_long(m, r, 0x04797Cu);                                         /* 0x047978 jsr $47a7c(pc) */
    if (Kk_047A7C(m, r) < 0) return -1;
L_04797C:
    push_word(m, r, (uint16_t)(r->d[6] + 0xC400u));                     /* 0x04797C move.w d6, -(a7) ; 0x04797E addi.w #$c400, (a7) */
    push_long(m, r, 0x00611000u);                                       /* 0x047982 pea.l $611000.l */
    push_long(m, r, rd32(m, 0x000472B0u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)));/* 0x047988 pea.l ([$472b0, pc, d7.w * 4]) */
    push_long(m, r, 0x047992u);                                         /* 0x04798E jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                    /* 0x047992 lea.l $a(a7), a7 */
    goto L_04790A;                                                      /* 0x047996 bra.w $4790a */
L_04799A:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] << 4) & 0xFFu);       /* 0x04799A lsl.b #$4, d1 */
    if ((r->d[1] & 0x80u) == 0u) goto L_0479A0;                         /* 0x04799C bpl.b $479a0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[5]));         /* 0x04799E add.w d5, d2 */
L_0479A0:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] << 1) & 0xFFu);       /* 0x0479A0 add.b d1, d1 */
    if ((r->d[1] & 0x80u) == 0u) goto L_0479A6;                         /* 0x0479A2 bpl.b $479a6 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - r->d[5]));         /* 0x0479A4 sub.w d5, d2 */
L_0479A6:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] << 1) & 0xFFu);       /* 0x0479A6 add.b d1, d1 */
    if ((r->d[1] & 0x80u) == 0u) goto L_0479AC;                         /* 0x0479A8 bpl.b $479ac */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + r->d[5]));         /* 0x0479AA add.w d5, d3 */
L_0479AC:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] << 1) & 0xFFu);       /* 0x0479AC add.b d1, d1 */
    if ((r->d[1] & 0x80u) == 0u) goto L_0479B2;                         /* 0x0479AE bpl.b $479b2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - r->d[5]));         /* 0x0479B0 sub.w d5, d3 */
L_0479B2:
    wr16(m, r->a[5] - 0x7EE4u, (uint16_t)r->d[2]);                      /* 0x0479B2 move.w d2, -$7ee4(a5) */
    wr16(m, r->a[5] - 0x7EECu, (uint16_t)r->d[3]);                      /* 0x0479B6 move.w d3, -$7eec(a5) */
    goto L_04790A;                                                      /* 0x0479BA bra.w $4790a */
L_0479BE:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[5]));         /* 0x0479BE add.w d5, d7 */
    if ((uint16_t)r->d[7] < (uint16_t)r->d[4]) goto L_047964;           /* 0x0479C0 cmp.w d4, d7 ; 0x0479C2 bcs.b $47964 */
    r->d[7] = 0u;                                                       /* 0x0479C4 moveq #$0, d7 */
    goto L_047964;                                                      /* 0x0479C6 bra.b $47964 */
L_0479C8:
    if ((uint16_t)r->d[7] >= (uint16_t)r->d[5]) {                       /* 0x0479CA bcc.b $47964 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - r->d[5]));
        goto L_047964;
    }
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - r->d[5]));         /* 0x0479C8 sub.w d5, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[4]));                   /* 0x0479CC move.w d4, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0479CE subq.w #$1, d7 */
    goto L_047964;                                                      /* 0x0479D0 bra.b $47964 */
L_0479D2:
    r->d[5] = set_word(r->d[5], (uint16_t)(0u - r->d[5]));              /* 0x0479D2 neg.w d5 */
L_0479D4:
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + r->d[5]));         /* 0x0479D4 add.w d5, d5 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + r->d[5]));         /* 0x0479D6 add.w d5, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] & 0x1FFu));          /* 0x0479D8 andi.w #$1ff, d6 */
    goto L_04797C;                                                      /* 0x0479DC bra.b $4797c */
L_0479DE:
    r->a[1] = rd32(m, 0x000472B0u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4));/* 0x0479DE movea.l $472b0(pc, d7.w * 4), a1 */
    r->d[0] = set_word(r->d[0], rd8(m, r->a[1]));                       /* 0x0479E4 clr.w d0 ; 0x0479E6 move.b (a1)+, d0 */
    r->a[1] += 1u;
    if ((uint16_t)r->d[0] <= 0x13u) {                                   /* 0x0479EC bls.b $479f2 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x13u));       /* 0x0479E8 subi.w #$13, d0 */
        goto L_0479F2;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x13u));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));              /* 0x0479EE lsl.w #$4, d0 */
    wr16(m, r->a[6], (uint16_t)r->d[0]);                                /* 0x0479F0 move.w d0, (a6) */
L_0479F2:
    r->d[0] = set_word(r->d[0], rd8(m, r->a[1]));                       /* 0x0479F2 clr.w d0 ; 0x0479F4 move.b (a1)+, d0 */
    r->a[1] += 1u;
    if ((uint16_t)r->d[0] <= 0x0Du) {                                   /* 0x0479FA bls.b $47a02 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x0Du));       /* 0x0479F6 subi.w #$d, d0 */
        goto L_047A02;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x0Du));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));              /* 0x0479FC lsl.w #$4, d0 */
    wr16(m, r->a[6] + 2u, (uint16_t)r->d[0]);                           /* 0x0479FE move.w d0, $2(a6) */
L_047A02:
    goto L_04790A;                                                      /* 0x047A02 bra.w $4790a */
}
