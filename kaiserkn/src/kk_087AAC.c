#include "kk_auto.h"

/* ROM 0x087AAC: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_087AAC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00087AACu: goto L087AAC;
    case 0x00087AB4u: goto L087AB4;
    case 0x00087ABEu: goto L087ABE;
    case 0x00087AD6u: goto L087AD6;
    case 0x00087AE6u: goto L087AE6;
    case 0x00087AEEu: goto L087AEE;
    case 0x00087B04u: goto L087B04;
    case 0x00087B18u: goto L087B18;
    case 0x00087B20u: goto L087B20;
    case 0x00087B2Eu: goto L087B2E;
    case 0x00087B38u: goto L087B38;
    case 0x00087B3Eu: goto L087B3E;
    case 0x00087B46u: goto L087B46;
    case 0x00087B56u: goto L087B56;
    case 0x00087B64u: goto L087B64;
    case 0x00087B6Cu: goto L087B6C;
    case 0x00087B7Cu: goto L087B7C;
    case 0x00087B8Au: goto L087B8A;
    case 0x00087B92u: goto L087B92;
    case 0x00087BA2u: goto L087BA2;
    case 0x00087BB0u: goto L087BB0;
    case 0x00087BC4u: goto L087BC4;
    case 0x00087BDEu: goto L087BDE;
    case 0x00087BF8u: goto L087BF8;
    case 0x00087C1Eu: goto L087C1E;
    case 0x00087C56u: goto L087C56;
    case 0x00087C6Eu: goto L087C6E;
    case 0x00087C7Cu: goto L087C7C;
    case 0x00087CA6u: goto L087CA6;
    case 0x00087CCAu: goto L087CCA;
    case 0x00087CE2u: goto L087CE2;
    case 0x00087CE4u: goto L087CE4;
    case 0x00087CEEu: goto L087CEE;
    case 0x00087D1Au: goto L087D1A;
    case 0x00087D1Cu: goto L087D1C;
    case 0x00087D6Cu: goto L087D6C;
    case 0x00087D82u: goto L087D82;
    default: return -1;
    }
L087AAC:
    /* 0x087AAC move.w #$16, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x16u);
    /* 0x087AB0 jsr $c4c.w */ push_long(m, r, 0x00087AB4u); r->pc = 0xC4Cu; return 0;
L087AB4:
    /* 0x087AB4 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087AB6 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087ABA jsr $a86.w */ push_long(m, r, 0x00087ABEu); r->pc = 0xA86u; return 0;
L087ABE:
    /* 0x087ABE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087AC0 move.w #$fff, $40dc(a5) */ wr16(m, r->a[5] + 0x40DCu, 0xFFFu);
    /* 0x087AC6 lea.l $620400.l, a0 */ r->a[0] = 0x00620400u;
    /* 0x087ACC move.w #$2, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x2u);
    /* 0x087AD0 jsr $29da8.l */ push_long(m, r, 0x00087AD6u); r->pc = 0x00029DA8u; return 0;
L087AD6:
    /* 0x087AD6 lea.l $620600.l, a0 */ r->a[0] = 0x00620600u;
    /* 0x087ADC move.w #$c, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0xCu);
    /* 0x087AE0 jsr $29da8.l */ push_long(m, r, 0x00087AE6u); r->pc = 0x00029DA8u; return 0;
L087AE6:
    /* 0x087AE6 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087AEA jsr $a86.w */ push_long(m, r, 0x00087AEEu); r->pc = 0xA86u; return 0;
L087AEE:
    /* 0x087AEE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087AF0 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x087AF4 lea.l $620800.l, a0 */ r->a[0] = 0x00620800u;
    /* 0x087AFA move.w #$a, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0xAu);
    /* 0x087AFE jsr $29da8.l */ push_long(m, r, 0x00087B04u); r->pc = 0x00029DA8u; return 0;
L087B04:
    /* 0x087B04 move.b #$a, $40d8(a5) */ wr8(m, r->a[5] + 0x40D8u, 0xAu);
    /* 0x087B0A move.l #$87d88, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00087D88u);
    /* 0x087B10 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x087B14 jsr $c56.w */ push_long(m, r, 0x00087B18u); r->pc = 0xC56u; return 0;
L087B18:
    /* 0x087B18 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x087B1A jsr $439cc.l */ push_long(m, r, 0x00087B20u); r->pc = 0x000439CCu; return 0;
L087B20:
    /* 0x087B20 move.l #$86af8, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00086AF8u);
    /* 0x087B26 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x087B2A jsr $c56.w */ push_long(m, r, 0x00087B2Eu); r->pc = 0xC56u; return 0;
L087B2E:
    /* 0x087B2E addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x087B30 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087B34 jsr $a86.w */ push_long(m, r, 0x00087B38u); r->pc = 0xA86u; return 0;
L087B38:
    /* 0x087B38 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087B3A jsr $268e.w */ push_long(m, r, 0x00087B3Eu); r->pc = 0x268Eu; return 0;
L087B3E:
    /* 0x087B3E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087B42 jsr $a86.w */ push_long(m, r, 0x00087B46u); r->pc = 0xA86u; return 0;
L087B46:
    /* 0x087B46 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087B48 move.l #$e20001f, d0 */ r->d[0] = 0x0E20001Fu;
    /* 0x087B4E lea.l $8795c(pc), a0 */ r->a[0] = 0x0008795Cu;
    /* 0x087B52 jsr $87492(pc) */ push_long(m, r, 0x00087B56u); r->pc = 0x00087492u; return 0;
L087B56:
    /* 0x087B56 move.l #$e40001f, d0 */ r->d[0] = 0x0E40001Fu;
    /* 0x087B5C lea.l $8799c(pc), a0 */ r->a[0] = 0x0008799Cu;
    /* 0x087B60 jsr $87492(pc) */ push_long(m, r, 0x00087B64u); r->pc = 0x00087492u; return 0;
L087B64:
    /* 0x087B64 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087B68 jsr $a86.w */ push_long(m, r, 0x00087B6Cu); r->pc = 0xA86u; return 0;
L087B6C:
    /* 0x087B6C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087B6E move.l #$e00001f, d0 */ r->d[0] = 0x0E00001Fu;
    /* 0x087B74 lea.l $8791c(pc), a0 */ r->a[0] = 0x0008791Cu;
    /* 0x087B78 jsr $87492(pc) */ push_long(m, r, 0x00087B7Cu); r->pc = 0x00087492u; return 0;
L087B7C:
    /* 0x087B7C move.l #$e60001f, d0 */ r->d[0] = 0x0E60001Fu;
    /* 0x087B82 lea.l $879dc(pc), a0 */ r->a[0] = 0x000879DCu;
    /* 0x087B86 jsr $87492(pc) */ push_long(m, r, 0x00087B8Au); r->pc = 0x00087492u; return 0;
L087B8A:
    /* 0x087B8A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087B8E jsr $a86.w */ push_long(m, r, 0x00087B92u); r->pc = 0xA86u; return 0;
L087B92:
    /* 0x087B92 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087B94 move.l #$1340001f, d0 */ r->d[0] = 0x1340001Fu;
    /* 0x087B9A lea.l $87a1c(pc), a0 */ r->a[0] = 0x00087A1Cu;
    /* 0x087B9E jsr $87492(pc) */ push_long(m, r, 0x00087BA2u); r->pc = 0x00087492u; return 0;
L087BA2:
    /* 0x087BA2 move.l #$1360001f, d0 */ r->d[0] = 0x1360001Fu;
    /* 0x087BA8 lea.l $87a5c(pc), a0 */ r->a[0] = 0x00087A5Cu;
    /* 0x087BAC jsr $87492(pc) */ push_long(m, r, 0x00087BB0u); r->pc = 0x00087492u; return 0;
L087BB0:
    /* 0x087BB0 move.w #$c4e4, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xC4E4u);
    /* 0x087BB4 pea.l $6103d0.l */ push_long(m, r, 0x006103D0u);
    /* 0x087BBA pea.l $10a466.l */ push_long(m, r, 0x0010A466u);
    /* 0x087BC0 jsr $3fbe.w */ push_long(m, r, 0x00087BC4u); r->pc = 0x3FBEu; return 0;
L087BC4:
    /* 0x087BC4 adda.l #$a, a7 */ r->a[7] = r->a[7] + 0xAu;
    /* 0x087BCA move.w #$c4e2, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xC4E2u);
    /* 0x087BCE pea.l $610750.l */ push_long(m, r, 0x00610750u);
    /* 0x087BD4 pea.l $10a422.l */ push_long(m, r, 0x0010A422u);
    /* 0x087BDA jsr $3fbe.w */ push_long(m, r, 0x00087BDEu); r->pc = 0x3FBEu; return 0;
L087BDE:
    /* 0x087BDE adda.l #$a, a7 */ r->a[7] = r->a[7] + 0xAu;
    /* 0x087BE4 move.w #$c4e0, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xC4E0u);
    /* 0x087BE8 pea.l $610950.l */ push_long(m, r, 0x00610950u);
    /* 0x087BEE pea.l $10a46c.l */ push_long(m, r, 0x0010A46Cu);
    /* 0x087BF4 jsr $3fbe.w */ push_long(m, r, 0x00087BF8u); r->pc = 0x3FBEu; return 0;
L087BF8:
    /* 0x087BF8 adda.l #$a, a7 */ r->a[7] = r->a[7] + 0xAu;
    /* 0x087BFE move.w #$c4e6, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0xC4E6u);
    /* 0x087C02 lea.l $612c10.l, a0 */ r->a[0] = 0x00612C10u;
    /* 0x087C08 moveq #$7, d7 */ r->d[7] = 0x7u;
L087C0A:
    /* 0x087C0A move.w d4, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[4]);
    /* 0x087C0C move.l a0, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], r->a[0]);
    /* 0x087C0E move.w d7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7]);
    /* 0x087C10 andi.w #$3, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3u);
    /* 0x087C14 move.l $fe86(a16, d0.w * 4), -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, 0x00087A9Cu + (uint32_t)(int16_t)r->d[0] * 4u));
    /* 0x087C1A jsr $3fbe.w */ push_long(m, r, 0x00087C1Eu); r->pc = 0x3FBEu; return 0;
L087C1E:
    /* 0x087C1E addq.l #$4, a7 */ r->a[7] = r->a[7] + 0x4u;
    /* 0x087C20 movea.l (a7)+, a0 */ r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x087C22 move.w (a7)+, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[7])); r->a[7] += 2u;
    /* 0x087C24 lea.l $10(a0), a0 */ r->a[0] = r->a[0] + 0x10u;
    /* 0x087C28 dbra d7, $87c0a */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L087C0A;
    /* 0x087C2C move.l #$ffffb000, $45c4(a5) */ wr32(m, r->a[5] + 0x45C4u, 0xFFFFB000u);
    /* 0x087C34 move.l #$ff900000, $7608(a5) */ wr32(m, r->a[5] + 0x7608u, 0xFF900000u);
    /* 0x087C3C move.w #$21, -$7ee4(a5) */ wr16(m, r->a[5] - 0x7EE4u, 0x21u);
    /* 0x087C42 move.w #$fff8, -$7eec(a5) */ wr16(m, r->a[5] - 0x7EECu, 0xFFF8u);
    /* 0x087C48 move.l #$87eca, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00087ECAu);
    /* 0x087C4E move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x087C52 jsr $c56.w */ push_long(m, r, 0x00087C56u); r->pc = 0xC56u; return 0;
L087C56:
    /* 0x087C56 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x087C58 clr.w -$20(a6) */ wr16(m, r->a[6] - 0x20u, 0u);
    /* 0x087C5C move.l $7608(a5), d0 */ r->d[0] = rd32(m, r->a[5] + 0x7608u);
    /* 0x087C60 addi.l #$28000, d0 */ r->d[0] = r->d[0] + 0x00028000u;
    /* 0x087C66 move.l d0, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, r->d[0]);
    /* 0x087C6A move.w #$2bc, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(0x2BCu);
L087C6E:
    /* 0x087C6E subq.w #$1, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 0x1u); take = (int16_t)(uint16_t)r->d[6] < 0;
    /* 0x087C70 bmi.w $87ce4 */ if (take) goto L087CE4;
    /* 0x087C74 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087C78 jsr $a86.w */ push_long(m, r, 0x00087C7Cu); r->pc = 0xA86u; return 0;
L087C7C:
    /* 0x087C7C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087C7E addi.l #$1800, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + 0x1800u);
    /* 0x087C86 addi.l #$1800, $7608(a5) */ wr32(m, r->a[5] + 0x7608u, rd32(m, r->a[5] + 0x7608u) + 0x1800u);
    /* 0x087C8E move.l -$1c(a6), d7 */ r->d[7] = rd32(m, r->a[6] - 0x1Cu);
    /* 0x087C92 addi.l #$4000, d7 */ r->d[7] = r->d[7] + 0x4000u;
    /* 0x087C98 sub.l $7608(a5), d7 */ r->d[7] = r->d[7] - rd32(m, r->a[5] + 0x7608u);
    /* 0x087C9C asr.l #$6, d7 */ r->d[7] = (int32_t)r->d[7] >> 0x6u;
    /* 0x087C9E cmpi.l #$200, d7 */ take = (int32_t)(r->d[7]) <= (int32_t)(0x200u);
    /* 0x087CA4 ble.b $87cac */ if (take) goto L087CAC;
L087CA6:
    /* 0x087CA6 move.l #$200, d7 */ r->d[7] = 0x200u;
L087CAC:
    /* 0x087CAC add.l d7, $7608(a5) */ wr32(m, r->a[5] + 0x7608u, rd32(m, r->a[5] + 0x7608u) + r->d[7]);
    /* 0x087CB0 addi.l #$1800, d7 */ r->d[7] = r->d[7] + 0x1800u;
    /* 0x087CB6 move.l #$1000, d0 */ r->d[0] = 0x1000u;
    /* 0x087CBC sub.l $45c4(a5), d0 */ r->d[0] = r->d[0] - rd32(m, r->a[5] + 0x45C4u);
    /* 0x087CC0 asr.l #$5, d0 */ r->d[0] = (int32_t)r->d[0] >> 0x5u;
    /* 0x087CC2 cmpi.l #$40, d0 */ take = (int32_t)(r->d[0]) <= (int32_t)(0x40u);
    /* 0x087CC8 ble.b $87ccc */ if (take) goto L087CCC;
L087CCA:
    /* 0x087CCA moveq #$40, d0 */ r->d[0] = 0x40u;
L087CCC:
    /* 0x087CCC add.l d0, $45c4(a5) */ wr32(m, r->a[5] + 0x45C4u, rd32(m, r->a[5] + 0x45C4u) + r->d[0]);
    /* 0x087CD0 move.l d7, d0 */ r->d[0] = r->d[7];
    /* 0x087CD2 asl.l #$6, d0 */ r->d[0] = (uint32_t)r->d[0] << 0x6u;
    /* 0x087CD4 sub.l d0, -$7ec4(a5) */ wr32(m, r->a[5] - 0x7EC4u, rd32(m, r->a[5] - 0x7EC4u) - r->d[0]);
    /* 0x087CD8 asr.l #$7, d0 */ r->d[0] = (int32_t)r->d[0] >> 0x7u;
    /* 0x087CDA sub.l d0, -$7ee4(a5) */ wr32(m, r->a[5] - 0x7EE4u, rd32(m, r->a[5] - 0x7EE4u) - r->d[0]);
    /* 0x087CDE jsr $87d1c(pc) */ push_long(m, r, 0x00087CE2u); r->pc = 0x00087D1Cu; return 0;
L087CE2:
    /* 0x087CE2 bra.b $87c6e */ goto L087C6E;
L087CE4:
    /* 0x087CE4 moveq #$0, d5 */ r->d[5] = 0x0u;
L087CE6:
    /* 0x087CE6 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087CEA jsr $a86.w */ push_long(m, r, 0x00087CEEu); r->pc = 0xA86u; return 0;
L087CEE:
    /* 0x087CEE addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087CF0 addi.l #$1800, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + 0x1800u);
    /* 0x087CF8 subi.l #$9, d7 */ r->d[7] = r->d[7] - 0x9u;
    /* 0x087CFE add.l d7, $7608(a5) */ wr32(m, r->a[5] + 0x7608u, rd32(m, r->a[5] + 0x7608u) + r->d[7]);
    /* 0x087D02 addq.l #$4, d5 */ r->d[5] = r->d[5] + 0x4u;
    /* 0x087D04 add.l d5, $45c4(a5) */ wr32(m, r->a[5] + 0x45C4u, rd32(m, r->a[5] + 0x45C4u) + r->d[5]);
    /* 0x087D08 move.l d7, d0 */ r->d[0] = r->d[7];
    /* 0x087D0A asl.l #$6, d0 */ r->d[0] = (uint32_t)r->d[0] << 0x6u;
    /* 0x087D0C sub.l d0, -$7ec4(a5) */ wr32(m, r->a[5] - 0x7EC4u, rd32(m, r->a[5] - 0x7EC4u) - r->d[0]);
    /* 0x087D10 asr.l #$6, d0 */ r->d[0] = (int32_t)r->d[0] >> 0x6u;
    /* 0x087D12 sub.l d0, -$7ee4(a5) */ wr32(m, r->a[5] - 0x7EE4u, rd32(m, r->a[5] - 0x7EE4u) - r->d[0]);
    /* 0x087D16 jsr $87d1c(pc) */ push_long(m, r, 0x00087D1Au); r->pc = 0x00087D1Cu; return 0;
L087D1A:
    /* 0x087D1A bra.b $87ce6 */ goto L087CE6;
L087D1C:
    /* 0x087D1C movem.l d0-d6/a0-a1, -(a7) */ push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x087D20 move.w -$20(a6), d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x087D24 addi.w #$55, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x55u);
    /* 0x087D28 andi.w #$1ff, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] & 0x1FFu);
    /* 0x087D2C move.w d6, -$20(a6) */ wr16(m, r->a[6] - 0x20u, (uint16_t)r->d[6]);
    /* 0x087D30 lsr.w #$8, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[6] >> 0x8u);
    /* 0x087D32 move.w #$200, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x200u);
    /* 0x087D36 move.l -$1c(a6), d2 */ r->d[2] = rd32(m, r->a[6] - 0x1Cu);
    /* 0x087D3A sub.l $7608(a5), d2 */ r->d[2] = r->d[2] - rd32(m, r->a[5] + 0x7608u);
    /* 0x087D3E divs.w d1, d2 */ { int64_t v = (int32_t)r->d[2], divisor = (int16_t)(uint16_t)r->d[1]; if (!divisor) return -1; int64_t q = v / divisor; if (q >= -32768 && q <= 32767) r->d[2] = ((uint32_t)(v % divisor) << 16) | (uint16_t)q; } /* impossible, the divisor is the constant 0x200 */
    /* 0x087D40 neg.w d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[2]);
    /* 0x087D42 addi.w #$a0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0xA0u);
    /* 0x087D46 move.l #$ffff9000, d3 */ r->d[3] = 0xFFFF9000u;
    /* 0x087D4C sub.l $45c4(a5), d3 */ r->d[3] = r->d[3] - rd32(m, r->a[5] + 0x45C4u);
    /* 0x087D50 divs.w d1, d3 */ { int64_t v = (int32_t)r->d[3], divisor = (int16_t)(uint16_t)r->d[1]; if (!divisor) return -1; int64_t q = v / divisor; if (q >= -32768 && q <= 32767) r->d[3] = ((uint32_t)(v % divisor) << 16) | (uint16_t)q; } /* impossible, the divisor is the constant 0x200 */
    /* 0x087D52 addi.w #$80, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x80u);
    /* 0x087D56 move.l #$100, d4 */ r->d[4] = 0x100u;
    /* 0x087D5C move.w #$334, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x334u);
    /* 0x087D60 move.w d6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6]);
    /* 0x087D62 addi.w #$14ef, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x14EFu);
    /* 0x087D66 jsr $3e3c.l */ push_long(m, r, 0x00087D6Cu); r->pc = 0x3E3Cu; return 0;
L087D6C:
    /* 0x087D6C move.l #$101, d4 */ r->d[4] = 0x101u;
    /* 0x087D72 move.w #$336, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x336u);
    /* 0x087D76 move.w d6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6]);
    /* 0x087D78 addi.w #$14f1, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x14F1u);
    /* 0x087D7C jsr $3e3c.l */ push_long(m, r, 0x00087D82u); r->pc = 0x3E3Cu; return 0;
L087D82:
    /* 0x087D82 movem.l (a7)+, d0-d6/a0-a1 */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->d[6] = rd32(m, r->a[7] + 0x18u);
    r->a[0] = rd32(m, r->a[7] + 0x1Cu);
    r->a[1] = rd32(m, r->a[7] + 0x20u);
    r->a[7] += 36u;
    /* 0x087D86 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
