/* ROM 0x03D0BC: render debug hitboxes (A5+0x4300 if A5+0x4486 bit 1) and hurtboxes (A5+0x40FC if bit 0). */
#include "kk_auto.h"

/* ROM 0x03D534: emit horizontal box edge sprites (D0=(x,w-1), D1.w=y, D4.b=attr) advancing A0; restores D0 from D5. */
static int sKk_03D534(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[0];                                                  /* 0x03D534 move.l d0,d5 */
L_03D536:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D536 swap d0 */
    cy = (uint16_t)r->d[0] < 0x0010u;                                   /* flag before the write */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0010u)); /* 0x03D538 subi.w #$10,d0 */
    if (cy != 0) goto L_03D562;                                         /* 0x03D53C bcs $3d562 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4544u));                       /* 0x03D53E move.w $4544(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D542 move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D546 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D548 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D54C move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D550 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D554 move.w d1,$6(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D558 addi.w #$10,d0 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D55C lea $10(a0),a0 */
    goto L_03D536;                                                      /* 0x03D560 bra $3d536 */
L_03D562:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D562 addi.w #$10,d0 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4508u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x03D566 move.w ($4508,a5,d0.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D56C move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D570 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D572 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D576 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D57A andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D57E move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D582 lea $10(a0),a0 */
    r->d[0] = r->d[5];                                                  /* 0x03D586 move.l d5,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D588 rts */
}

/* ROM 0x03D58A: emit vertical box edge sprites (D0.w=x, D1=(y,h-1), D4.b=attr) advancing A0; restores D1 from D5. */
static int sKk_03D58A(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[1];                                                  /* 0x03D58A move.l d1,d5 */
L_03D58C:
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D58C swap d1 */
    cy = (uint16_t)r->d[1] < 0x0010u;                                   /* flag before the write */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0010u)); /* 0x03D58E subi.w #$10,d1 */
    if (cy != 0) goto L_03D5B8;                                         /* 0x03D592 bcs $3d5b8 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4546u));                       /* 0x03D594 move.w $4546(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D598 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D59C swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D59E andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5A2 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5A6 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5AA move.w d1,$6(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5AE addi.w #$10,d1 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5B2 lea $10(a0),a0 */
    goto L_03D58C;                                                      /* 0x03D5B6 bra $3d58c */
L_03D5B8:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5B8 addi.w #$10,d1 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x450Au + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x03D5BC move.w ($450a,a5,d1.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D5C2 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D5C6 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D5C8 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5CC move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5D0 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5D4 move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5D8 lea $10(a0),a0 */
    r->d[1] = r->d[5];                                                  /* 0x03D5DC move.l d5,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x03D5DE rts */
}

/* ROM 0x03D502: draw four edges of a w x h box at (D0.hi, D1.hi) with attr D4.b using A0 sprite cursor. */
static int sKk_03D502(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D502 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_03D532;                  /* 0x03D504 bmi $3d532 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x03D506 subq.w #1,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_03D532;                  /* 0x03D508 bmi $3d532 */
    push_long(m, r, r->d[5]);                                           /* 0x03D50A move.l d5,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D50C move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D50E move.w d1,-(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D510 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D512 swap d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x00FFu)); /* 0x03D514 andi.w #$ff,d4 */
    push_long(m, r, 0x0003D51Cu); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D518 jsr $3d534(pc) */
    push_long(m, r, 0x0003D520u); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D51C jsr $3d58a(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[7]))); /* 0x03D520 add.w (a7),d1 */
    push_long(m, r, 0x0003D526u); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D522 jsr $3d534(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D526 sub.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); /* 0x03D528 add.w (a7),d0 */
    push_long(m, r, 0x0003D52Eu); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D52A jsr $3d58a(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D52E sub.w (a7)+,d0 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03D530 move.l (a7)+,d5 */
L_03D532:
    r->a[7] += 4u; return 0;                                            /* 0x03D532 rts */
}

/* ROM 0x03D630: reserve sprite buffer space at A5+0x4548 for box (D0.w x D1.w) and draw via 0x03D502. */
static int sKk_03D630(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x1E92u) != 0u) goto L_03D66A;                 /* 0x03D630 tst.b -$1e92(a5); 0x03D634 bne $3d66a */
    if ((int16_t)(uint16_t)r->d[0] <= 0) goto L_03D66A;                 /* 0x03D636 tst.w d0; 0x03D638 ble $3d66a */
    if ((int16_t)(uint16_t)r->d[1] <= 0) goto L_03D66A;                 /* 0x03D63A tst.w d1; 0x03D63C ble $3d66a */
    r->a[0] = rd32(m, r->a[5] + 0x4548u);                               /* 0x03D63E movea.l $4548(a5),a0 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D642 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D644 move.w d1,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Fu)); /* 0x03D646 addi.w #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFFF0u)); /* 0x03D64A andi.w #$fff0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03D64E add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x000Fu)); /* 0x03D650 addi.w #$f,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xFFF0u)); /* 0x03D654 andi.w #$fff0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x03D658 add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03D65A add.w d1,d0 */
    r->a[0] -= (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x03D65C suba.w d0,a0 */
    wr32(m, r->a[5] + 0x4548u, r->a[0]);                                /* 0x03D65E move.l a0,$4548(a5) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x03D662 move.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x03D664 move.w (a7)+,d0 */
    push_long(m, r, 0x0003D66Au); if (sKk_03D502(m, r) < 0) return -1;  /* 0x03D666 jsr $3d502(pc) */
L_03D66A:
    r->a[7] += 4u; return 0;                                            /* 0x03D66A rts */
}

/* ROM 0x03D0D6: draw hitbox rectangles from A5+0x4300 list using palette/attr 0x3C. */
static int sKk_03D0D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = r->a[5] + 0x4300u;                                        /* 0x03D0D6 lea $4300(a5),a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_03D0E0;                  /* 0x03D0DA tst.w (a1); 0x03D0DC bpl $3d0e0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D0DE rts */
L_03D0E0:
    r->a[2] = rd32(m, r->a[1] + 0x4u);                                  /* 0x03D0E0 movea.l $4(a1),a2 */
    r->a[3] = rd32(m, r->a[1] + 0x8u);                                  /* 0x03D0E4 movea.l $8(a1),a3 */
    r->a[3] = rd32(m, r->a[3] + 0xCu);                                  /* 0x03D0E8 movea.l $c(a3),a3 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));               /* 0x03D0EC move.w $4(a2),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));               /* 0x03D0F0 move.w $8(a2),d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] + 0x616Au))); /* 0x03D0F4 sub.w $616a(a5),d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] + 0x616Eu))); /* 0x03D0F8 sub.w $616e(a5),d3 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x03D0FC move.w (a3)+,d7 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0xCu));               /* 0x03D0FE move.w $c(a2),d5 */
L_03D102:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x03D102 move.w (a3)+,d0 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x03D104 move.w (a3)+,d4 */
    if ((r->d[5] & 0x00000100u) != 0u) goto L_03D112;                   /* 0x03D106 btst #8,d5; 0x03D10A bne $3d112 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x03D10C neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D10E subq.w #1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[4])); /* 0x03D110 add.w d4,d0 */
L_03D112:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[4])); /* 0x03D112 sub.w d4,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x03D114 add.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D116 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                     /* 0x03D118 move.w d4,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03D11A addq.w #1,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x03D11C move.w (a3)+,d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x03D11E move.w (a3)+,d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[4])); /* 0x03D120 sub.w d4,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[3])); /* 0x03D122 add.w d3,d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D124 swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                     /* 0x03D126 move.w d4,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x03D128 addq.w #1,d1 */
    r->d[4] = 0x0000003Cu;                                              /* 0x03D12A moveq #$3c,d4 */
    push_long(m, r, 0x0003D130u); if (sKk_03D630(m, r) < 0) return -1;  /* 0x03D12C jsr $3d630(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x03D130 dbra d7,$3d102 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_03D102;                    /* dbra taken */
    r->a[1] = r->a[1] + 0xCu;                                           /* 0x03D134 lea $c(a1),a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_03D0E0;                  /* 0x03D138 tst.w (a1); 0x03D13A bpl $3d0e0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D13C rts */
}

/* ROM 0x03D13E: draw hurtbox rectangles from A5+0x40FC list using palette/attr 0x64. */
static int sKk_03D13E(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = r->a[5] + 0x40FCu;                                        /* 0x03D13E lea $40fc(a5),a1 */
    goto L_03D16C;                                                      /* 0x03D142 bra $3d16c */
L_03D144:
    r->a[1] = r->a[1] + 0x6u;                                           /* 0x03D144 lea $6(a1),a1 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[1])); r->a[1] += 2u;       /* 0x03D148 move.w (a1)+,d7 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x616Au));            /* 0x03D14A move.w $616a(a5),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[5] + 0x616Eu));            /* 0x03D14E move.w $616e(a5),d3 */
L_03D152:
    r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;                          /* 0x03D152 move.l (a1)+,d0 */
    r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;                          /* 0x03D154 move.l (a1)+,d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D156 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D158 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x03D15A sub.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[3])); /* 0x03D15C sub.w d3,d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D15E swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D160 swap d1 */
    r->d[4] = 0x00000064u;                                              /* 0x03D162 moveq #$64,d4 */
    push_long(m, r, 0x0003D168u); if (sKk_03D630(m, r) < 0) return -1;  /* 0x03D164 jsr $3d630(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x03D168 dbra d7,$3d152 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_03D152;                    /* dbra taken */
L_03D16C:
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_03D144;                  /* 0x03D16C tst.w (a1); 0x03D16E bpl $3d144 */
    r->a[7] += 4u; return 0;                                            /* 0x03D170 rts */
}

int Kk_03D0BC(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x4486u) & 0x02u) == 0u) goto L_03D0C8;       /* 0x03D0BC btst #1,$4486(a5); 0x03D0C2 beq $3d0c8 */
    push_long(m, r, 0x0003D0C8u); if (sKk_03D0D6(m, r) < 0) return -1;  /* 0x03D0C4 jsr $3d0d6(pc) */
L_03D0C8:
    if ((rd8(m, r->a[5] + 0x4486u) & 0x01u) == 0u) goto L_03D0D4;       /* 0x03D0C8 btst #0,$4486(a5); 0x03D0CE beq $3d0d4 */
    push_long(m, r, 0x0003D0D4u); if (sKk_03D13E(m, r) < 0) return -1;  /* 0x03D0D0 jsr $3d13e(pc) */
L_03D0D4:
    r->a[7] += 4u; return 0;                                            /* 0x03D0D4 rts */
}
