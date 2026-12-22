#include "kk_auto.h"

/* ROM 0x089BD8: palette tail, not counted.
 * DATA 0x089BD8-0x089BD9: final RGB word, not counted. LEA at 089C42
 * supplies eight 64-byte palettes from 0899DA to the upload at 089C4A
 * (stride at 089C62, DBRA at 089C66). Injected code begins at 089BDA.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089BD8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089BDAu: goto L089BDA;
    case 0x00089BECu: goto L089BEC;
    case 0x00089BF4u: goto L089BF4;
    case 0x00089C02u: goto L089C02;
    case 0x00089C0Au: goto L089C0A;
    case 0x00089C1Au: goto L089C1A;
    case 0x00089C28u: goto L089C28;
    case 0x00089C38u: goto L089C38;
    case 0x00089C4Eu: goto L089C4E;
    case 0x00089C5Au: goto L089C5A;
    case 0x00089C72u: goto L089C72;
    case 0x00089C88u: goto L089C88;
    case 0x00089C98u: goto L089C98;
    case 0x00089CA8u: goto L089CA8;
    case 0x00089CB8u: goto L089CB8;
    case 0x00089CC8u: goto L089CC8;
    case 0x00089CD8u: goto L089CD8;
    case 0x00089CE8u: goto L089CE8;
    case 0x00089CF8u: goto L089CF8;
    case 0x00089CFEu: goto L089CFE;
    case 0x00089D24u: goto L089D24;
    case 0x00089D28u: goto L089D28;
    case 0x00089D32u: goto L089D32;
    case 0x00089D40u: goto L089D40;
    case 0x00089D44u: goto L089D44;
    case 0x00089D4Cu: goto L089D4C;
    case 0x00089D56u: goto L089D56;
    case 0x00089D74u: goto L089D74;
    default: return -1;
    }
L089BDA:
    /* 0x089BDA clr.b $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0u);
    /* 0x089BDE move.w #$17, $45ac(a5) */ wr16(m, r->a[5] + 0x45ACu, 0x17u);
    /* 0x089BE4 clr.w d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0u);
    /* 0x089BE6 clr.w d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0u);
    /* 0x089BE8 jsr $87578(pc) */ push_long(m, r, 0x00089BECu); r->pc = 0x00087578u; return 0;
L089BEC:
    /* 0x089BEC move.w #$60, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x60u);
    /* 0x089BF0 jsr $c56.w */ push_long(m, r, 0x00089BF4u); r->pc = 0xC56u; return 0;
L089BF4:
    /* 0x089BF4 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089BF6 move.w #$7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7u);
    /* 0x089BFA move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x089BFC jsr $43434.l */ push_long(m, r, 0x00089C02u); r->pc = 0x00043434u; return 0;
L089C02:
    /* 0x089C02 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089C06 jsr $a86.w */ push_long(m, r, 0x00089C0Au); r->pc = 0xA86u; return 0;
L089C0A:
    /* 0x089C0A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089C0C move.l #$1120001f, d0 */ r->d[0] = 0x1120001Fu;
    /* 0x089C12 lea.l $86a0e(pc), a0 */ r->a[0] = 0x00086A0Eu;
    /* 0x089C16 jsr $87492(pc) */ push_long(m, r, 0x00089C1Au); r->pc = 0x00087492u; return 0;
L089C1A:
    /* 0x089C1A move.l #$89cfe, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089CFEu);
    /* 0x089C20 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089C24 jsr $c56.w */ push_long(m, r, 0x00089C28u); r->pc = 0xC56u; return 0;
L089C28:
    /* 0x089C28 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089C2A move.l #$89ee2, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089EE2u);
    /* 0x089C30 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089C34 jsr $c56.w */ push_long(m, r, 0x00089C38u); r->pc = 0xC56u; return 0;
L089C38:
    /* 0x089C38 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089C3A moveq #$7, d7 */ r->d[7] = 0x7u;
    /* 0x089C3C move.l #$1280001f, d0 */ r->d[0] = 0x1280001Fu;
    /* 0x089C42 lea.l $899da(pc), a0 */ r->a[0] = 0x000899DAu;
L089C46:
    /* 0x089C46 movem.l d0/a0, -(a7) */ push_long(m, r, r->a[0]);
    push_long(m, r, r->d[0]);
    /* 0x089C4A jsr $87492(pc) */ push_long(m, r, 0x00089C4Eu); r->pc = 0x00087492u; return 0;
L089C4E:
    /* 0x089C4E movem.l (a7)+, d0/a0 */ r->d[0] = rd32(m, r->a[7]);
    r->a[0] = rd32(m, r->a[7] + 0x4u);
    r->a[7] += 8u;
    /* 0x089C52 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089C56 jsr $a86.w */ push_long(m, r, 0x00089C5Au); r->pc = 0xA86u; return 0;
L089C5A:
    /* 0x089C5A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089C5C addi.l #$200000, d0 */ r->d[0] = r->d[0] + 0x00200000u;
    /* 0x089C62 lea.l $40(a0), a0 */ r->a[0] = r->a[0] + 0x40u;
    /* 0x089C66 dbra d7, $89c46 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L089C46;
L089C6A:
    /* 0x089C6A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089C6E jsr $a86.w */ push_long(m, r, 0x00089C72u); r->pc = 0xA86u; return 0;
L089C72:
    /* 0x089C72 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089C74 tst.b $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) == 0u;
    /* 0x089C78 beq.b $89c6a */ if (take) goto L089C6A;
    /* 0x089C7A move.l #$89fa6, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089FA6u);
    /* 0x089C80 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089C84 jsr $c56.w */ push_long(m, r, 0x00089C88u); r->pc = 0xC56u; return 0;
L089C88:
    /* 0x089C88 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089C8A move.l #$8a09a, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A09Au);
    /* 0x089C90 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089C94 jsr $c56.w */ push_long(m, r, 0x00089C98u); r->pc = 0xC56u; return 0;
L089C98:
    /* 0x089C98 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089C9A move.l #$89fc6, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089FC6u);
    /* 0x089CA0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CA4 jsr $c56.w */ push_long(m, r, 0x00089CA8u); r->pc = 0xC56u; return 0;
L089CA8:
    /* 0x089CA8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CAA move.l #$89fb6, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089FB6u);
    /* 0x089CB0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CB4 jsr $c56.w */ push_long(m, r, 0x00089CB8u); r->pc = 0xC56u; return 0;
L089CB8:
    /* 0x089CB8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CBA move.l #$89fd6, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089FD6u);
    /* 0x089CC0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CC4 jsr $c56.w */ push_long(m, r, 0x00089CC8u); r->pc = 0xC56u; return 0;
L089CC8:
    /* 0x089CC8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CCA move.l #$8a0b0, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A0B0u);
    /* 0x089CD0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CD4 jsr $c56.w */ push_long(m, r, 0x00089CD8u); r->pc = 0xC56u; return 0;
L089CD8:
    /* 0x089CD8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CDA move.l #$8a0c0, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A0C0u);
    /* 0x089CE0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CE4 jsr $c56.w */ push_long(m, r, 0x00089CE8u); r->pc = 0xC56u; return 0;
L089CE8:
    /* 0x089CE8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CEA move.l #$8a0a0, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A0A0u);
    /* 0x089CF0 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089CF4 jsr $c56.w */ push_long(m, r, 0x00089CF8u); r->pc = 0xC56u; return 0;
L089CF8:
    /* 0x089CF8 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x089CFA jsr $cfe.w */ push_long(m, r, 0x00089CFEu); r->pc = 0xCFEu; return 0;
L089CFE:
    /* 0x089CFE link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089D02 move.l #$f00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00F00000u);
    /* 0x089D0A move.l #$280000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00280000u);
    /* 0x089D12 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x089D18 lea.l $89d8c(pc), a0 */ r->a[0] = 0x00089D8Cu;
    /* 0x089D1C lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089D20 jsr $87514(pc) */ push_long(m, r, 0x00089D24u); r->pc = 0x00087514u; return 0;
L089D24:
    /* 0x089D24 jsr $89d44(pc) */ push_long(m, r, 0x00089D28u); r->pc = 0x00089D44u; return 0;
L089D28:
    /* 0x089D28 cmpi.l #$89ec0, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00089EC0u;
    /* 0x089D30 bcs.b $89d38 */ if (take) goto L089D38;
L089D32:
    /* 0x089D32 move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
L089D38:
    /* 0x089D38 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089D3C jsr $a86.w */ push_long(m, r, 0x00089D40u); r->pc = 0xA86u; return 0;
L089D40:
    /* 0x089D40 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089D42 bra.b $89d24 */ goto L089D24;
L089D44:
    /* 0x089D44 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089D48 jsr $874ba(pc) */ push_long(m, r, 0x00089D4Cu); r->pc = 0x000874BAu; return 0;
L089D4C:
    /* 0x089D4C move.w #$310, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x310u);
    /* 0x089D50 cmpi.w #$4000, d0 */ take = (uint16_t)r->d[0] < 0x4000u;
    /* 0x089D54 bcs.b $89d5e */ if (take) goto L089D5E;
L089D56:
    /* 0x089D56 andi.w #$3fff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    /* 0x089D5A move.w #$210, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x210u);
L089D5E:
    /* 0x089D5E move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x089D62 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x089D66 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x089D6A moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x089D6C move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x089D70 jsr $87558(pc) */ push_long(m, r, 0x00089D74u); r->pc = 0x00087558u; return 0;
L089D74:
    /* 0x089D74 move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x089D78 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x089D7C move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x089D7E moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x089D80 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x089D84 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x089D88 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
