/* ROM 0x056CE4: initialize or step the scrolling text writer at A5+0x670E, writing tiles to GFX RAM 0x61C442 and stepping overlay animation slots via 0x05C496. */
#include "kk_auto.h"

/* ROM 0x05C496: start (D0.l < 0) or step (D0.l >= 0) overlay tile-cycle animation slots indexed by table 0x05C688. */
static void sKk_05C496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    push_long(m, r, a3);                                           /* 0x05C496 movem.l a0-a3, -(a7) */
    push_long(m, r, a2);
    push_long(m, r, a1);
    push_long(m, r, a0);

    if ((int32_t)d0 < 0) {                                         /* 0x05C49A tst.l d0 ; 0x05C49C bmi.w $5c512 */
        if ((uint16_t)d1 == 0x1010u) {                             /* 0x05C512 cmpi.w #$1010, d1 */
            if ((int16_t)d0 < 0) {                                 /* 0x05C51A tst.w d0 ; 0x05C51C bmi.w $5c53e */
                a2 = 0x0005C674u;                                  /* 0x05C53E lea.l $5c674(pc), a2 */
            } else {
                a2 = 0x0005C67Fu;                                  /* 0x05C546 lea.l $5c67f(pc), a2 */
            }
        } else {
            if ((int16_t)d0 < 0) {                                 /* 0x05C524 tst.w d0 ; 0x05C526 bmi.w $5c52e */
                a2 = 0x0005C662u;                                  /* 0x05C52E lea.l $5c662(pc), a2 */
            } else {
                a2 = 0x0005C66Bu;                                  /* 0x05C536 lea.l $5c66b(pc), a2 */
            }
        }
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x00FFu);        /* 0x05C54E andi.w #$ff, d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 2);   /* 0x05C552..0x05C554 add.w d0,d0 x2 */
        a1 = 0x0005C688u;                                          /* 0x05C556 lea.l $5c688.l, a1 */
        a1 = rd32(m, a1 + (int32_t)(int16_t)d0);                   /* 0x05C55C movea.l (a1, d0.w), a1 */
        wr8(m, a1, 1u);                                            /* 0x05C560 move.b #$1, (a1) */
        wr32(m, a1 + 8u, a0);                                      /* 0x05C564 move.l a0, $8(a1) */
        wr32(m, a1 + 4u, a2);                                      /* 0x05C568 move.l a2, $4(a1) */
    } else {
        uint16_t cnt;
        a1 = 0x0005C688u;                                          /* 0x05C4AA lea.l $5c688(pc), a1 */
        if ((uint16_t)d1 == 0x1010u) {                             /* 0x05C4AE cmpi.w #$1010, d1 */
            cnt = 0x0009u;                                         /* 0x05C4B6 move.w #$9, d0 */
        } else {
            cnt = 0x0013u;                                         /* 0x05C4BE move.w #$13, d0 */
        }
        for (;;) {
            a0 = rd32(m, a1);                                      /* 0x05C4C2 movea.l (a1), a0 */
            if (rd32(m, a0) != 0u) {                               /* 0x05C4C4 tst.l (a0) ; 0x05C4C6 beq.w $5c4fe */
                if ((int8_t)rd8(m, a0) >= 1) {                     /* 0x05C4CA cmpi.b #$1, (a0) ; 0x05C4CE blt.w $5c4fc */
                    a2 = rd32(m, a0 + 4u);                         /* 0x05C4D2 movea.l $4(a0), a2 */
                    a3 = rd32(m, a0 + 8u);                         /* 0x05C4D6 movea.l $8(a0), a3 */
                    if ((uint16_t)d1 == 0x1010u) {                 /* 0x05C4DA cmpi.w #$1010, d1 */
                        wr8(m, a3, rd8(m, a2));                    /* 0x05C4E2 move.b (a2), (a3) */
                    } else {
                        wr8(m, a3 + 1u, rd8(m, a2));               /* 0x05C4E8 move.b (a2), $1(a3) */
                    }
                    a2 += 1u;                                      /* 0x05C4EC addq.w #$1, a2 */
                    if (rd8(m, a2) == 0u) {                        /* 0x05C4EE tst.b (a2) ; 0x05C4F0 beq.w $5c508 */
                        wr32(m, a0, 0u);                           /* 0x05C508 move.l #$0, (a0) */
                    } else {
                        wr32(m, a0 + 4u, a2);                      /* 0x05C4F4 move.l a2, $4(a0) */
                        wr8(m, a0, 1u);                            /* 0x05C4F8 move.b #$0,(a0) ; 0x05C4FC addq.b #$1,(a0) */
                    }
                } else {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u));        /* 0x05C4FC addq.b #$1, (a0) */
                }
            }
            a1 += 4u;                                              /* 0x05C4FE addq.w #$4, a1 */
            cnt = (uint16_t)(cnt - 1u);                            /* 0x05C500 dbra d0, $5c4c2 */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        d0 = (d0 & 0xFFFF0000u) | cnt;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x05C4A4 movem.l (a7)+, a0-a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;                                                /* pop a0-a3 + 0x05C4A8 rts */
}

int Kk_056CE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0, a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];

    push_long(m, r, r->a[3]);                                      /* 0x056CE4 movem.l d1-d4/a0-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    if ((int16_t)d0 < 0) {                                         /* 0x056CE8 tst.w d0 ; 0x056CEA bmi.w $56e58 */
        /* 0x056E58 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x7EA8u, 0u);                                 /* 0x056E58 move.l #$0, -$7ea8(a5) */
        wr32(m, a5 - 0x7EACu, 0u);                                 /* 0x056E60 move.l #$0, -$7eac(a5) */
        a0 = a5 + 0x670Eu;                                         /* 0x056E68 lea.l $670e(a5), a0 */
        a1 = 0x00056EA8u;                                          /* 0x056E6C lea.l $56ea8(pc), a1 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x00FFu);        /* 0x056E70 andi.w #$ff, d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3);   /* 0x056E74..0x056E78 add.w d0,d0 x3 */
        wr32(m, a0, rd32(m, a1 + (int32_t)(int16_t)d0));           /* 0x056E7A move.l (a1, d0.w), (a0) */
        wr32(m, a0 + 0x12u, rd32(m, a1 + (int32_t)(int16_t)d0 + 4)); /* 0x056E7E move.l $4(a1, d0.w), $12(a0) */
        wr16(m, a0 + 6u, 0xD100u);                                 /* 0x056E84 move.w #$d100, $6(a0) */
        wr32(m, a0 + 8u, 0x0061C442u);                             /* 0x056E8A move.l #$61c442, $8(a0) */
        wr16(m, a0 + 0x0Cu, 0u);                                   /* 0x056E92 move.w #$0, $c(a0) */
        wr8(m, a0 + 0x0Eu, 0u);                                    /* 0x056E98 move.b #$0, $e(a0) */
        wr8(m, a0 + 4u, 2u);                                       /* 0x056E9E move.b #$2, $4(a0) */
        r->d[0] = d0;
        goto L_56D04;                                              /* 0x056EA4 bra.w $56d04 */
    }

    a0 = a5 + 0x670Eu;                                             /* 0x056D0A lea.l $670e(a5), a0 */
    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x056D0E tst.l (a0) ; 0x056D10 bmi.w $56df8 */
        goto L_56DF8;
    }
    d0 = 0u;                                                       /* 0x056D14 moveq #$0, d0 */
    d1 = 0u;                                                       /* 0x056D16 moveq #$0, d1 */
    if (rd16(m, a5 - 0x1E96u) != 0u) {                             /* 0x056D18 tst.w -$1e96(a5) ; 0x056D1C beq.b $56d2a */
        if ((int16_t)rd16(m, a0 + 4u) < 1) {                       /* 0x056D1E cmpi.w #$1, $4(a0) ; 0x056D24 bge.b $56d36 */
            goto L_56DAA;                                          /* 0x056D26 bra.w $56daa */
        }
    } else {
        if ((int16_t)rd16(m, a0 + 4u) < 2) {                       /* 0x056D2A cmpi.w #$2, $4(a0) ; 0x056D30 bge.b $56d36 */
            goto L_56DAA;                                          /* 0x056D32 bra.w $56daa */
        }
    }

L_56D36:
    a2 = rd32(m, a0);                                              /* 0x056D36 movea.l (a0), a2 */
    if (rd8(m, a2) == 0u) {                                        /* 0x056D38 tst.b (a2) ; 0x056D3A beq.w $56dbc */
        wr32(m, a0, rd32(m, a0) + 1u);                             /* 0x056DBC addq.l #$1, (a0) */
        a1 = rd32(m, a0);                                          /* 0x056DBE movea.l (a0), a1 */
        if (rd8(m, a1) == 0u) {                                    /* 0x056DC0 tst.b (a1) ; 0x056DC2 beq.w $56df8 */
            goto L_56DF8;
        }
        {
            uint16_t cnt = rd16(m, a0 + 0x0Cu);                    /* 0x056DC6 move.w $c(a0), d0 */
            uint16_t off = 0u;                                     /* 0x056DCA moveq #$0, d1 */
            do {
                off = (uint16_t)(off + 0x0080u);                   /* 0x056DCC addi.w #$80, d1 */
                cnt = (uint16_t)(cnt - 1u);                        /* 0x056DD0 dbra d0, $56dcc */
            } while (cnt != 0xFFFFu);
            d0 = (d0 & 0xFFFF0000u) | cnt;
            d1 = (d1 & 0xFFFF0000u) | off;
            a1 = (uint32_t)(0x0061C442 - (int32_t)(int16_t)off);   /* 0x056DD4..0x056DDA */
        }
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + 1u)); /* 0x056DDC addq.w #$1, $c(a0) */
        if ((int16_t)rd16(m, a0 + 0x0Cu) >= 6) {                   /* 0x056DE0 cmpi.w #$6, $c(a0) ; 0x056DE6 bge.w $56e06 */
            /* 0x056E06 (no capture reaches it yet, not counted): page-wait loop with jsr $a86 */
            return -1;
        }
        wr32(m, a0 + 8u, a1);                                      /* 0x056DEA move.l a1, $8(a0) */
        wr16(m, a0 + 4u, 0u);                                      /* 0x056DEE move.w #$0, $4(a0) */
        goto L_56D36;                                              /* 0x056DF4 bra.w $56d36 */
    }

    d0 = 0u;                                                       /* 0x056D3E moveq #$0, d0 */
    {
        uint8_t ch = rd8(m, a2);                                   /* 0x056D40 move.b (a2), d0 */
        if (ch == 0x25u) {                                         /* 0x056D42 cmpi.b #$25, d0 ; 0x056D46 bne.b $56d4c */
            ch = 0x27u;                                            /* 0x056D48 move.b #$27, d0 */
        }
        d0 = ch;
    }
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a0 + 6u) & 0xFF00u); /* 0x056D4C..0x056D50 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x056D54 add.w d1, d0 */
    a1 = rd32(m, a0 + 8u);                                         /* 0x056D56 movea.l $8(a0), a1 */
    wr16(m, a1, (uint16_t)d0);                                     /* 0x056D5A move.w d0, (a1) */
    wr32(m, a0 + 0x12u, rd32(m, a0 + 0x12u) + 1u);                 /* 0x056D5C addq.l #$1, $12(a0) */
    a1 -= 2u;                                                      /* 0x056D60 subq.l #$2, a1 */
    wr32(m, a0 + 8u, a1);                                          /* 0x056D62 move.l a1, $8(a0) */
    wr32(m, a0, rd32(m, a0) + 1u);                                 /* 0x056D66 addq.l #$1, (a0) */
    a2 = rd32(m, a0 + 0x12u);                                      /* 0x056D68 movea.l $12(a0), a2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)rd8(m, a2);                /* 0x056D6C..0x056D6E */
    wr16(m, a0 + 4u, 0u);                                          /* 0x056D72 move.w #$0, $4(a0) */
    push_long(m, r, a0);                                           /* 0x056D78 movem.l a0, -(a7) */
    d0 = 0x80008000u | (uint32_t)rd8(m, a0 + 0x0Eu);               /* 0x056D7C..0x056D82 */
    d1 = (d1 & 0xFFFF0000u) | 0x1010u;                             /* 0x056D86 move.w #$1010, d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a1 + 2u;                                             /* 0x056D8A..0x056D8C */
    r->a[1] = a1;
    r->a[2] = a2;
    push_long(m, r, 0x00056D94u);                                  /* 0x056D8E jsr $5c496.l */
    sKk_05C496(m, r);
    a0 = rd32(m, r->a[7]);                                         /* 0x056D94 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    d0 = r->d[0];
    d1 = r->d[1];
    wr8(m, a0 + 0x0Eu, (uint8_t)(rd8(m, a0 + 0x0Eu) + 1u));        /* 0x056D96 addq.b #$1, $e(a0) */
    if (rd8(m, a0 + 0x0Eu) == 0x0Au) {                             /* 0x056D9A cmpi.b #$a, $e(a0) ; 0x056DA0 bne.w $56daa */
        wr8(m, a0 + 0x0Eu, 0u);                                    /* 0x056DA4 move.b #$0, $e(a0) */
    }

L_56DAA:
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x056DAA addq.w #$1, $4(a0) */
    a3 = rd32(m, a0 + 0x12u);                                      /* 0x056DAE movea.l $12(a0), a3 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)rd8(m, a3);                /* 0x056DB2..0x056DB4 */
    r->d[0] = d0;
    goto L_56CF2;                                                  /* 0x056DB8 bra.w $56cf2 */

L_56DF8:
    wr32(m, a0, 0xFFFFFFFFu);                                      /* 0x056DF8 move.l #$ffffffff, (a0) */
    d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;                             /* 0x056DFE move.w #$ffff, d0 */
    r->d[0] = d0;

L_56CF2:
    push_long(m, r, r->d[0]);                                      /* 0x056CF2 movem.l d0, -(a7) */
    r->d[0] = 0u;                                                  /* 0x056CF6 moveq #$0, d0 */
    r->d[1] = (d1 & 0xFFFF0000u) | 0x1010u;                        /* 0x056CF8 move.w #$1010, d1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x00056D00u);                                  /* 0x056CFC jsr $5c496(pc) */
    sKk_05C496(m, r);
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x056D00 movem.l (a7)+, d0 */
    r->a[7] += 4u;

L_56D04:
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x056D04 movem.l (a7)+, d1-d4/a0-a3 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 36u;                                                /* pop d1-d4/a0-a3 + 0x056D08 rts */
    return 0;
}
