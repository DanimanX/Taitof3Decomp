#include "kk_auto.h"

/* ROM 0x088D3E: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088D3E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00088D3Eu: goto L088D3E;
    case 0x00088D6Au: goto L088D6A;
    case 0x00088D7Au: goto L088D7A;
    case 0x00088D84u: goto L088D84;
    case 0x00088D94u: goto L088D94;
    case 0x00088DA4u: goto L088DA4;
    case 0x00088DAEu: goto L088DAE;
    case 0x00088DC0u: goto L088DC0;
    case 0x00088DD0u: goto L088DD0;
    case 0x00088DD4u: goto L088DD4;
    case 0x00088E10u: goto L088E10;
    case 0x00088E18u: goto L088E18;
    default: return -1;
    }
L088D3E:
    /* 0x088D3E link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x088D42 move.l #$a00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00A00000u);
    /* 0x088D4A move.l #$280000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00280000u);
    /* 0x088D52 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x088D58 move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
    /* 0x088D5E lea.l $88e9c(pc), a0 */ r->a[0] = 0x00088E9Cu;
    /* 0x088D62 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088D66 jsr $87514(pc) */ push_long(m, r, 0x00088D6Au); r->pc = 0x00087514u; return 0;
L088D6A:
    /* 0x088D6A lea.l $88e5e(pc), a4 */ r->a[4] = 0x00088E5Eu;
    /* 0x088D6E move.w $8(a4), d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8u));
L088D72:
    /* 0x088D72 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088D76 jsr $874ba(pc) */ push_long(m, r, 0x00088D7Au); r->pc = 0x000874BAu; return 0;
L088D7A:
    /* 0x088D7A cmpi.l #$88ebc, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088EBCu;
    /* 0x088D82 bcs.b $88d9a */ if (take) goto L088D9A;
L088D84:
    /* 0x088D84 move.w #$310, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x310u);
    /* 0x088D8A cmpi.l #$88ecc, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088ECCu;
    /* 0x088D92 bcs.b $88d9a */ if (take) goto L088D9A;
L088D94:
    /* 0x088D94 move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
L088D9A:
    /* 0x088D9A cmpi.l #$88f00, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088F00u;
    /* 0x088DA2 bcs.b $88daa */ if (take) goto L088DAA;
L088DA4:
    /* 0x088DA4 move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
L088DAA:
    /* 0x088DAA jsr $88e26(pc) */ push_long(m, r, 0x00088DAEu); r->pc = 0x00088E26u; return 0;
L088DAE:
    /* 0x088DAE tst.l a4 */ take = r->a[4] == 0u;
    /* 0x088DB0 beq.b $88e10 */ if (take) goto L088E10;
    /* 0x088DB2 subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u); take = (int16_t)(uint16_t)r->d[7] >= 0;
    /* 0x088DB4 bpl.b $88dda */ if (take) goto L088DDA;
    /* 0x088DB6 lea.l $a(a4), a4 */ r->a[4] = r->a[4] + 0xAu;
    /* 0x088DBA cmpi.w #$ffff, (a4) */ take = rd16(m, r->a[4]) != 0xFFFFu;
    /* 0x088DBE bne.b $88dd4 */ if (take) goto L088DD4;
L088DC0:
    /* 0x088DC0 suba.l a4, a4 */ r->a[4] = r->a[4] - r->a[4];
    /* 0x088DC2 move.l #$88f06, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00088F06u);
    /* 0x088DC8 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088DCC jsr $c56.w */ push_long(m, r, 0x00088DD0u); r->pc = 0xC56u; return 0;
L088DD0:
    /* 0x088DD0 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x088DD2 bra.b $88e10 */ goto L088E10;
L088DD4:
    /* 0x088DD4 move.w $8(a4), d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8u));
    /* 0x088DD8 subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u);
L088DDA:
    /* 0x088DDA move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088DDE move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x088DE2 sub.w $2(a4), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[4] + 0x2u));
    /* 0x088DE6 add.w $4(a4), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[4] + 0x4u));
    /* 0x088DEA sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088DEE move.w (a4), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4]));
    /* 0x088DF0 move.w d0, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x088DF2 andi.w #$3fff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    /* 0x088DF6 andi.w #$c000, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] & 0xC000u);
    /* 0x088DFA lsr.w #$6, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[5] >> 0x6u);
    /* 0x088DFC bchg.b #$8, d5 */ r->d[5] = r->d[5] ^ (1u << (0x8u & 31u));
    /* 0x088E00 move.b #$34, d5 */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0x34u);
    /* 0x088E04 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x088E06 move.w $6(a4), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6u));
    /* 0x088E0A jsr $3e3c.l */ push_long(m, r, 0x00088E10u); r->pc = 0x3E3Cu; return 0;
L088E10:
    /* 0x088E10 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088E14 jsr $a86.w */ push_long(m, r, 0x00088E18u); r->pc = 0xA86u; return 0;
L088E18:
    /* 0x088E18 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088E1A bra.w $88d72 */ goto L088D72;
}
