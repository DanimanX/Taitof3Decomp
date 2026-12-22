#include "kk_auto.h"

/* ROM 0x0892DC: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0892DA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000892DCu: goto L0892DC;
    case 0x000892E2u: goto L0892E2;
    case 0x000892F0u: goto L0892F0;
    case 0x000892FEu: goto L0892FE;
    case 0x0008930Eu: goto L08930E;
    case 0x0008931Eu: goto L08931E;
    case 0x00089328u: goto L089328;
    case 0x0008932Cu: goto L08932C;
    case 0x00089364u: goto L089364;
    case 0x00089372u: goto L089372;
    case 0x00089378u: goto L089378;
    case 0x00089388u: goto L089388;
    case 0x0008938Eu: goto L08938E;
    case 0x000893A6u: goto L0893A6;
    case 0x000893AEu: goto L0893AE;
    case 0x000893BAu: goto L0893BA;
    case 0x000893BCu: goto L0893BC;
    case 0x000893C0u: goto L0893C0;
    case 0x000893C8u: goto L0893C8;
    default: return -1;
    }
L0892DC:
    /* 0x0892DC jsr $43434.l */ push_long(m, r, 0x000892E2u); r->pc = 0x00043434u; return 0;
L0892E2:
    /* 0x0892E2 move.l #$1360001f, d0 */ r->d[0] = 0x1360001Fu;
    /* 0x0892E8 lea.l $89282(pc), a0 */ r->a[0] = 0x00089282u;
    /* 0x0892EC jsr $87492(pc) */ push_long(m, r, 0x000892F0u); r->pc = 0x00087492u; return 0;
L0892F0:
    /* 0x0892F0 move.l #$8932c, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008932Cu);
    /* 0x0892F6 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x0892FA jsr $c56.w */ push_long(m, r, 0x000892FEu); r->pc = 0xC56u; return 0;
L0892FE:
    /* 0x0892FE addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089300 move.l #$89438, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089438u);
    /* 0x089306 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x08930A jsr $c56.w */ push_long(m, r, 0x0008930Eu); r->pc = 0xC56u; return 0;
L08930E:
    /* 0x08930E addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089310 move.l #$89522, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089522u);
    /* 0x089316 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x08931A jsr $c56.w */ push_long(m, r, 0x0008931Eu); r->pc = 0xC56u; return 0;
L08931E:
    /* 0x08931E addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
L089320:
    /* 0x089320 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089324 jsr $a86.w */ push_long(m, r, 0x00089328u); r->pc = 0xA86u; return 0;
L089328:
    /* 0x089328 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08932A bra.b $89320 */ goto L089320;
L08932C:
    /* 0x08932C link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089330 move.l #$2300000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x02300000u);
    /* 0x089338 move.l #$280000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00280000u);
    /* 0x089340 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x089346 move.w #$336, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x336u);
    /* 0x08934C lea.l $8942c(pc), a0 */ r->a[0] = 0x0008942Cu;
    /* 0x089350 move.w (a0)+, -$10(a6) */ wr16(m, r->a[6] - 0x10u, rd16(m, r->a[0])); r->a[0] += 2u;
    /* 0x089354 move.l a0, -$14(a6) */ wr32(m, r->a[6] - 0x14u, r->a[0]);
    /* 0x089358 lea.l $89416(pc), a0 */ r->a[0] = 0x00089416u;
    /* 0x08935C lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089360 jsr $87514(pc) */ push_long(m, r, 0x00089364u); r->pc = 0x00087514u; return 0;
L089364:
    /* 0x089364 move.w #$236, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x236u);
    /* 0x08936A lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08936E jsr $874ba(pc) */ push_long(m, r, 0x00089372u); r->pc = 0x000874BAu; return 0;
L089372:
    /* 0x089372 cmpi.w #$1512, d0 */ take = (uint16_t)r->d[0] != 0x1512u;
    /* 0x089376 bne.b $8937e */ if (take) goto L08937E;
L089378:
    /* 0x089378 move.w #$336, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x336u);
L08937E:
    /* 0x08937E cmpi.l #$89426, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00089426u;
    /* 0x089386 bcs.b $893bc */ if (take) goto L0893BC;
L089388:
    /* 0x089388 subq.w #$1, -$10(a6) */ wr16(m, r->a[6] - 0x10u, rd16(m, r->a[6] - 0x10u) - 0x1u); take = rd16(m, r->a[6] - 0x10u) != 0u;
    /* 0x08938C bne.b $893ae */ if (take) goto L0893AE;
L08938E:
    /* 0x08938E movea.l -$14(a6), a0 */ r->a[0] = rd32(m, r->a[6] - 0x14u);
    /* 0x089392 move.w (a0)+, -$10(a6) */ wr16(m, r->a[6] - 0x10u, rd16(m, r->a[0])); r->a[0] += 2u;
    /* 0x089396 move.l a0, -$14(a6) */ wr32(m, r->a[6] - 0x14u, r->a[0]);
    /* 0x08939A lea.l $89406(pc), a0 */ r->a[0] = 0x00089406u;
    /* 0x08939E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0893A2 jsr $87514(pc) */ push_long(m, r, 0x000893A6u); r->pc = 0x00087514u; return 0;
L0893A6:
    /* 0x0893A6 move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
    /* 0x0893AC bra.b $89364 */ goto L089364;
L0893AE:
    /* 0x0893AE lea.l $89416(pc), a0 */ r->a[0] = 0x00089416u;
    /* 0x0893B2 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0893B6 jsr $87514(pc) */ push_long(m, r, 0x000893BAu); r->pc = 0x00087514u; return 0;
L0893BA:
    /* 0x0893BA bra.b $89364 */ goto L089364;
L0893BC:
    /* 0x0893BC jsr $893d4(pc) */ push_long(m, r, 0x000893C0u); r->pc = 0x000893D4u; return 0;
L0893C0:
    /* 0x0893C0 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0893C4 jsr $a86.w */ push_long(m, r, 0x000893C8u); r->pc = 0xA86u; return 0;
L0893C8:
    /* 0x0893C8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0893CA bra.b $89364 */ goto L089364;
}
