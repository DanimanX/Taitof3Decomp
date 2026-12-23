/* ROM 0x04E6FE: 7 falling depth-scaled sprites (0x14-byte slots at A2+4), object handler: when all are off, start the seven of the table 0x04E768; then the respawn timer 0x04E6E8 / 0x04E63A and the update of 0x04E7AE.
 * DATA 0x04E768-0x04E7AD: 7 start records of 10 bytes (x.w, y.w, depth.w, speed.l) read through a3 at 0x04E728-0x04E740 */
#include "kk_auto.h"

int Kk_04E6FE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004E612u: goto L_04E612;
    case 0x0004E63Au: goto L_04E63A;
    case 0x0004E6E8u: goto L_04E6E8;
    default: goto L_04E6FE;
    }

L_04E612:
    wr16(m, r->a[2] - 0x4u, 0x0090u);                                  /* 0x04E612 move.w #$90, -$4(a2) */
    wr16(m, r->a[2], 0u);                                              /* 0x04E618 clr.w (a2) */
    wr8(m, r->a[2] + 0x2u, 0u);                                        /* 0x04E61A sf.b $2(a2) */
    wr8(m, r->a[2] + 0x2u, 0u);                                        /* 0x04E61E sf.b $2(a2) */
    r->d[7] = 6u;                                                      /* 0x04E622 moveq #$6, d7 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04E624 moveq #$ff, d0 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E626 lea.l $4(a2), a4 */
L_04E62A:
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E62A move.w d0, (a4) */
    wr16(m, r->a[4] + 0xEu, 0x0F3Cu);                                  /* 0x04E62C move.w #$f3c, $e(a4) */
    r->a[4] += 0x14u;                                                  /* 0x04E632 lea.l $14(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E636 dbra d7, $4e62a */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E62A;
L_04E63A:
    wr8(m, r->a[2] + 0x2u, 0x0Bu);                                     /* 0x04E63A move.b #$b, $2(a2) */
L_04E640:
    r->d[0] = 6u;                                                      /* 0x04E640 moveq #$6, d0 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E642 lea.l $4(a2), a4 */
L_04E646:
    if ((int16_t)rd16(m, r->a[4]) < 0) goto L_04E656;                  /* 0x04E646..0x04E648 tst.w (a4) ; bmi.b $4e656 */
    r->a[4] += 0x14u;                                                  /* 0x04E64A lea.l $14(a4), a4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x04E64E dbra d0, $4e646 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04E646;
    goto L_04E6C8;                                                     /* 0x04E652 bra.w $4e6c8 */
L_04E656:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Au));                /* 0x04E656 move.w $5e9a(a5), d0 */
    { const uint16_t v = (uint16_t)r->d[0]; const uint32_t n = r->d[7] & 15u; r->d[0] = set_word(r->d[0], (uint16_t)((v >> n) | (v << ((16u - n) & 15u)))); } /* 0x04E65A ror.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x04E65C andi.w #$3ff, d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E660 move.w d0, (a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x5E9Cu));                /* 0x04E662 move.w $5e9c(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x00FFu)); /* 0x04E666 andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x01C0u)); /* 0x04E66A addi.w #$1c0, d2 */
    wr16(m, r->a[4] + 0x2u, (uint16_t)r->d[2]);                        /* 0x04E66E move.w d2, $2(a4) */
    r->d[2] = (uint32_t)((int32_t)176 * (int32_t)(int16_t)r->d[2]);    /* 0x04E672 muls.w #$b0, d2 */
    r->d[2] += 0x00017000u;                                            /* 0x04E676 addi.l #$17000, d2 */
    wr32(m, r->a[4] + 0x4u, r->d[2]);                                  /* 0x04E67C move.l d2, $4(a4) */
    r->d[0] = rd32(m, a5 + 0x5E9Au);                                   /* 0x04E680 move.l $5e9a(a5), d0 */
    r->d[0] &= 0x0000FFFFu;                                            /* 0x04E684 andi.l #$ffff, d0 */
    r->d[1] = r->d[0];                                                 /* 0x04E68A move.l d0, d1 */
    r->d[1] = (uint32_t)(r->d[1] >> 2);                                /* 0x04E68C lsr.l #$2, d1 */
    r->d[0] -= r->d[1];                                                /* 0x04E68E sub.l d1, d0 */
    r->d[0] -= 0x00004000u;                                            /* 0x04E690 subi.l #$4000, d0 */
    wr32(m, r->a[4] + 0x8u, r->d[0]);                                  /* 0x04E696 move.l d0, $8(a4) */
    wr16(m, r->a[4] + 0x10u, 0xFB40u);                                 /* 0x04E69A move.w #$fb40, $10(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Au));                /* 0x04E6A0 move.w $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x04E6A4 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x04E6A8 addi.w #$80, d0 */
    wr16(m, r->a[4] + 0x12u, (uint16_t)r->d[0]);                       /* 0x04E6AC move.w d0, $12(a4) */
    r->d[0] = 0x0001C000u;                                             /* 0x04E6B0 move.l #$1c000, d0 */
    if (rd16(m, r->a[4] + 0x2u) == 0u) return -1; /* zero divide exception */ /* 0x04E6B6 divs.w $2(a4), d0 */ /* a zero divide is an endless trap of the game */
    {
        const int32_t n = (int32_t)r->d[0], q = n / (int16_t)rd16(m, r->a[4] + 0x2u);
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)rd16(m, r->a[4] + 0x2u)) << 16) | (uint16_t)q;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04E6BA neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E6BC addi.w #$100, d0 */
    wr8(m, r->a[4] + 0xCu, (uint8_t)r->d[0]);                          /* 0x04E6C0 move.b d0, $c(a4) */
    wr8(m, r->a[4] + 0xDu, (uint8_t)r->d[0]);                          /* 0x04E6C4 move.b d0, $d(a4) */
L_04E6C8:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Bu));                /* 0x04E6C8 move.w $5e9b(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x04E6CC andi.w #$ff, d0 */
    if ((rd8(m, r->a[2] + 0x2u) & 0x1u) == 0u) goto L_04E6DC;          /* 0x04E6D0..0x04E6D6 btst.b #$0, $2(a2) ; beq.b $4e6dc */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x001Fu)); /* 0x04E6D8 andi.w #$1f, d0 */
L_04E6DC:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x04E6DC addq.w #$8, d0 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                               /* 0x04E6DE move.w d0, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004E6E8u);                              /* 0x04E6E0 move.l #$4e6e8, -$c(a2) */
L_04E6E8:
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04E6E8..0x04E6EA subq.w #$1, (a2) ; bpl.w $4e7ae */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04E7AE;
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) - 0x01u)); /* 0x04E6EE..0x04E6F2 subq.b #$1, $2(a2) ; bpl.w $4e640 */
    if ((int8_t)rd8(m, r->a[2] + 0x2u) >= 0) goto L_04E640;
    wr32(m, r->a[2] - 0xCu, 0x0004E6FEu);                              /* 0x04E6F6 move.l #$4e6fe, -$c(a2) */
L_04E6FE:
    r->d[7] = 6u;                                                      /* 0x04E6FE moveq #$6, d7 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E700 lea.l $4(a2), a4 */
L_04E704:
    if ((int16_t)rd16(m, r->a[4]) >= 0) goto L_04E7AE;                 /* 0x04E704..0x04E706 tst.w (a4) ; bpl.w $4e7ae */
    r->a[4] += 0x14u;                                                  /* 0x04E70A lea.l $14(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E70E dbra d7, $4e704 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E704;
    r->d[7] = 6u;                                                      /* 0x04E712 moveq #$6, d7 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E714 lea.l $4(a2), a4 */
    r->a[3] = 0x0004E768u;                                             /* 0x04E718 lea.l $4e768(pc), a3 */
L_04E71C:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Au));                /* 0x04E71C move.w $5e9a(a5), d0 */
    { const uint16_t v = (uint16_t)r->d[0]; const uint32_t n = r->d[7] & 15u; r->d[0] = set_word(r->d[0], (uint16_t)((v >> n) | (v << ((16u - n) & 15u)))); } /* 0x04E720 ror.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x04E722 andi.w #$3ff, d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E726 move.w d0, (a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x04E728 move.w (a3)+, d0 */
    r->a[3] += 2u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x04E72A ext.l d0 */
    r->d[0] = (uint32_t)(r->d[0] << 8);                                /* 0x04E72C asl.l #$8, d0 */
    wr32(m, r->a[4] + 0x4u, r->d[0]);                                  /* 0x04E72E move.l d0, $4(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x04E732 move.w (a3)+, d0 */
    r->a[3] += 2u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x04E734 ext.l d0 */
    r->d[0] = (uint32_t)(r->d[0] << 8);                                /* 0x04E736 asl.l #$8, d0 */
    wr32(m, r->a[4] + 0x8u, r->d[0]);                                  /* 0x04E738 move.l d0, $8(a4) */
    wr16(m, r->a[4] + 0x2u, rd16(m, r->a[3]));                         /* 0x04E73C move.w (a3)+, $2(a4) */
    r->a[3] += 2u;
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[3]));                        /* 0x04E740 move.l (a3)+, $10(a4) */
    r->a[3] += 4u;
    r->d[0] = 0x0001C000u;                                             /* 0x04E744 move.l #$1c000, d0 */
    if (rd16(m, r->a[4] + 0x2u) == 0u) return -1; /* zero divide exception */ /* 0x04E74A divs.w $2(a4), d0 */ /* a zero divide is an endless trap of the game */
    {
        const int32_t n = (int32_t)r->d[0], q = n / (int16_t)rd16(m, r->a[4] + 0x2u);
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)rd16(m, r->a[4] + 0x2u)) << 16) | (uint16_t)q;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04E74E neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E750 addi.w #$100, d0 */
    wr8(m, r->a[4] + 0xCu, (uint8_t)r->d[0]);                          /* 0x04E754 move.b d0, $c(a4) */
    wr8(m, r->a[4] + 0xDu, (uint8_t)r->d[0]);                          /* 0x04E758 move.b d0, $d(a4) */
    r->a[4] += 0x14u;                                                  /* 0x04E75C lea.l $14(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E760 dbra d7, $4e71c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E71C;
    goto L_04E63A;                                                     /* 0x04E764 bra.w $4e63a */
L_04E7AE:
    r->d[7] = 6u;                                                      /* 0x04E7AE moveq #$6, d7 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E7B0 lea.l $4(a2), a4 */
L_04E7B4:
    if ((int16_t)rd16(m, r->a[4]) < 0) goto L_04E7FC;                  /* 0x04E7B4..0x04E7B6 tst.w (a4) ; bmi.w $4e7fc */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04E7F4;            /* 0x04E7BA..0x04E7C0 btst.b #$0, $13a9(a5) ; bne.b $4e7f4 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));             /* 0x04E7C2 move.w $10(a4), d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E7C6 ext.l d1 */
    wr32(m, r->a[4] + 0x4u, rd32(m, r->a[4] + 0x4u) + r->d[1]);        /* 0x04E7C8 add.l d1, $4(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x12u));             /* 0x04E7CC move.w $12(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0004u)); /* 0x04E7D0 addq.w #$4, d1 */
    wr16(m, r->a[4] + 0x12u, (uint16_t)r->d[1]);                       /* 0x04E7D2 move.w d1, $12(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E7D6 ext.l d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[1]);        /* 0x04E7D8 add.l d1, $8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x04E7DC move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0050u)); /* 0x04E7DE addi.w #$50, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x04E7E2 andi.w #$3ff, d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E7E6 move.w d0, (a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));   /* 0x04E7E8 lsr.w #$8, d0 */
    wr16(m, r->a[4] + 0xEu, rd16(m, 0x0004E806u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04E7EA move.w $4e806(pc, d0.w), $e(a4) */
    ;                                                                  /* 0x04E7F0 nop  */
    ;                                                                  /* 0x04E7F2 nop  */
L_04E7F4:
    r->d[5] = set_word(r->d[5], 0x03F0u);                              /* 0x04E7F4 move.w #$3f0, d5 */
    push_long(m, r, 0x0004E7FCu);                                      /* 0x04E7F8 jsr $4e9aa(pc) */
    if (Kk_04E9AA(m, r) < 0) return -1;
L_04E7FC:
    r->a[4] += 0x14u;                                                  /* 0x04E7FC lea.l $14(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E800 dbra d7, $4e7b4 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E7B4;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E804 rts  */
    return 0;
}
