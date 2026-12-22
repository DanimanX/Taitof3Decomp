#include "kk_auto.h"

/* ROM 0x08A4DE: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08A4DE(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008A4DEu: goto L08A4DE;
    case 0x0008A504u: goto L08A504;
    case 0x0008A510u: goto L08A510;
    case 0x0008A518u: goto L08A518;
    case 0x0008A522u: goto L08A522;
    case 0x0008A534u: goto L08A534;
    case 0x0008A53Cu: goto L08A53C;
    case 0x0008A544u: goto L08A544;
    case 0x0008A556u: goto L08A556;
    case 0x0008A55Eu: goto L08A55E;
    case 0x0008A56Au: goto L08A56A;
    case 0x0008A572u: goto L08A572;
    case 0x0008A57Eu: goto L08A57E;
    case 0x0008A580u: goto L08A580;
    case 0x0008A58Cu: goto L08A58C;
    case 0x0008A58Eu: goto L08A58E;
    case 0x0008A59Au: goto L08A59A;
    case 0x0008A5A2u: goto L08A5A2;
    case 0x0008A5AEu: goto L08A5AE;
    case 0x0008A5B6u: goto L08A5B6;
    case 0x0008A5C2u: goto L08A5C2;
    case 0x0008A5C4u: goto L08A5C4;
    case 0x0008A5D0u: goto L08A5D0;
    case 0x0008A5D2u: goto L08A5D2;
    case 0x0008A5DAu: goto L08A5DA;
    case 0x0008A5E4u: goto L08A5E4;
    default: return -1;
    }
L08A4DE:
    /* 0x08A4DE link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08A4E2 move.l #$400000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00400000u);
    /* 0x08A4EA move.l #$1c0000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x001C0000u);
    /* 0x08A4F2 move.w #$4, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x4u);
    /* 0x08A4F8 lea.l $8a600(pc), a0 */ r->a[0] = 0x0008A600u;
    /* 0x08A4FC lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A500 jsr $87514(pc) */ push_long(m, r, 0x0008A504u); r->pc = 0x00087514u; return 0;
L08A504:
    /* 0x08A504 addi.l #$18000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00018000u);
    /* 0x08A50C jsr $8a5d2(pc) */ push_long(m, r, 0x0008A510u); r->pc = 0x0008A5D2u; return 0;
L08A510:
    /* 0x08A510 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A514 jsr $a86.w */ push_long(m, r, 0x0008A518u); r->pc = 0xA86u; return 0;
L08A518:
    /* 0x08A518 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A51A cmpi.w #$b8, -$20(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x20u)) < (int16_t)(0xB8u);
    /* 0x08A520 blt.b $8a504 */ if (take) goto L08A504;
L08A522:
    /* 0x08A522 move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
    /* 0x08A528 lea.l $8a60a(pc), a0 */ r->a[0] = 0x0008A60Au;
    /* 0x08A52C lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A530 jsr $87514(pc) */ push_long(m, r, 0x0008A534u); r->pc = 0x00087514u; return 0;
L08A534:
    /* 0x08A534 move.w #$3b, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x3Bu);
L08A538:
    /* 0x08A538 jsr $8a5d2(pc) */ push_long(m, r, 0x0008A53Cu); r->pc = 0x0008A5D2u; return 0;
L08A53C:
    /* 0x08A53C move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A540 jsr $a86.w */ push_long(m, r, 0x0008A544u); r->pc = 0xA86u; return 0;
L08A544:
    /* 0x08A544 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A546 dbra d7, $8a538 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L08A538;
L08A54A:
    /* 0x08A54A lea.l $8a600(pc), a0 */ r->a[0] = 0x0008A600u;
    /* 0x08A54E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A552 jsr $87514(pc) */ push_long(m, r, 0x0008A556u); r->pc = 0x00087514u; return 0;
L08A556:
    /* 0x08A556 move.w #$25, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x25u);
L08A55A:
    /* 0x08A55A tst.w d7 */ take = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0u);
    /* 0x08A55C bmi.b $8a566 */ if (take) goto L08A566;
L08A55E:
    /* 0x08A55E addi.l #$1a000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x0001A000u);
L08A566:
    /* 0x08A566 jsr $8a5d2(pc) */ push_long(m, r, 0x0008A56Au); r->pc = 0x0008A5D2u; return 0;
L08A56A:
    /* 0x08A56A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A56E jsr $a86.w */ push_long(m, r, 0x0008A572u); r->pc = 0xA86u; return 0;
L08A572:
    /* 0x08A572 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A574 subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u); take = (uint16_t)r->d[7] == 0u;
    /* 0x08A576 beq.b $8a580 */ if (take) goto L08A580;
    /* 0x08A578 cmpi.w #$fffd, d7 */ take = (int16_t)((uint16_t)r->d[7]) >= (int16_t)(0xFFFDu);
    /* 0x08A57C bge.b $8a55a */ if (take) goto L08A55A;
L08A57E:
    /* 0x08A57E bra.b $8a58e */ goto L08A58E;
L08A580:
    /* 0x08A580 lea.l $8a61e(pc), a0 */ r->a[0] = 0x0008A61Eu;
    /* 0x08A584 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A588 jsr $87514(pc) */ push_long(m, r, 0x0008A58Cu); r->pc = 0x00087514u; return 0;
L08A58C:
    /* 0x08A58C bra.b $8a55a */ goto L08A55A;
L08A58E:
    /* 0x08A58E lea.l $8a614(pc), a0 */ r->a[0] = 0x0008A614u;
    /* 0x08A592 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A596 jsr $87514(pc) */ push_long(m, r, 0x0008A59Au); r->pc = 0x00087514u; return 0;
L08A59A:
    /* 0x08A59A move.w #$25, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x25u);
L08A59E:
    /* 0x08A59E tst.w d7 */ take = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0u);
    /* 0x08A5A0 bmi.b $8a5aa */ if (take) goto L08A5AA;
L08A5A2:
    /* 0x08A5A2 subi.l #$1a000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x0001A000u);
L08A5AA:
    /* 0x08A5AA jsr $8a5d2(pc) */ push_long(m, r, 0x0008A5AEu); r->pc = 0x0008A5D2u; return 0;
L08A5AE:
    /* 0x08A5AE move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A5B2 jsr $a86.w */ push_long(m, r, 0x0008A5B6u); r->pc = 0xA86u; return 0;
L08A5B6:
    /* 0x08A5B6 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A5B8 subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u); take = (uint16_t)r->d[7] == 0u;
    /* 0x08A5BA beq.b $8a5c4 */ if (take) goto L08A5C4;
    /* 0x08A5BC cmpi.w #$fffd, d7 */ take = (int16_t)((uint16_t)r->d[7]) >= (int16_t)(0xFFFDu);
    /* 0x08A5C0 bge.b $8a59e */ if (take) goto L08A59E;
L08A5C2:
    /* 0x08A5C2 bra.b $8a54a */ goto L08A54A;
L08A5C4:
    /* 0x08A5C4 lea.l $8a628(pc), a0 */ r->a[0] = 0x0008A628u;
    /* 0x08A5C8 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A5CC jsr $87514(pc) */ push_long(m, r, 0x0008A5D0u); r->pc = 0x00087514u; return 0;
L08A5D0:
    /* 0x08A5D0 bra.b $8a59e */ goto L08A59E;
L08A5D2:
    /* 0x08A5D2 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A5D6 jsr $874ba(pc) */ push_long(m, r, 0x0008A5DAu); r->pc = 0x000874BAu; return 0;
L08A5DA:
    /* 0x08A5DA move.w #$332, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x332u);
    /* 0x08A5DE cmpi.w #$4000, d0 */ take = (uint16_t)r->d[0] < 0x4000u;
    /* 0x08A5E2 bcs.b $8a5ec */ if (take) goto L08A5EC;
L08A5E4:
    /* 0x08A5E4 andi.w #$3fff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    /* 0x08A5E8 move.w #$232, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x232u);
L08A5EC:
    /* 0x08A5EC move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x08A5F0 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08A5F4 move.w d3, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3]);
    /* 0x08A5F6 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08A5F8 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x08A5FC bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
