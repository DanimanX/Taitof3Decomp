#include "kk_auto.h"

/* ROM 0x088088: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088088(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00088088u: goto L088088;
    case 0x000880AEu: goto L0880AE;
    case 0x000880B2u: goto L0880B2;
    case 0x000880BAu: goto L0880BA;
    case 0x000880C4u: goto L0880C4;
    case 0x000880D0u: goto L0880D0;
    case 0x000880FEu: goto L0880FE;
    case 0x00088106u: goto L088106;
    case 0x00088110u: goto L088110;
    case 0x0008811Cu: goto L08811C;
    case 0x00088122u: goto L088122;
    case 0x0008812Au: goto L08812A;
    case 0x00088142u: goto L088142;
    case 0x0008815Eu: goto L08815E;
    case 0x00088166u: goto L088166;
    case 0x00088170u: goto L088170;
    case 0x0008817Cu: goto L08817C;
    case 0x000881A0u: goto L0881A0;
    case 0x000881A8u: goto L0881A8;
    case 0x000881B2u: goto L0881B2;
    case 0x000881BEu: goto L0881BE;
    case 0x000881CAu: goto L0881CA;
    case 0x000881D2u: goto L0881D2;
    case 0x000881D6u: goto L0881D6;
    case 0x000881DEu: goto L0881DE;
    case 0x000881F8u: goto L0881F8;
    case 0x00088210u: goto L088210;
    default: return -1;
    }
L088088:
    /* 0x088088 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08808C move.l #$3b80000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x03B80000u);
    /* 0x088094 move.l #$380000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00380000u);
    /* 0x08809C move.w #$1, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x1u);
    /* 0x0880A2 lea.l $88222(pc), a0 */ r->a[0] = 0x00088222u;
    /* 0x0880A6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0880AA jsr $87514(pc) */ push_long(m, r, 0x000880AEu); r->pc = 0x00087514u; return 0;
L0880AE:
    /* 0x0880AE jsr $881d6(pc) */ push_long(m, r, 0x000880B2u); r->pc = 0x000881D6u; return 0;
L0880B2:
    /* 0x0880B2 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0880B6 jsr $a86.w */ push_long(m, r, 0x000880BAu); r->pc = 0xA86u; return 0;
L0880BA:
    /* 0x0880BA addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0880BC cmpi.b #$10, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x10u;
    /* 0x0880C2 bne.b $880ae */ if (take) goto L0880AE;
L0880C4:
    /* 0x0880C4 lea.l $88228(pc), a0 */ r->a[0] = 0x00088228u;
    /* 0x0880C8 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0880CC jsr $87514(pc) */ push_long(m, r, 0x000880D0u); r->pc = 0x00087514u; return 0;
L0880D0:
    /* 0x0880D0 move.l #$30000, d7 */ r->d[7] = 0x00030000u;
L0880D6:
    /* 0x0880D6 subi.l #$30000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x00030000u);
    /* 0x0880DE cmpi.l #$8823c, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x0008823Cu;
    /* 0x0880E6 bcs.b $880fa */ if (take) goto L0880FA;
    /* 0x0880E8 subi.l #$2000, d7 */ r->d[7] = r->d[7] - 0x2000u;
    /* 0x0880EE add.l d7, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[7]);
    /* 0x0880F2 subi.l #$c000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0xC000u);
L0880FA:
    /* 0x0880FA jsr $881d6(pc) */ push_long(m, r, 0x000880FEu); r->pc = 0x000881D6u; return 0;
L0880FE:
    /* 0x0880FE move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088102 jsr $a86.w */ push_long(m, r, 0x00088106u); r->pc = 0xA86u; return 0;
L088106:
    /* 0x088106 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088108 cmpi.b #$20, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x20u;
    /* 0x08810E bne.b $880d6 */ if (take) goto L0880D6;
L088110:
    /* 0x088110 lea.l $88242(pc), a0 */ r->a[0] = 0x00088242u;
    /* 0x088114 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088118 jsr $87514(pc) */ push_long(m, r, 0x0008811Cu); r->pc = 0x00087514u; return 0;
L08811C:
    /* 0x08811C moveq #$f, d7 */ r->d[7] = 0xFu;
L08811E:
    /* 0x08811E jsr $881d6(pc) */ push_long(m, r, 0x00088122u); r->pc = 0x000881D6u; return 0;
L088122:
    /* 0x088122 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088126 jsr $a86.w */ push_long(m, r, 0x0008812Au); r->pc = 0xA86u; return 0;
L08812A:
    /* 0x08812A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08812C dbra d7, $8811e */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L08811E;
    /* 0x088130 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x088136 lea.l $88248(pc), a0 */ r->a[0] = 0x00088248u;
    /* 0x08813A lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08813E jsr $87514(pc) */ push_long(m, r, 0x00088142u); r->pc = 0x00087514u; return 0;
L088142:
    /* 0x088142 move.l #$48000, d7 */ r->d[7] = 0x00048000u;
L088148:
    /* 0x088148 subi.l #$2c00, d7 */ r->d[7] = r->d[7] - 0x2C00u;
    /* 0x08814E add.l d7, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[7]);
    /* 0x088152 addi.l #$15000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00015000u);
    /* 0x08815A jsr $881d6(pc) */ push_long(m, r, 0x0008815Eu); r->pc = 0x000881D6u; return 0;
L08815E:
    /* 0x08815E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088162 jsr $a86.w */ push_long(m, r, 0x00088166u); r->pc = 0xA86u; return 0;
L088166:
    /* 0x088166 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088168 cmpi.w #$38, -$1c(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x1Cu)) >= (int16_t)(0x38u);
    /* 0x08816E bge.b $88148 */ if (take) goto L088148;
L088170:
    /* 0x088170 lea.l $88256(pc), a0 */ r->a[0] = 0x00088256u;
    /* 0x088174 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088178 jsr $87514(pc) */ push_long(m, r, 0x0008817Cu); r->pc = 0x00087514u; return 0;
L08817C:
    /* 0x08817C move.l #$14000, d7 */ r->d[7] = 0x00014000u;
    /* 0x088182 move.l #$380000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00380000u);
L08818A:
    /* 0x08818A subi.l #$1400, d7 */ r->d[7] = r->d[7] - 0x1400u;
    /* 0x088190 add.l d7, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[7]);
    /* 0x088194 addi.l #$a000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0xA000u);
    /* 0x08819C jsr $881d6(pc) */ push_long(m, r, 0x000881A0u); r->pc = 0x000881D6u; return 0;
L0881A0:
    /* 0x0881A0 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0881A4 jsr $a86.w */ push_long(m, r, 0x000881A8u); r->pc = 0xA86u; return 0;
L0881A8:
    /* 0x0881A8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0881AA cmpi.w #$38, -$1c(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x1Cu)) >= (int16_t)(0x38u);
    /* 0x0881B0 bge.b $8818a */ if (take) goto L08818A;
L0881B2:
    /* 0x0881B2 lea.l $88260(pc), a0 */ r->a[0] = 0x00088260u;
    /* 0x0881B6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0881BA jsr $87514(pc) */ push_long(m, r, 0x000881BEu); r->pc = 0x00087514u; return 0;
L0881BE:
    /* 0x0881BE move.l #$380000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00380000u);
L0881C6:
    /* 0x0881C6 jsr $881d6(pc) */ push_long(m, r, 0x000881CAu); r->pc = 0x000881D6u; return 0;
L0881CA:
    /* 0x0881CA move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0881CE jsr $a86.w */ push_long(m, r, 0x000881D2u); r->pc = 0xA86u; return 0;
L0881D2:
    /* 0x0881D2 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0881D4 bra.b $881c6 */ goto L0881C6;
L0881D6:
    /* 0x0881D6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0881DA jsr $874ba(pc) */ push_long(m, r, 0x000881DEu); r->pc = 0x000874BAu; return 0;
L0881DE:
    /* 0x0881DE move.w #$38, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x38u);
    /* 0x0881E2 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0881E6 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0881EA moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0881EC move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0881F0 move.w #$310, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x310u);
    /* 0x0881F4 jsr $87558(pc) */ push_long(m, r, 0x000881F8u); r->pc = 0x00087558u; return 0;
L0881F8:
    /* 0x0881F8 move.w #$37, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x37u);
    /* 0x0881FC move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088200 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x088202 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x088204 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x088208 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x08820C jsr $87558(pc) */ push_long(m, r, 0x00088210u); r->pc = 0x00087558u; return 0;
L088210:
    /* 0x088210 move.w -$1c(a6), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x088214 subi.w #$38, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 0x38u);
    /* 0x088218 move.w d0, $31d4(a5) */ wr16(m, r->a[5] + 0x31D4u, (uint16_t)r->d[0]);
    /* 0x08821C move.w d0, $33d4(a5) */ wr16(m, r->a[5] + 0x33D4u, (uint16_t)r->d[0]);
    /* 0x088220 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
