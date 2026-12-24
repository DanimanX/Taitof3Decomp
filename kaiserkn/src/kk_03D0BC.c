/* ROM 0x03D0BC: render debug hitboxes (A5+0x4300 if A5+0x4486 bit 1) and hurtboxes (A5+0x40FC if bit 0). */
#include "kk_auto.h"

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
    push_long(m, r, 0x0003D66Au); if (Kk_03D502(m, r) < 0) return -1;  /* 0x03D666 jsr $3d502(pc) */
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

int Kk_03D0BC(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x4486u) & 0x02u) == 0u) goto L_03D0C8;       /* 0x03D0BC btst #1,$4486(a5); 0x03D0C2 beq $3d0c8 */
    push_long(m, r, 0x0003D0C8u); if (sKk_03D0D6(m, r) < 0) return -1;  /* 0x03D0C4 jsr $3d0d6(pc) */
L_03D0C8:
    if ((rd8(m, r->a[5] + 0x4486u) & 0x01u) == 0u) goto L_03D0D4;       /* 0x03D0C8 btst #0,$4486(a5); 0x03D0CE beq $3d0d4 */
    push_long(m, r, 0x0003D0D4u); if ((r->pc = 0x03D13Eu, Kk_03D13E(m, r)) < 0) return -1;  /* 0x03D0D0 jsr $3d13e(pc) */
L_03D0D4:
    r->a[7] += 4u; return 0;                                            /* 0x03D0D4 rts */
}
