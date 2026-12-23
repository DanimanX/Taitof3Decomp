/* ROM 0x043C72: build at A1 the row table that 0x043D12 reads, for one flat stretch seen in perspective: D0,D1 -> D2,D3 are its ends (16.16), D7 the number of steps, D5 the first row, D4 the direction, D6 the shift for the row height */
#include "kk_auto.h"

/* 68020 divs.l dn,dq (32 by 32 bits, quotient only); a zero divisor traps and an overflow keeps the register: neither happens here */
static int divs_l(uint32_t *d, uint32_t by)
{
    if (by == 0u || (*d == 0x80000000u && by == 0xFFFFFFFFu)) return -1; /* a zero divide is an endless trap of the game; no capture gives the overflow */
    *d = (uint32_t)((int32_t)*d / (int32_t)by);
    return 0;
}

int Kk_043C72(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[1] + 0x2u, (uint16_t)r->d[5]);                         /* 0x043C72 move.w d5,$2(a1) */
    if ((uint8_t)r->d[4] != 0u) goto L_043C7E;                          /* 0x043C76 tst.b d4; 0x043C78 bne $43c7e */
    wr16(m, r->a[1], 0u);                                               /* 0x043C7A clr.w (a1) */
    goto L_043C82;                                                      /* 0x043C7C bra $43c82 */
L_043C7E:
    wr16(m, r->a[1], 0x0001u);                                          /* 0x043C7E move.w #$1,(a1) */
L_043C82:
    r->a[2] = r->a[1] + 0x8u;                                           /* 0x043C82 lea $8(a1),a2 */
    r->d[4] = set_word(r->d[4], 0x0100u);                               /* 0x043C86 move.w #$100,d4 */
    r->d[5] = set_word(r->d[5], 0xFF00u);                               /* 0x043C8A move.w #$ff00,d5 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x043C8E addq.w #1,d7 */
    r->d[7] = (uint32_t)(int32_t)(int16_t)r->d[7];                      /* 0x043C90 ext.l d7 */
    r->d[2] = r->d[2] - r->d[0];                                        /* 0x043C92 sub.l d0,d2 */
    if (divs_l(&r->d[2], r->d[7]) < 0) return -1;                       /* 0x043C94 divs.l d7,d2 */ /* passes on the failure of a callee */
    r->a[3] = r->d[2];                                                  /* 0x043C98 movea.l d2,a3 */
    r->d[3] = r->d[3] - r->d[1];                                        /* 0x043C9A sub.l d1,d3 */
    if (divs_l(&r->d[3], r->d[7]) < 0) return -1;                       /* 0x043C9C divs.l d7,d3 */ /* passes on the failure of a callee */
    r->a[4] = r->d[3];                                                  /* 0x043CA0 movea.l d3,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x043CA2 subq.w #1,d7 */
    if (rd16(m, r->a[1]) != 0u) goto L_043CF8;                          /* 0x043CA4 tst.w (a1); 0x043CA6 bne $43cf8 */
L_043CA8:
    r->d[2] = r->d[1];                                                  /* 0x043CA8 move.l d1,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x043CAA swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[5])); /* 0x043CAC sub.w d5,d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) goto L_043CB4;                  /* 0x043CAE bmi $43cb4 */
    r->d[2] = set_word(r->d[2], (r->d[6] & 63u) > 15u ? 0u : (uint16_t)((uint16_t)r->d[2] >> (r->d[6] & 63u))); /* 0x043CB0 lsr.w d6,d2 */
    if ((uint16_t)r->d[2] != 0u) goto L_043CC6;                         /* 0x043CB2 bne $43cc6 */
L_043CB4:
    r->d[0] = r->d[0] + r->a[3];                                        /* 0x043CB4 add.l a3,d0 */
    r->d[1] = r->d[1] + r->a[4];                                        /* 0x043CB6 add.l a4,d1 */
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) + 0x0001u)); /* 0x043CB8 addq.w #1,$2(a1) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043CBC dbra d7,$43ca8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043CA8;                    /* dbra taken */
    wr16(m, r->a[1], 0xFFFFu);                                          /* 0x043CC0 move.w #$ffff,(a1) */
    r->a[7] += 4u; return 0;                                            /* 0x043CC4 rts */
L_043CC6:
    r->d[2] = r->d[1];                                                  /* 0x043CC6 move.l d1,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x043CC8 swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[5])); /* 0x043CCA sub.w d5,d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) goto L_043CE8;                  /* 0x043CCC bmi $43ce8 */
    r->d[3] = r->d[0];                                                  /* 0x043CCE move.l d0,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);                        /* 0x043CD0 asr.l #8,d3 */
    wr32(m, r->a[2], r->d[3]); r->a[2] += 4u;                           /* 0x043CD2 move.l d3,(a2)+ */
    wr16(m, r->a[2], (uint16_t)r->d[2]); r->a[2] += 2u;                 /* 0x043CD4 move.w d2,(a2)+ */
    r->d[2] = set_word(r->d[2], (r->d[6] & 63u) > 15u ? 0u : (uint16_t)((uint16_t)r->d[2] >> (r->d[6] & 63u))); /* 0x043CD6 lsr.w d6,d2 */
    if ((uint16_t)r->d[2] == 0u) goto L_043CE8;                         /* 0x043CD8 beq $43ce8 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));    /* 0x043CDA neg.w d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[4])); /* 0x043CDC add.w d4,d2 */
    wr16(m, r->a[2], (uint16_t)r->d[2]); r->a[2] += 2u;                 /* 0x043CDE move.w d2,(a2)+ */
    r->d[0] = r->d[0] + r->a[3];                                        /* 0x043CE0 add.l a3,d0 */
    r->d[1] = r->d[1] + r->a[4];                                        /* 0x043CE2 add.l a4,d1 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043CE4 dbra d7,$43cc6 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043CC6;                    /* dbra taken */
L_043CE8:
    r->d[0] = r->a[2];                                                  /* 0x043CE8 move.l a2,d0 */
    r->d[0] = r->d[0] - r->a[1];                                        /* 0x043CEA sub.l a1,d0 */
    r->d[0] = r->d[0] - 0x00000008u;                                    /* 0x043CEC subq.l #8,d0 */
    r->d[0] = r->d[0] >> 3;                                             /* 0x043CEE lsr.l #3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x043CF0 subq.w #1,d0 */
    wr16(m, r->a[1] + 0x4u, (uint16_t)r->d[0]);                         /* 0x043CF2 move.w d0,$4(a1) */
    r->a[7] += 4u; return 0;                                            /* 0x043CF6 rts */
L_043CF8:
    r->d[2] = r->d[1];                                                  /* 0x043CF8 move.l d1,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x043CFA swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[5])); /* 0x043CFC sub.w d5,d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) goto L_043D04;                  /* 0x043CFE bmi $43d04 */
    r->d[2] = set_word(r->d[2], (r->d[6] & 63u) > 15u ? 0u : (uint16_t)((uint16_t)r->d[2] >> (r->d[6] & 63u))); /* 0x043D00 lsr.w d6,d2 */
    if ((uint16_t)r->d[2] != 0u) goto L_043CC6;                         /* 0x043D02 bne $43cc6 */
L_043D04:
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) - 0x0001u)); /* 0x043D04 subq.w #1,$2(a1) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043D08 dbra d7,$43cf8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043CF8;                    /* dbra taken */
    wr16(m, r->a[1], 0xFFFFu);                                          /* 0x043D0C move.w #$ffff,(a1) */
    r->a[7] += 4u; return 0;                                            /* 0x043D10 rts */
}
