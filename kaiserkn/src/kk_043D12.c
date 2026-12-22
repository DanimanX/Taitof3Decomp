/* ROM 0x043D12, 0x043E3C: build one stage line-scroll band table (A4 header: word mode, word row base d6, word
   count-1 d7, then entries {long position, word divisor, word index}): each entry's screen row
   (pos - camera A5+0x45C4) / div + 0x70 is clamped to 0..0xDF and the rows between consecutive entries are
   filled at 0x41A004 (row value), +0x1C4 (ROM table 0x0439F8[index]) and +0x388 (index byte). Two mirror
   variants chosen by A5-0x7EFA: 0x043D1C (rows d6-d3) and 0x043E24 (rows d3-d6). Mode > 0 goes to 0x043F24.
   0x043E3C is Ghidra's bogus entry in the middle of the lea.l $41a004.l,a2 at 0x043E3A (covered here). */
#include "kk_auto.h"

/* 68020 divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}

int Kk_043D12(const f3mem_t *m, f3regs_t *r)
{
    int ovf;

    if (rd16(m, r->a[4]) == 0u) goto L_043D1C;                          /* 0x043D12 tst.w (a4); 0x043D14 beq $43d1c */
    if ((int16_t)rd16(m, r->a[4]) >= 0) return -1;                /* 0x043D16 bpl $43f24 (that routine has no C) */
    r->a[7] += 4u; return 0;                                            /* 0x043D1A rts */
L_043D1C:
    if (rd8(m, r->a[5] - 0x7EFAu) != 0u) goto L_043E24;                 /* 0x043D1C tst.b -$7efa(a5); 0x043D20 bne $43e24 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x2u));               /* 0x043D24 move.w $2(a4),d6 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x4u));               /* 0x043D28 move.w $4(a4),d7 */
    r->a[4] += 8u;                                                      /* 0x043D2C addq.l #8,a4 */
    r->d[4] = set_word(r->d[4], 0x0070u);                               /* 0x043D2E move.w #$70,d4 */
    r->d[5] = set_word(r->d[5], 0x00E0u);                               /* 0x043D32 move.w #$e0,d5 */
    r->a[1] = rd32(m, r->a[5] + 0x45C4u);                               /* 0x043D36 movea.l $45c4(a5),a1 */
    r->a[2] = 0x0041A004u;                                              /* 0x043D3A lea $41a004.l,a2 */
    r->a[3] = 0x000439F8u;                                              /* 0x043D40 lea $439f8(pc),a3 */
L_043D44:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043D44 move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043D46 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043D48 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043D70;                                        /* 0x043D4A bvs $43d70 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043D4C add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043D7C;          /* 0x043D4E cmp.w d5,d1; 0x043D50 bcc $43d7c */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                     /* 0x043D52 move.w d1,d3 */
    r->a[4] += 2u;                                                      /* 0x043D54 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043D56 dbra d7,$43db2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043DB2;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043D5A bra $43e22 */
L_043D5E:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043D5E move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043D60 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043D62 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043D70;                                        /* 0x043D64 bvs $43d70 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043D66 add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043D7C;          /* 0x043D68 cmp.w d5,d1; 0x043D6A bcc $43d7c */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x043D6C subq.w #1,d6 */
    goto L_043DC0;                                                      /* 0x043D6E bra $43dc0 */
L_043D70:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043D70 addq.w #1,d6 */
    r->a[4] += 2u;                                                      /* 0x043D72 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043D74 dbra d7,$43d44 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043D44;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043D78 bra $43e22 */
L_043D7C:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043D7C addq.w #1,d6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[4])); /* 0x043D7E sub.w d4,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_043D90;                  /* 0x043D80 bmi $43d90 */
    r->d[3] = set_word(r->d[3], 0x00DFu);                               /* 0x043D82 move.w #$df,d3 */
    r->a[4] += 2u;                                                      /* 0x043D86 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043D88 dbra d7,$43d5e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043D5E;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043D8C bra $43e22 */
L_043D90:
    r->d[3] = 0u;                                                       /* 0x043D90 moveq #$0,d3 */
    r->a[4] += 2u;                                                      /* 0x043D92 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043D94 dbra d7,$43d5e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043D5E;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043D98 bra $43e22 */
L_043D9C:
    if ((int16_t)r->d[1] <= (int16_t)r->d[4]) goto L_043DA8;            /* 0x043D9C cmp.w d4,d1; 0x043D9E ble $43da8 */
    r->d[1] = set_word(r->d[1], 0x00E0u);                               /* 0x043DA0 move.w #$e0,d1 */
    goto L_043DC0;                                                      /* 0x043DA4 bra $43dc0 */
L_043DA8:
    r->d[1] = 0xFFFFFFFFu;                                              /* 0x043DA8 moveq #$ff,d1 */
    goto L_043DC0;                                                      /* 0x043DAA bra $43dc0 */
L_043DAE:
    goto L_043E22;                                                      /* 0x043DAE bra $43e22 */
L_043DB2:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043DB2 move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043DB4 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043DB6 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043DAE;                                        /* 0x043DB8 bvs $43dae */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043DBA add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043D9C;          /* 0x043DBC cmp.w d5,d1; 0x043DBE bcc $43d9c */
L_043DC0:
    if ((uint16_t)r->d[1] == (uint16_t)r->d[3]) goto L_043E16;          /* 0x043DC0 cmp.w d3,d1; 0x043DC2 beq $43e16 */
    if ((int16_t)r->d[1] < (int16_t)r->d[3]) goto L_043DEE;             /* 0x043DC4 blt $43dee */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043DC6 move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x043DC8 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x043DCA sub.w d3,d0 */
    r->a[0] = r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u;       /* 0x043DCC lea $0(a2,d3.w*2),a0 */
L_043DD0:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x043DD0 move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x043DD4 move.w $0(a3,d2.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x043DDA move.w d0,(a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x043DDC subq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x043DDE addq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_043DD0;          /* 0x043DE0 cmp.w d1,d3; 0x043DE2 bne $43dd0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043DE4 addq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043DE6 dbra d7,$43db2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043DB2;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043DEA bra $43e22 */
L_043DEE:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043DEE move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x043DF0 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x043DF2 sub.w d3,d0 */
    r->a[0] = r->a[2] + 0x2u + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u; /* 0x043DF4 lea $2(a2,d3.w*2),a0 */
L_043DF8:
    { uint16_t v = (uint16_t)r->d[0];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x043DF8 move.w d0,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x043DFA addq.w #1,d0 */
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x043DFC move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x043E00 move.w $0(a3,d2.w*2),$1c4(a0) */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x043E06 subq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_043DF8;          /* 0x043E08 cmp.w d1,d3; 0x043E0A bne $43df8 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043E0C addq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E0E dbra d7,$43db2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043DB2;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043E12 bra $43e22 */
L_043E16:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043E16 addq.w #1,d6 */
    r->a[4] += 2u;                                                      /* 0x043E18 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E1A dbra d7,$43db2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043DB2;                    /* dbra taken */
    goto L_043E22;                                                      /* 0x043E1E bra $43e22 */
L_043E22:
    r->a[7] += 4u; return 0;                                            /* 0x043E22 rts */
L_043E24:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x2u));               /* 0x043E24 move.w $2(a4),d6 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x4u));               /* 0x043E28 move.w $4(a4),d7 */
    r->a[4] += 8u;                                                      /* 0x043E2C addq.l #8,a4 */
    r->d[4] = set_word(r->d[4], 0x0070u);                               /* 0x043E2E move.w #$70,d4 */
    r->d[5] = set_word(r->d[5], 0x00E0u);                               /* 0x043E32 move.w #$e0,d5 */
    r->a[1] = rd32(m, r->a[5] + 0x45C4u);                               /* 0x043E36 movea.l $45c4(a5),a1 */
    r->a[2] = 0x0041A004u;                                              /* 0x043E3A lea $41a004.l,a2 */
    r->a[3] = 0x000439F8u;                                              /* 0x043E40 lea $439f8(pc),a3 */
L_043E44:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043E44 move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043E46 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043E48 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043E70;                                        /* 0x043E4A bvs $43e70 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043E4C add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043E7C;          /* 0x043E4E cmp.w d5,d1; 0x043E50 bcc $43e7c */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                     /* 0x043E52 move.w d1,d3 */
    r->a[4] += 2u;                                                      /* 0x043E54 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E56 dbra d7,$43eb2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043EB2;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043E5A bra $43f22 */
L_043E5E:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043E5E move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043E60 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043E62 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043E70;                                        /* 0x043E64 bvs $43e70 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043E66 add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043E7C;          /* 0x043E68 cmp.w d5,d1; 0x043E6A bcc $43e7c */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x043E6C subq.w #1,d6 */
    goto L_043EC0;                                                      /* 0x043E6E bra $43ec0 */
L_043E70:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043E70 addq.w #1,d6 */
    r->a[4] += 2u;                                                      /* 0x043E72 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E74 dbra d7,$43e44 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043E44;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043E78 bra $43f22 */
L_043E7C:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043E7C addq.w #1,d6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[4])); /* 0x043E7E sub.w d4,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_043E90;                  /* 0x043E80 bmi $43e90 */
    r->d[3] = set_word(r->d[3], 0x00DFu);                               /* 0x043E82 move.w #$df,d3 */
    r->a[4] += 2u;                                                      /* 0x043E86 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E88 dbra d7,$43e5e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043E5E;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043E8C bra $43f22 */
L_043E90:
    r->d[3] = 0u;                                                       /* 0x043E90 moveq #$0,d3 */
    r->a[4] += 2u;                                                      /* 0x043E92 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043E94 dbra d7,$43e5e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043E5E;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043E98 bra $43f22 */
L_043E9C:
    if ((int16_t)r->d[1] <= (int16_t)r->d[4]) goto L_043EA8;            /* 0x043E9C cmp.w d4,d1; 0x043E9E ble $43ea8 */
    r->d[1] = set_word(r->d[1], 0x00E0u);                               /* 0x043EA0 move.w #$e0,d1 */
    goto L_043EC0;                                                      /* 0x043EA4 bra $43ec0 */
L_043EA8:
    r->d[1] = 0xFFFFFFFFu;                                              /* 0x043EA8 moveq #$ff,d1 */
    goto L_043EC0;                                                      /* 0x043EAA bra $43ec0 */
L_043EAE:
    goto L_043F22;                                                      /* 0x043EAE bra $43f22 */
L_043EB2:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043EB2 move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043EB4 sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043EB6 divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043EAE;                                        /* 0x043EB8 bvs $43eae */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043EBA add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043E9C;          /* 0x043EBC cmp.w d5,d1; 0x043EBE bcc $43e9c */
L_043EC0:
    if ((uint16_t)r->d[1] == (uint16_t)r->d[3]) goto L_043F16;          /* 0x043EC0 cmp.w d3,d1; 0x043EC2 beq $43f16 */
    if ((int16_t)r->d[1] < (int16_t)r->d[3]) goto L_043EEE;             /* 0x043EC4 blt $43eee */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043EC6 move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x043EC8 move.w d3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[6])); /* 0x043ECA sub.w d6,d0 */
    r->a[0] = r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u;       /* 0x043ECC lea $0(a2,d3.w*2),a0 */
L_043ED0:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x043ED0 move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x043ED4 move.w $0(a3,d2.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x043EDA move.w d0,(a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x043EDC addq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x043EDE addq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_043ED0;          /* 0x043EE0 cmp.w d1,d3; 0x043EE2 bne $43ed0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043EE4 addq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043EE6 dbra d7,$43eb2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043EB2;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043EEA bra $43f22 */
L_043EEE:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043EEE move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x043EF0 move.w d3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[6])); /* 0x043EF2 sub.w d6,d0 */
    r->a[0] = r->a[2] + 0x2u + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u; /* 0x043EF4 lea $2(a2,d3.w*2),a0 */
L_043EF8:
    { uint16_t v = (uint16_t)r->d[0];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x043EF8 move.w d0,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x043EFA subq.w #1,d0 */
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x043EFC move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x043F00 move.w $0(a3,d2.w*2),$1c4(a0) */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x043F06 subq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_043EF8;          /* 0x043F08 cmp.w d1,d3; 0x043F0A bne $43ef8 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043F0C addq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043F0E dbra d7,$43eb2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043EB2;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043F12 bra $43f22 */
L_043F16:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x043F16 addq.w #1,d6 */
    r->a[4] += 2u;                                                      /* 0x043F18 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043F1A dbra d7,$43eb2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043EB2;                    /* dbra taken */
    goto L_043F22;                                                      /* 0x043F1E bra $43f22 */
L_043F22:
    r->a[7] += 4u; return 0;                                            /* 0x043F22 rts */
}
