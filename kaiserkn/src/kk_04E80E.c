/* ROM 0x04E80E: 4 rising depth-scaled sprites (0x16-byte slots at A2+4), object handler: init, start timer 0x04E8EE and update 0x04E900 */
#include "kk_auto.h"

int Kk_04E80E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004E8EEu: goto L_04E8EE;
    default: goto L_04E80E;
    }

L_04E80E:
    wr16(m, r->a[2] - 0x4u, 0x005Cu);                                  /* 0x04E80E move.w #$5c, -$4(a2) */
    wr16(m, r->a[2], 0u);                                              /* 0x04E814 clr.w (a2) */
    wr8(m, r->a[2] + 0x2u, 0u);                                        /* 0x04E816 sf.b $2(a2) */
    wr8(m, r->a[2] + 0x2u, 0u);                                        /* 0x04E81A sf.b $2(a2) */
    r->d[7] = 3u;                                                      /* 0x04E81E moveq #$3, d7 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04E820 moveq #$ff, d0 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E822 lea.l $4(a2), a4 */
L_04E826:
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E826 move.w d0, (a4) */
    wr16(m, r->a[4] + 0xEu, 0x0F28u);                                  /* 0x04E828 move.w #$f28, $e(a4) */
    r->a[4] += 0x16u;                                                  /* 0x04E82E lea.l $16(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E832 dbra d7, $4e826 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E826;
L_04E836:
    wr8(m, r->a[2] + 0x2u, 0x04u);                                     /* 0x04E836 move.b #$4, $2(a2) */
L_04E83C:
    r->d[0] = 3u;                                                      /* 0x04E83C moveq #$3, d0 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E83E lea.l $4(a2), a4 */
L_04E842:
    if ((int16_t)rd16(m, r->a[4]) < 0) goto L_04E852;                  /* 0x04E842..0x04E844 tst.w (a4) ; bmi.b $4e852 */
    r->a[4] += 0x16u;                                                  /* 0x04E846 lea.l $16(a4), a4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x04E84A dbra d0, $4e842 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04E842;
    goto L_04E8CC;                                                     /* 0x04E84E bra.w $4e8cc */
L_04E852:
    wr16(m, r->a[4], 0u);                                              /* 0x04E852 clr.w (a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x5E9Au));                /* 0x04E854 move.w $5e9a(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x001Fu)); /* 0x04E858 andi.w #$1f, d2 */
    if ((rd8(m, r->a[2] + 0x2u) & 0x1u) == 0u) goto L_04E868;          /* 0x04E85C..0x04E862 btst.b #$0, $2(a2) ; beq.b $4e868 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0060u)); /* 0x04E864 addi.w #$60, d2 */
L_04E868:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0100u)); /* 0x04E868 addi.w #$100, d2 */
    wr16(m, r->a[4] + 0x2u, (uint16_t)r->d[2]);                        /* 0x04E86C move.w d2, $2(a4) */
    r->d[2] = (uint32_t)((int32_t)-176 * (int32_t)(int16_t)r->d[2]);   /* 0x04E870 muls.w #$ff50, d2 */
    r->d[2] -= 0x00017000u;                                            /* 0x04E874 subi.l #$17000, d2 */
    wr32(m, r->a[4] + 0x4u, r->d[2]);                                  /* 0x04E87A move.l d2, $4(a4) */
    r->d[0] = rd32(m, a5 + 0x5E9Au);                                   /* 0x04E87E move.l $5e9a(a5), d0 */
    r->d[0] &= 0x00001FFFu;                                            /* 0x04E882 andi.l #$1fff, d0 */
    r->d[0] += 0x00004000u;                                            /* 0x04E888 addi.l #$4000, d0 */
    wr32(m, r->a[4] + 0x8u, r->d[0]);                                  /* 0x04E88E move.l d0, $8(a4) */
    wr16(m, r->a[4] + 0x10u, 0x0500u);                                 /* 0x04E892 move.w #$500, $10(a4) */
    wr16(m, r->a[4] + 0x12u, 0xFE00u);                                 /* 0x04E898 move.w #$fe00, $12(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Au));                /* 0x04E89E move.w $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x04E8A2 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x002Cu)); /* 0x04E8A6 addi.w #$2c, d0 */
    wr16(m, r->a[4] + 0x14u, (uint16_t)r->d[0]);                       /* 0x04E8AA move.w d0, $14(a4) */
    wr16(m, r->a[4] + 0xEu, 0x0F28u);                                  /* 0x04E8AE move.w #$f28, $e(a4) */
    r->d[0] = 0x00010000u;                                             /* 0x04E8B4 move.l #$10000, d0 */
    if (rd16(m, r->a[4] + 0x2u) == 0u) return -1; /* zero divide exception */ /* 0x04E8BA divs.w $2(a4), d0 */ /* a zero divide is an endless trap of the game */
    {
        const int32_t n = (int32_t)r->d[0], q = n / (int16_t)rd16(m, r->a[4] + 0x2u);
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)rd16(m, r->a[4] + 0x2u)) << 16) | (uint16_t)q;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04E8BE neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E8C0 addi.w #$100, d0 */
    wr8(m, r->a[4] + 0xCu, (uint8_t)r->d[0]);                          /* 0x04E8C4 move.b d0, $c(a4) */
    wr8(m, r->a[4] + 0xDu, (uint8_t)r->d[0]);                          /* 0x04E8C8 move.b d0, $d(a4) */
L_04E8CC:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E9Bu));                /* 0x04E8CC move.w $5e9b(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01FFu)); /* 0x04E8D0 andi.w #$1ff, d0 */
    if ((rd8(m, r->a[2] + 0x2u) & 0x1u) == 0u) goto L_04E8E0;          /* 0x04E8D4..0x04E8DA btst.b #$0, $2(a2) ; beq.b $4e8e0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x007Fu)); /* 0x04E8DC andi.w #$7f, d0 */
L_04E8E0:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Fu)); /* 0x04E8E0 addi.w #$f, d0 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                               /* 0x04E8E4 move.w d0, (a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004E8EEu);                              /* 0x04E8E6 move.l #$4e8ee, -$c(a2) */
L_04E8EE:
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 0x0001u));          /* 0x04E8EE..0x04E8F0 subq.w #$1, (a2) ; bpl.w $4e900 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_04E900;
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) - 0x01u)); /* 0x04E8F4..0x04E8F8 subq.b #$1, $2(a2) ; bpl.w $4e83c */
    if ((int8_t)rd8(m, r->a[2] + 0x2u) >= 0) goto L_04E83C;
    goto L_04E836;                                                     /* 0x04E8FC bra.w $4e836 */
L_04E900:
    r->d[7] = 3u;                                                      /* 0x04E900 moveq #$3, d7 */
    r->a[4] = r->a[2] + 0x4u;                                          /* 0x04E902 lea.l $4(a2), a4 */
L_04E906:
    if ((int16_t)rd16(m, r->a[4]) < 0) goto L_04E992;                  /* 0x04E906..0x04E908 tst.w (a4) ; bmi.w $4e992 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_04E98A;            /* 0x04E90C..0x04E912 btst.b #$0, $13a9(a5) ; bne.b $4e98a */
    if ((int16_t)rd16(m, r->a[4] + 0x14u) < 0) goto L_04E940;          /* 0x04E914..0x04E918 tst.w $14(a4) ; bmi.b $4e940 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));             /* 0x04E91A move.w $10(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0008u)); /* 0x04E91E subq.w #$8, d1 */
    wr16(m, r->a[4] + 0x10u, (uint16_t)r->d[1]);                       /* 0x04E920 move.w d1, $10(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E924 ext.l d1 */
    wr32(m, r->a[4] + 0x4u, rd32(m, r->a[4] + 0x4u) + r->d[1]);        /* 0x04E926 add.l d1, $4(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x12u));             /* 0x04E92A move.w $12(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0008u)); /* 0x04E92E addq.w #$8, d1 */
    wr16(m, r->a[4] + 0x12u, (uint16_t)r->d[1]);                       /* 0x04E930 move.w d1, $12(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E934 ext.l d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[1]);        /* 0x04E936 add.l d1, $8(a4) */
    wr16(m, r->a[4] + 0x14u, (uint16_t)(rd16(m, r->a[4] + 0x14u) - 0x0001u)); /* 0x04E93A subq.w #$1, $14(a4) */
    goto L_04E96C;                                                     /* 0x04E93E bra.b $4e96c */
L_04E940:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));             /* 0x04E940 move.w $10(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0008u)); /* 0x04E944 addq.w #$8, d1 */
    wr16(m, r->a[4] + 0x10u, (uint16_t)r->d[1]);                       /* 0x04E946 move.w d1, $10(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E94A ext.l d1 */
    wr32(m, r->a[4] + 0x4u, rd32(m, r->a[4] + 0x4u) + r->d[1]);        /* 0x04E94C add.l d1, $4(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x12u));             /* 0x04E950 move.w $12(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x000Au)); /* 0x04E954 addi.w #$a, d1 */
    if ((int16_t)r->d[1] <= 384) goto L_04E962;                        /* 0x04E958..0x04E95C cmpi.w #$180, d1 ; ble.b $4e962 */
    r->d[1] = set_word(r->d[1], 0x0180u);                              /* 0x04E95E move.w #$180, d1 */
L_04E962:
    wr16(m, r->a[4] + 0x12u, (uint16_t)r->d[1]);                       /* 0x04E962 move.w d1, $12(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E966 ext.l d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[1]);        /* 0x04E968 add.l d1, $8(a4) */
L_04E96C:
    if ((int16_t)rd16(m, r->a[4] + 0x14u) >= 0) goto L_04E98A;         /* 0x04E96C..0x04E970 tst.w $14(a4) ; bpl.b $4e98a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x04E972 move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0040u)); /* 0x04E974 addi.w #$40, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x04E978 andi.w #$3ff, d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);                               /* 0x04E97C move.w d0, (a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));   /* 0x04E97E lsr.w #$8, d0 */
    wr16(m, r->a[4] + 0xEu, rd16(m, 0x0004E99Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04E980 move.w $4e99c(pc, d0.w), $e(a4) */
    ;                                                                  /* 0x04E986 nop  */
    ;                                                                  /* 0x04E988 nop  */
L_04E98A:
    r->d[5] = set_word(r->d[5], 0x02B8u);                              /* 0x04E98A move.w #$2b8, d5 */
    push_long(m, r, 0x0004E992u);                                      /* 0x04E98E jsr $4e9a4(pc) */
    if (Kk_04E9A4(m, r) < 0) return -1;
L_04E992:
    r->a[4] += 0x16u;                                                  /* 0x04E992 lea.l $16(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04E996 dbra d7, $4e906 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04E906;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E99A rts  */
    return 0;
}
