#include "kk_auto.h"

/* ROM 0x088F40: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088F40(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00088F40u: goto L088F40;
    case 0x00088F9Cu: goto L088F9C;
    case 0x00088FA4u: goto L088FA4;
    case 0x00088FA8u: goto L088FA8;
    case 0x00088FBEu: goto L088FBE;
    case 0x00088FC4u: goto L088FC4;
    case 0x00088FCCu: goto L088FCC;
    case 0x00088FEEu: goto L088FEE;
    case 0x00088FF4u: goto L088FF4;
    case 0x00089032u: goto L089032;
    case 0x0008903Au: goto L08903A;
    case 0x00089044u: goto L089044;
    case 0x00089066u: goto L089066;
    case 0x00089074u: goto L089074;
    case 0x00089090u: goto L089090;
    case 0x0008909Au: goto L08909A;
    case 0x000890D8u: goto L0890D8;
    case 0x000890DCu: goto L0890DC;
    case 0x000890F4u: goto L0890F4;
    case 0x00089106u: goto L089106;
    case 0x0008910Eu: goto L08910E;
    case 0x00089126u: goto L089126;
    default: return -1;
    }
L088F40:
    /* 0x088F40 addi.l #$6800, d7 */ r->d[7] = r->d[7] + 0x6800u;
    /* 0x088F46 cmpi.l #$1d0000, d7 */ take = r->d[7] >= 0x001D0000u;
    /* 0x088F4C bcc.b $88fa8 */ if (take) goto L088FA8;
    /* 0x088F4E addi.l #$11000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00011000u);
    /* 0x088F56 move.l -$18(a6), d0 */ r->d[0] = rd32(m, r->a[6] - 0x18u);
    /* 0x088F5A subi.l #$2000, d0 */ r->d[0] = r->d[0] - 0x2000u;
    /* 0x088F60 move.l d0, -$18(a6) */ wr32(m, r->a[6] - 0x18u, r->d[0]);
    /* 0x088F64 add.l d0, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[0]);
    /* 0x088F68 move.l d7, d0 */ r->d[0] = r->d[7];
    /* 0x088F6A swap d0 */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x088F6C andi.w #$7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x7u);
    /* 0x088F70 move.w $240(a16, d0.w * 4), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x000891B2u + (uint32_t)(int16_t)r->d[0] * 4u));
    /* 0x088F76 nop  */ (void)0;
    /* 0x088F78 bchg.b #$8, d5 */ r->d[5] = r->d[5] ^ (1u << (0x8u & 31u));
    /* 0x088F7C move.w $232(a16, d0.w * 4), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x000891B0u + (uint32_t)(int16_t)r->d[0] * 4u));
    /* 0x088F82 nop  */ (void)0;
    /* 0x088F84 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088F88 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x088F8C sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088F90 move.l #$fffe, d4 */ r->d[4] = 0xFFFEu;
    /* 0x088F96 jsr $3e3c.l */ push_long(m, r, 0x00088F9Cu); r->pc = 0x3E3Cu; return 0;
L088F9C:
    /* 0x088F9C move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088FA0 jsr $a86.w */ push_long(m, r, 0x00088FA4u); r->pc = 0xA86u; return 0;
L088FA4:
    /* 0x088FA4 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088FA6 bra.b $88f40 */ goto L088F40;
L088FA8:
    /* 0x088FA8 moveq #$ff, d6 */ r->d[6] = 0xFFFFFFFFu;
    /* 0x088FAA moveq #$6, d7 */ r->d[7] = 0x6u;
    /* 0x088FAC move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088FB0 addq.w #$6, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x6u);
    /* 0x088FB2 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x088FB6 subq.w #$6, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - 0x6u);
    /* 0x088FB8 moveq #$0, d0 */ r->d[0] = 0x0u;
    /* 0x088FBA jsr $89130(pc) */ push_long(m, r, 0x00088FBEu); r->pc = 0x00089130u; return 0;
L088FBE:
    /* 0x088FBE tst.w d7 */ take = (uint16_t)r->d[7] == 0u;
    /* 0x088FC0 beq.w $89050 */ if (take) goto L089050;
L088FC4:
    /* 0x088FC4 addq.w #$1, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x1u);
    /* 0x088FC6 cmpi.w #$2, d6 */ take = (uint16_t)r->d[6] < 0x2u;
    /* 0x088FCA bcs.b $88ff4 */ if (take) goto L088FF4;
L088FCC:
    /* 0x088FCC moveq #$0, d6 */ r->d[6] = 0x0u;
    /* 0x088FCE subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u);
    /* 0x088FD0 moveq #$6, d0 */ r->d[0] = 0x6u;
    /* 0x088FD2 sub.w d7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7]);
    /* 0x088FD4 move.w d0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x088FD6 add.w d2, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2]);
    /* 0x088FD8 neg.w d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[2]);
    /* 0x088FDA addq.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x4u);
    /* 0x088FDC add.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6] - 0x20u));
    /* 0x088FE0 move.w d0, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x088FE2 add.w d3, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3]);
    /* 0x088FE4 subq.w #$4, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - 0x4u);
    /* 0x088FE6 add.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] - 0x1Cu));
    /* 0x088FEA jsr $89130(pc) */ push_long(m, r, 0x00088FEEu); r->pc = 0x00089130u; return 0;
L088FEE:
    /* 0x088FEE tst.w d7 */ take = (uint16_t)r->d[7] == 0u;
    /* 0x088FF0 beq.w $89050 */ if (take) goto L089050;
L088FF4:
    /* 0x088FF4 addi.l #$10000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00010000u);
    /* 0x088FFC move.l -$18(a6), d0 */ r->d[0] = rd32(m, r->a[6] - 0x18u);
    /* 0x089000 subi.l #$2000, d0 */ r->d[0] = r->d[0] - 0x2000u;
    /* 0x089006 move.l d0, -$18(a6) */ wr32(m, r->a[6] - 0x18u, r->d[0]);
    /* 0x08900A add.l d0, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[0]);
    /* 0x08900E movem.l d6, -(a7) */ push_long(m, r, r->d[6]);
    /* 0x089012 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x089016 addq.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x4u);
    /* 0x089018 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08901C sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x089020 subq.w #$4, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - 0x4u);
    /* 0x089022 move.l #$fffc, d4 */ r->d[4] = 0xFFFCu;
    /* 0x089028 move.w #$334, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x334u);
    /* 0x08902C moveq #$5, d6 */ r->d[6] = 0x5u;
L08902E:
    /* 0x08902E cmp.w d7, d6 */ take = (uint16_t)r->d[6] >= (uint16_t)r->d[7];
    /* 0x089030 bcc.b $89044 */ if (take) goto L089044;
L089032:
    /* 0x089032 move.w #$150c, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x150Cu);
    /* 0x089036 tst.w d6 */ take = (uint16_t)r->d[6] != 0u;
    /* 0x089038 bne.b $8903e */ if (take) goto L08903E;
L08903A:
    /* 0x08903A move.w #$150d, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x150Du);
L08903E:
    /* 0x08903E jsr $3e3c.l */ push_long(m, r, 0x00089044u); r->pc = 0x3E3Cu; return 0;
L089044:
    /* 0x089044 subq.w #$2, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 0x2u);
    /* 0x089046 addq.w #$2, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x2u);
    /* 0x089048 dbra d6, $8902e */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] - 1u); if ((uint16_t)r->d[6] != 0xFFFFu) goto L08902E;
    /* 0x08904C movem.l (a7)+, d6 */ r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
L089050:
    /* 0x089050 movem.l d6-d7, -(a7) */ push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    /* 0x089054 moveq #$6, d7 */ r->d[7] = 0x6u;
    /* 0x089056 lea.l -$ac(a6), a4 */ r->a[4] = r->a[6] - 0xACu;
L08905A:
    /* 0x08905A tst.w (a4) */ take = (int16_t)(rd16(m, r->a[4])) < (int16_t)(0u);
    /* 0x08905C bmi.w $89112 */ if (take) goto L089112;
    /* 0x089060 cmpi.w #$10, (a4) */ take = rd16(m, r->a[4]) < 0x10u;
    /* 0x089064 bcs.b $890dc */ if (take) goto L0890DC;
L089066:
    /* 0x089066 tst.l $10(a4) */ take = (int32_t)(rd32(m, r->a[4] + 0x10u)) >= (int32_t)(0u);
    /* 0x08906A bpl.b $8909a */ if (take) goto L08909A;
    /* 0x08906C cmpi.w #$70, $8(a4) */ take = (int16_t)(rd16(m, r->a[4] + 0x8u)) >= (int16_t)(0x70u);
    /* 0x089072 bge.b $8909a */ if (take) goto L08909A;
L089074:
    /* 0x089074 addq.b #$1, -$12(a6) */ wr8(m, r->a[6] - 0x12u, rd8(m, r->a[6] - 0x12u) + 0x1u);
    /* 0x089078 cmpi.b #$2, -$12(a6) */ take = rd8(m, r->a[6] - 0x12u) > 0x2u;
    /* 0x08907E bhi.w $8910e */ if (take) goto L08910E;
    /* 0x089082 clr.w (a4) */ wr16(m, r->a[4], 0u);
    /* 0x089084 clr.l $c(a4) */ wr32(m, r->a[4] + 0xCu, 0u);
    /* 0x089088 btst.b #$0, -$12(a6) */ take = (rd8(m, r->a[6] - 0x12u) & (1u << (0x0u & 7u))) != 0u;
    /* 0x08908E bne.b $890dc */ if (take) goto L0890DC;
L089090:
    /* 0x089090 move.l #$ffffffff, $c(a4) */ wr32(m, r->a[4] + 0xCu, 0xFFFFFFFFu);
    /* 0x089098 bra.b $890dc */ goto L0890DC;
L08909A:
    /* 0x08909A move.l $4(a4), d2 */ r->d[2] = rd32(m, r->a[4] + 0x4u);
    /* 0x08909E add.l $c(a4), d2 */ r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xCu);
    /* 0x0890A2 move.l d2, $4(a4) */ wr32(m, r->a[4] + 0x4u, r->d[2]);
    /* 0x0890A6 swap d2 */ r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x0890A8 move.l $8(a4), d3 */ r->d[3] = rd32(m, r->a[4] + 0x8u);
    /* 0x0890AC move.l $10(a4), d1 */ r->d[1] = rd32(m, r->a[4] + 0x10u);
    /* 0x0890B0 subi.l #$2000, d1 */ r->d[1] = r->d[1] - 0x2000u;
    /* 0x0890B6 move.l d1, $10(a4) */ wr32(m, r->a[4] + 0x10u, r->d[1]);
    /* 0x0890BA add.l d1, d3 */ r->d[3] = r->d[3] + r->d[1];
    /* 0x0890BC move.l d3, $8(a4) */ wr32(m, r->a[4] + 0x8u, r->d[3]);
    /* 0x0890C0 swap d3 */ r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x0890C2 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x0890C6 move.l #$fffd, d4 */ r->d[4] = 0xFFFDu;
    /* 0x0890CC move.w #$334, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x334u);
    /* 0x0890D0 move.w (a4), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4]));
    /* 0x0890D2 jsr $3e3c.l */ push_long(m, r, 0x000890D8u); r->pc = 0x3E3Cu; return 0;
L0890D8:
    /* 0x0890D8 bra.w $89112 */ goto L089112;
L0890DC:
    /* 0x0890DC move.w $4(a4), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x4u));
    /* 0x0890E0 move.w $8(a4), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8u));
    /* 0x0890E4 move.l #$fffd, d4 */ r->d[4] = 0xFFFDu;
    /* 0x0890EA move.w #$338, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x338u);
    /* 0x0890EE tst.l $c(a4) */ take = (int32_t)(rd32(m, r->a[4] + 0xCu)) >= (int32_t)(0u);
    /* 0x0890F2 bpl.b $890f8 */ if (take) goto L0890F8;
L0890F4:
    /* 0x0890F4 move.w #$238, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x238u);
L0890F8:
    /* 0x0890F8 move.w (a4), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4]));
    /* 0x0890FA lsr.w #$2, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[0] >> 0x2u);
    /* 0x0890FC addi.w #$12bb, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x12BBu);
    /* 0x089100 jsr $3e3c.l */ push_long(m, r, 0x00089106u); r->pc = 0x3E3Cu; return 0;
L089106:
    /* 0x089106 addq.w #$1, (a4) */ wr16(m, r->a[4], rd16(m, r->a[4]) + 0x1u);
    /* 0x089108 cmpi.w #$10, (a4) */ take = rd16(m, r->a[4]) < 0x10u;
    /* 0x08910C bcs.b $89112 */ if (take) goto L089112;
L08910E:
    /* 0x08910E move.w #$ffff, (a4) */ wr16(m, r->a[4], 0xFFFFu);
L089112:
    /* 0x089112 lea.l $14(a4), a4 */ r->a[4] = r->a[4] + 0x14u;
    /* 0x089116 dbra d7, $8905a */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L08905A;
    /* 0x08911A movem.l (a7)+, d6-d7 */ r->d[6] = rd32(m, r->a[7]);
    r->d[7] = rd32(m, r->a[7] + 0x4u);
    r->a[7] += 8u;
    /* 0x08911E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089122 jsr $a86.w */ push_long(m, r, 0x00089126u); r->pc = 0xA86u; return 0;
L089126:
    /* 0x089126 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089128 bra.w $88fbe */ goto L088FBE;
}
