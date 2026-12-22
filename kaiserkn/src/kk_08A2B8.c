#include "kk_auto.h"

/* ROM 0x08A2BC: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08A2B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008A2BCu: goto L08A2BC;
    case 0x0008A2C4u: goto L08A2C4;
    case 0x0008A2CCu: goto L08A2CC;
    case 0x0008A2DAu: goto L08A2DA;
    case 0x0008A2E8u: goto L08A2E8;
    case 0x0008A2F8u: goto L08A2F8;
    case 0x0008A302u: goto L08A302;
    case 0x0008A312u: goto L08A312;
    case 0x0008A31Cu: goto L08A31C;
    case 0x0008A320u: goto L08A320;
    case 0x0008A346u: goto L08A346;
    case 0x0008A34Eu: goto L08A34E;
    case 0x0008A356u: goto L08A356;
    case 0x0008A362u: goto L08A362;
    case 0x0008A37Au: goto L08A37A;
    case 0x0008A382u: goto L08A382;
    case 0x0008A38Eu: goto L08A38E;
    case 0x0008A392u: goto L08A392;
    case 0x0008A39Au: goto L08A39A;
    case 0x0008A39Eu: goto L08A39E;
    case 0x0008A3A6u: goto L08A3A6;
    case 0x0008A3B0u: goto L08A3B0;
    case 0x0008A3CEu: goto L08A3CE;
    default: return -1;
    }
L08A2BC:
    /* 0x08A2BC lea.l $8a254(pc), a0 */ r->a[0] = 0x0008A254u;
    /* 0x08A2C0 jsr $87492(pc) */ push_long(m, r, 0x0008A2C4u); r->pc = 0x00087492u; return 0;
L08A2C4:
    /* 0x08A2C4 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A2C8 jsr $a86.w */ push_long(m, r, 0x0008A2CCu); r->pc = 0xA86u; return 0;
L08A2CC:
    /* 0x08A2CC addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A2CE move.w #$a, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0xAu);
    /* 0x08A2D2 move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x08A2D4 jsr $43434.l */ push_long(m, r, 0x0008A2DAu); r->pc = 0x00043434u; return 0;
L08A2DA:
    /* 0x08A2DA move.l #$8a320, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A320u);
    /* 0x08A2E0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x08A2E4 jsr $c56.w */ push_long(m, r, 0x0008A2E8u); r->pc = 0xC56u; return 0;
L08A2E8:
    /* 0x08A2E8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08A2EA move.l #$8a420, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A420u);
    /* 0x08A2F0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x08A2F4 jsr $c56.w */ push_long(m, r, 0x0008A2F8u); r->pc = 0xC56u; return 0;
L08A2F8:
    /* 0x08A2F8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08A2FA move.w #$94, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x94u);
    /* 0x08A2FE jsr $a86.w */ push_long(m, r, 0x0008A302u); r->pc = 0xA86u; return 0;
L08A302:
    /* 0x08A302 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A304 move.l #$8a4de, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A4DEu);
    /* 0x08A30A move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x08A30E jsr $c56.w */ push_long(m, r, 0x0008A312u); r->pc = 0xC56u; return 0;
L08A312:
    /* 0x08A312 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
L08A314:
    /* 0x08A314 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A318 jsr $a86.w */ push_long(m, r, 0x0008A31Cu); r->pc = 0xA86u; return 0;
L08A31C:
    /* 0x08A31C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A31E bra.b $8a314 */ goto L08A314;
L08A320:
    /* 0x08A320 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08A324 move.l #$e00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00E00000u);
    /* 0x08A32C move.l #$2c0000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x002C0000u);
    /* 0x08A334 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x08A33A lea.l $8a3e6(pc), a0 */ r->a[0] = 0x0008A3E6u;
    /* 0x08A33E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A342 jsr $87514(pc) */ push_long(m, r, 0x0008A346u); r->pc = 0x00087514u; return 0;
L08A346:
    /* 0x08A346 move.w #$3b, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x3Bu);
L08A34A:
    /* 0x08A34A jsr $8a39e(pc) */ push_long(m, r, 0x0008A34Eu); r->pc = 0x0008A39Eu; return 0;
L08A34E:
    /* 0x08A34E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A352 jsr $a86.w */ push_long(m, r, 0x0008A356u); r->pc = 0xA86u; return 0;
L08A356:
    /* 0x08A356 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A358 cmpi.l #$8a3f0, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x0008A3F0u;
    /* 0x08A360 bcs.b $8a366 */ if (take) goto L08A366;
L08A362:
    /* 0x08A362 subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u); take = (int16_t)(uint16_t)r->d[7] < 0;
    /* 0x08A364 bmi.b $8a382 */ if (take) goto L08A382;
L08A366:
    /* 0x08A366 cmpi.b #$1, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x1u;
    /* 0x08A36C bne.b $8a34a */ if (take) goto L08A34A;
    /* 0x08A36E lea.l $8a3f0(pc), a0 */ r->a[0] = 0x0008A3F0u;
    /* 0x08A372 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A376 jsr $87514(pc) */ push_long(m, r, 0x0008A37Au); r->pc = 0x00087514u; return 0;
L08A37A:
    /* 0x08A37A move.b #$2, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x2u);
    /* 0x08A380 bra.b $8a34a */ goto L08A34A;
L08A382:
    /* 0x08A382 lea.l $8a3fe(pc), a0 */ r->a[0] = 0x0008A3FEu;
    /* 0x08A386 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A38A jsr $87514(pc) */ push_long(m, r, 0x0008A38Eu); r->pc = 0x00087514u; return 0;
L08A38E:
    /* 0x08A38E jsr $8a39e(pc) */ push_long(m, r, 0x0008A392u); r->pc = 0x0008A39Eu; return 0;
L08A392:
    /* 0x08A392 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A396 jsr $a86.w */ push_long(m, r, 0x0008A39Au); r->pc = 0xA86u; return 0;
L08A39A:
    /* 0x08A39A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A39C bra.b $8a38e */ goto L08A38E;
L08A39E:
    /* 0x08A39E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A3A2 jsr $874ba(pc) */ push_long(m, r, 0x0008A3A6u); r->pc = 0x000874BAu; return 0;
L08A3A6:
    /* 0x08A3A6 move.w #$310, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x310u);
    /* 0x08A3AA cmpi.w #$4000, d0 */ take = (uint16_t)r->d[0] < 0x4000u;
    /* 0x08A3AE bcs.b $8a3b8 */ if (take) goto L08A3B8;
L08A3B0:
    /* 0x08A3B0 andi.w #$3fff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    /* 0x08A3B4 move.w #$210, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x210u);
L08A3B8:
    /* 0x08A3B8 move.w #$2c, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x2Cu);
    /* 0x08A3BC move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x08A3C0 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08A3C4 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08A3C6 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x08A3CA jsr $87558(pc) */ push_long(m, r, 0x0008A3CEu); r->pc = 0x00087558u; return 0;
L08A3CE:
    /* 0x08A3CE move.w #$2c, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x2Cu);
    /* 0x08A3D2 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x08A3D6 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x08A3D8 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08A3DA move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x08A3DE move.w #$12af, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AFu);
    /* 0x08A3E2 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
