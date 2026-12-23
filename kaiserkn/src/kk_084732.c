#include "kk_auto.h"

/* ROM 0x084732: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_084732(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00084732u: goto L084732;
    case 0x0008473Au: goto L08473A;
    case 0x000847A4u: goto L0847A4;
    case 0x000847AEu: goto L0847AE;
    case 0x000847C2u: goto L0847C2;
    case 0x000847E2u: goto L0847E2;
    case 0x000847ECu: goto L0847EC;
    case 0x000847EEu: goto L0847EE;
    case 0x00084802u: goto L084802;
    case 0x00084816u: goto L084816;
    case 0x00084818u: goto L084818;
    case 0x00084826u: goto L084826;
    case 0x00084834u: goto L084834;
    case 0x00084846u: goto L084846;
    case 0x0008484Au: goto L08484A;
    case 0x00084854u: goto L084854;
    case 0x00084856u: goto L084856;
    case 0x0008485Au: goto L08485A;
    case 0x00084884u: goto L084884;
    case 0x0008488Cu: goto L08488C;
    case 0x0008488Eu: goto L08488E;   /* bra.w from 0x08472E */
    case 0x000848A2u: goto L0848A2;
    case 0x000848A4u: goto L0848A4;
    case 0x000848ACu: goto L0848AC;
    case 0x000848BCu: goto L0848BC;
    case 0x000848ECu: goto L0848EC;
    case 0x00084794u: goto L084794;
    case 0x000847FEu: goto L0847FE;
    case 0x00084868u: goto L084868;
    case 0x0008489Cu: goto L08489C;
    case 0x0008490Eu: goto L08490E;
    default: return -1;
    }
L084732:
    /* 0x084732 move.w #$c, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xCu);
    /* 0x084736 jsr $b98.w */ push_long(m, r, 0x0008473Au); r->pc = 0xB98u; return 0;
L08473A:
    /* 0x08473A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08473C move.l #$84794, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00084794u);
    /* 0x084744 move.l #$e00000, $8(a2) */ wr32(m, r->a[2] + 0x8u, 0x00E00000u);
    /* 0x08474C move.w $84eea(pc), $2(a2) */ wr16(m, r->a[2] + 0x2u, rd16(m, 0x00084EEAu));
    /* 0x084752 move.l $84eec(pc), $4(a2) */ wr32(m, r->a[2] + 0x4u, rd32(m, 0x00084EECu));
    /* 0x084758 move.w #$0, (a2) */ wr16(m, r->a[2], 0x0u);
    /* 0x08475C move.l #$300000, $c(a2) */ wr32(m, r->a[2] + 0xCu, 0x00300000u);
    /* 0x084764 move.l #$0, $10(a2) */ wr32(m, r->a[2] + 0x10u, 0x0u);
    /* 0x08476C move.l #$e000e1, $14(a2) */ wr32(m, r->a[2] + 0x14u, 0x00E000E1u);
    /* 0x084774 move.l #$f00000, $615e(a5) */ wr32(m, r->a[5] + 0x615Eu, 0x00F00000u);
    /* 0x08477C move.l #$b04000, -$7ec4(a5) */ wr32(m, r->a[5] - 0x7EC4u, 0x00B04000u);
    /* 0x084784 move.l #$8ac000, -$7ed4(a5) */ wr32(m, r->a[5] - 0x7ED4u, 0x008AC000u);
    /* 0x08478C move.l #$9f0000, -$7eb4(a5) */ wr32(m, r->a[5] - 0x7EB4u, 0x009F0000u);
L084794:    /* handler stored in -$c(a2) */
    /* 0x084794 move.w $c(a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0xCu));
    /* 0x084798 cmpi.w #$90, d0 */ take = (uint16_t)r->d[0] >= 0x90u;
    /* 0x08479C bcc.b $847ee */ if (take) goto L0847EE;
    /* 0x08479E cmpi.w #$60, d0 */ take = (uint16_t)r->d[0] < 0x60u;
    /* 0x0847A2 bcs.b $847ae */ if (take) goto L0847AE;
L0847A4:
    /* 0x0847A4 subi.l #$200, $10(a2) */ wr32(m, r->a[2] + 0x10u, rd32(m, r->a[2] + 0x10u) - 0x200u);
    /* 0x0847AC bra.b $847b6 */ goto L0847B6;
L0847AE:
    /* 0x0847AE addi.l #$200, $10(a2) */ wr32(m, r->a[2] + 0x10u, rd32(m, r->a[2] + 0x10u) + 0x200u);
L0847B6:
    /* 0x0847B6 move.l $10(a2), d0 */ r->d[0] = rd32(m, r->a[2] + 0x10u);
    /* 0x0847BA cmpi.l #$10000, d0 */ take = r->d[0] <= 0x00010000u;
    /* 0x0847C0 bls.b $847c8 */ if (take) goto L0847C8;
L0847C2:
    /* 0x0847C2 move.l #$10000, d0 */ r->d[0] = 0x00010000u;
L0847C8:
    /* 0x0847C8 add.l $c(a2), d0 */ r->d[0] = r->d[0] + rd32(m, r->a[2] + 0xCu);
    /* 0x0847CC move.l d0, $6162(a5) */ wr32(m, r->a[5] + 0x6162u, r->d[0]);
    /* 0x0847D0 move.l d0, $c(a2) */ wr32(m, r->a[2] + 0xCu, r->d[0]);
    /* 0x0847D4 subi.l #$280000, d0 */ r->d[0] = r->d[0] - 0x00280000u;
    /* 0x0847DA move.l d0, $616e(a5) */ wr32(m, r->a[5] + 0x616Eu, r->d[0]);
    /* 0x0847DE jsr $84920(pc) */ push_long(m, r, 0x000847E2u); r->pc = 0x00084920u; return 0;
L0847E2:
    /* 0x0847E2 tst.w $16(a2) */ take = (int16_t)(rd16(m, r->a[2] + 0x16u)) < (int16_t)(0u);
    /* 0x0847E6 bmi.b $847ec */ if (take) goto L0847EC;
    /* 0x0847E8 jsr $8494a(pc) */ push_long(m, r, 0x000847ECu); r->pc = 0x0008494Au; return 0;
L0847EC:
    /* 0x0847EC rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0847EE:
    /* 0x0847EE move.l #$900000, $c(a2) */ wr32(m, r->a[2] + 0xCu, 0x00900000u);
    /* 0x0847F6 move.l #$847fe, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000847FEu);
L0847FE:    /* handler stored in -$c(a2) */
    /* 0x0847FE jsr $84920(pc) */ push_long(m, r, 0x00084802u); r->pc = 0x00084920u; return 0;
L084802:
    /* 0x084802 move.l $4(a2), d0 */ r->d[0] = rd32(m, r->a[2] + 0x4u);
    /* 0x084806 sub.l $8(a2), d0 */ r->d[0] = r->d[0] - rd32(m, r->a[2] + 0x8u);
    /* 0x08480A asr.l #$5, d0 */ r->d[0] = (int32_t)r->d[0] >> 0x5u;
    /* 0x08480C add.l d0, $8(a2) */ wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[0]);
    /* 0x084810 subq.w #$1, $2(a2) */ wr16(m, r->a[2] + 0x2u, rd16(m, r->a[2] + 0x2u) - 0x1u); take = rd16(m, r->a[2] + 0x2u) == 0u;
    /* 0x084814 beq.b $84818 */ if (take) goto L084818;
L084816:
    /* 0x084816 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L084818:
    /* 0x084818 move.w (a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x08481A addq.w #$8, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x8u);
    /* 0x08481C move.w $6cc(a16, d0.w), $2(a2) */ wr16(m, r->a[2] + 0x2u, rd16(m, 0x00084EEAu + (uint32_t)(int16_t)r->d[0] * 1u)); take = (int16_t)rd16(m, r->a[2] + 0x2u) < 0;
    /* 0x084824 bmi.b $8485a */ if (take) goto L08485A;
L084826:
    /* 0x084826 move.l $6c4(a16, d0.w), $4(a2) */ wr32(m, r->a[2] + 0x4u, rd32(m, 0x00084EECu + (uint32_t)(int16_t)r->d[0] * 1u));
    /* 0x08482E cmpi.w #$d8, d0 */ take = (uint16_t)r->d[0] != 0xD8u;
    /* 0x084832 bne.b $84856 */ if (take) goto L084856;
L084834:
    /* 0x084834 cmpi.w #$b, $3222(a5) */ take = rd16(m, r->a[5] + 0x3222u) == 0xBu;
    /* 0x08483A beq.b $8484a */ if (take) goto L08484A;
    /* 0x08483C move.w #$177, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x177u);
    /* 0x084840 jsr $96d0a.l */ push_long(m, r, 0x00084846u); r->pc = 0x00096D0Au; return 0;
L084846:
    /* 0x084846 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x084848 bra.b $84856 */ goto L084856;
L08484A:
    /* 0x08484A move.w #$87, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x87u);
    /* 0x08484E jsr $96d0a.l */ push_long(m, r, 0x00084854u); r->pc = 0x00096D0Au; return 0;
L084854:
    /* 0x084854 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
L084856:
    /* 0x084856 move.w d0, (a2) */ wr16(m, r->a[2], (uint16_t)r->d[0]);
    /* 0x084858 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L08485A:
    /* 0x08485A move.l #$84868, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00084868u);
    /* 0x084862 move.b #$ff, $75e7(a5) */ wr8(m, r->a[5] + 0x75E7u, 0xFFu);
L084868:    /* handler stored in -$c(a2) */
    /* 0x084868 move.w $c(a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0xCu)); take = (int16_t)(uint16_t)r->d[0] < 0;
    /* 0x08486C bmi.b $84884 */ if (take) goto L084884;
    /* 0x08486E move.w d0, $6162(a5) */ wr16(m, r->a[5] + 0x6162u, (uint16_t)r->d[0]);
    /* 0x084872 subi.w #$28, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 0x28u);
    /* 0x084876 move.w d0, $616e(a5) */ wr16(m, r->a[5] + 0x616Eu, (uint16_t)r->d[0]);
    /* 0x08487A subi.l #$18000, $c(a2) */ wr32(m, r->a[2] + 0xCu, rd32(m, r->a[2] + 0xCu) - 0x00018000u);
    /* 0x084882 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L084884:
    /* 0x084884 move.w #$c, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xCu);
    /* 0x084888 jsr $bea.w */ push_long(m, r, 0x0008488Cu); r->pc = 0xBEAu; return 0;
L08488C:
    /* 0x08488C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
L08488E:
    /* 0x08488E move.b #$ff, $75e8(a5) */ wr8(m, r->a[5] + 0x75E8u, 0xFFu);
    /* 0x084894 move.l #$8489c, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x0008489Cu);
L08489C:    /* handler stored in -$c(a2) */
    /* 0x08489C tst.b $75e6(a5) */ take = rd8(m, r->a[5] + 0x75E6u) != 0u;
    /* 0x0848A0 bne.b $848a4 */ if (take) goto L0848A4;
L0848A2:
    /* 0x0848A2 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0848A4:
    /* 0x0848A4 move.w #$c, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xCu);
    /* 0x0848A8 jsr $b98.w */ push_long(m, r, 0x000848ACu); r->pc = 0xB98u; return 0;
L0848AC:
    /* 0x0848AC addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0848AE move.l #$84e1a, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00084E1Au);
    /* 0x0848B4 move.w #$3, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x3u);
    /* 0x0848B8 jsr $cd2.w */ push_long(m, r, 0x000848BCu); r->pc = 0xCD2u; return 0;
L0848BC:
    /* 0x0848BC addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x0848BE move.l $615e(a5), (a2) */ wr32(m, r->a[2], rd32(m, r->a[5] + 0x615Eu));
    /* 0x0848C2 move.l $6162(a5), $4(a2) */ wr32(m, r->a[2] + 0x4u, rd32(m, r->a[5] + 0x6162u));
    /* 0x0848C8 move.l #$60000, $8(a2) */ wr32(m, r->a[2] + 0x8u, 0x00060000u);
    /* 0x0848D0 move.l #$1, $c(a2) */ wr32(m, r->a[2] + 0xCu, 0x1u);
    /* 0x0848D8 move.l #$84d3e, $10(a2) */ wr32(m, r->a[2] + 0x10u, 0x00084D3Eu);
    /* 0x0848E0 move.w #$30, $18(a2) */ wr16(m, r->a[2] + 0x18u, 0x30u);
    /* 0x0848E6 jsr $24d6.l */ push_long(m, r, 0x000848ECu); r->pc = 0x24D6u; return 0;
L0848EC:
    /* 0x0848EC lea.l $62b000.l, a0 */ r->a[0] = 0x0062B000u;
    /* 0x0848F2 adda.w -$7ef8(a5), a0 */ r->a[0] = r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    /* 0x0848F6 move.l #$700c700c, d0 */ r->d[0] = 0x700C700Cu;
    /* 0x0848FC move.w #$6f, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x6Fu);
L084900:
    /* 0x084900 move.l d0, (a0)+ */ wr32(m, r->a[0], r->d[0]); r->a[0] += 4u;
    /* 0x084902 dbra d7, $84900 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L084900;
    /* 0x084906 move.l #$8490e, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x0008490Eu);
L08490E:    /* handler stored in -$c(a2) */
    /* 0x08490E jsr $84ba4(pc) */ push_long(m, r, 0x00084912u); r->pc = 0x00084BA4u; return 0;
}
