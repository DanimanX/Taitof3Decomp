#include "kk_auto.h"

/* ROM 0x088B10: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_088B0E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00088B10u: goto L088B10;
    case 0x00088B1Eu: goto L088B1E;
    case 0x00088B2Cu: goto L088B2C;
    case 0x00088B3Au: goto L088B3A;
    case 0x00088B42u: goto L088B42;
    case 0x00088B52u: goto L088B52;
    case 0x00088B60u: goto L088B60;
    case 0x00088B6Eu: goto L088B6E;
    case 0x00088B76u: goto L088B76;
    case 0x00088B84u: goto L088B84;
    case 0x00088B8Cu: goto L088B8C;
    case 0x00088BC0u: goto L088BC0;
    case 0x00088BD4u: goto L088BD4;
    case 0x00088BFEu: goto L088BFE;
    case 0x00088C0Eu: goto L088C0E;
    case 0x00088C36u: goto L088C36;
    case 0x00088C56u: goto L088C56;
    case 0x00088C76u: goto L088C76;
    case 0x00088C80u: goto L088C80;
    case 0x00088C9Au: goto L088C9A;
    case 0x00088CB2u: goto L088CB2;
    case 0x00088CC0u: goto L088CC0;
    case 0x00088CC6u: goto L088CC6;
    case 0x00088CD8u: goto L088CD8;
    default: return -1;
    }
L088B10:
    /* 0x088B10 move.l #$ee0001f, d0 */ r->d[0] = 0x0EE0001Fu;
    /* 0x088B16 lea.l $8898c(pc), a0 */ r->a[0] = 0x0008898Cu;
    /* 0x088B1A jsr $87492(pc) */ push_long(m, r, 0x00088B1Eu); r->pc = 0x00087492u; return 0;
L088B1E:
    /* 0x088B1E move.l #$e00001f, d0 */ r->d[0] = 0x0E00001Fu;
    /* 0x088B24 lea.l $889cc(pc), a0 */ r->a[0] = 0x000889CCu;
    /* 0x088B28 jsr $87492(pc) */ push_long(m, r, 0x00088B2Cu); r->pc = 0x00087492u; return 0;
L088B2C:
    /* 0x088B2C move.l #$e20001f, d0 */ r->d[0] = 0x0E20001Fu;
    /* 0x088B32 lea.l $88a0c(pc), a0 */ r->a[0] = 0x00088A0Cu;
    /* 0x088B36 jsr $87492(pc) */ push_long(m, r, 0x00088B3Au); r->pc = 0x00087492u; return 0;
L088B3A:
    /* 0x088B3A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088B3E jsr $a86.w */ push_long(m, r, 0x00088B42u); r->pc = 0xA86u; return 0;
L088B42:
    /* 0x088B42 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088B44 move.l #$1320001f, d0 */ r->d[0] = 0x1320001Fu;
    /* 0x088B4A lea.l $88a4c(pc), a0 */ r->a[0] = 0x00088A4Cu;
    /* 0x088B4E jsr $87492(pc) */ push_long(m, r, 0x00088B52u); r->pc = 0x00087492u; return 0;
L088B52:
    /* 0x088B52 move.l #$1340001f, d0 */ r->d[0] = 0x1340001Fu;
    /* 0x088B58 lea.l $88a8c(pc), a0 */ r->a[0] = 0x00088A8Cu;
    /* 0x088B5C jsr $87492(pc) */ push_long(m, r, 0x00088B60u); r->pc = 0x00087492u; return 0;
L088B60:
    /* 0x088B60 move.l #$1360001f, d0 */ r->d[0] = 0x1360001Fu;
    /* 0x088B66 lea.l $88acc(pc), a0 */ r->a[0] = 0x00088ACCu;
    /* 0x088B6A jsr $87492(pc) */ push_long(m, r, 0x00088B6Eu); r->pc = 0x00087492u; return 0;
L088B6E:
    /* 0x088B6E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088B72 jsr $a86.w */ push_long(m, r, 0x00088B76u); r->pc = 0xA86u; return 0;
L088B76:
    /* 0x088B76 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088B78 move.w #$4, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x4u);
    /* 0x088B7C move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x088B7E jsr $43434.l */ push_long(m, r, 0x00088B84u); r->pc = 0x00043434u; return 0;
L088B84:
    /* 0x088B84 lea.l $88ce6(pc), a1 */ r->a[1] = 0x00088CE6u;
    /* 0x088B88 jsr $88cc6(pc) */ push_long(m, r, 0x00088B8Cu); r->pc = 0x00088CC6u; return 0;
L088B8C:
    /* 0x088B8C lea.l $612000.l, a0 */ r->a[0] = 0x00612000u;
    /* 0x088B92 lea.l $612780.l, a1 */ r->a[1] = 0x00612780u;
    /* 0x088B98 move.l #$7fffffff, d1 */ r->d[1] = 0x7FFFFFFFu;
    /* 0x088B9E moveq #$3, d7 */ r->d[7] = 0x3u;
L088BA0:
    /* 0x088BA0 moveq #$15, d6 */ r->d[6] = 0x15u;
L088BA2:
    /* 0x088BA2 move.l (a0)+, d0 */ r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    /* 0x088BA4 and.l d1, d0 */ r->d[0] = r->d[0] & r->d[1];
    /* 0x088BA6 move.l d0, (a1)+ */ wr32(m, r->a[1], r->d[0]); r->a[1] += 4u;
    /* 0x088BA8 dbra d6, $88ba2 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] - 1u); if ((uint16_t)r->d[6] != 0xFFFFu) goto L088BA2;
    /* 0x088BAC lea.l $28(a0), a0 */ r->a[0] = r->a[0] + 0x28u;
    /* 0x088BB0 lea.l -$d8(a1), a1 */ r->a[1] = r->a[1] - 0xD8u;
    /* 0x088BB4 dbra d7, $88ba0 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L088BA0;
    /* 0x088BB8 lea.l $88d12(pc), a1 */ r->a[1] = 0x00088D12u;
    /* 0x088BBC jsr $88cc6(pc) */ push_long(m, r, 0x00088BC0u); r->pc = 0x00088CC6u; return 0;
L088BC0:
    /* 0x088BC0 move.w #$c4e2, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xC4E2u);
    /* 0x088BC4 pea.l $6115c8.l */ push_long(m, r, 0x006115C8u);
    /* 0x088BCA pea.l $10d2b2.l */ push_long(m, r, 0x0010D2B2u);
    /* 0x088BD0 jsr $3fbe.w */ push_long(m, r, 0x00088BD4u); r->pc = 0x3FBEu; return 0;
L088BD4:
    /* 0x088BD4 adda.l #$a, a7 */ r->a[7] = r->a[7] + 0xAu;
    /* 0x088BDA move.l #$100000, -$7ec4(a5) */ wr32(m, r->a[5] - 0x7EC4u, 0x00100000u);
    /* 0x088BE2 move.l #$0, -$7ecc(a5) */ wr32(m, r->a[5] - 0x7ECCu, 0x0u);
    /* 0x088BEA move.w #$0, $7608(a5) */ wr16(m, r->a[5] + 0x7608u, 0x0u);
    /* 0x088BF0 move.l #$891d0, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x000891D0u);
    /* 0x088BF6 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088BFA jsr $c56.w */ push_long(m, r, 0x00088BFEu); r->pc = 0xC56u; return 0;
L088BFE:
    /* 0x088BFE addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x088C00 move.l #$88d3e, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00088D3Eu);
    /* 0x088C06 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088C0A jsr $c56.w */ push_long(m, r, 0x00088C0Eu); r->pc = 0xC56u; return 0;
L088C0E:
    /* 0x088C0E addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
L088C10:
    /* 0x088C10 move.w $7608(a5), -$7ecc(a5) */ wr16(m, r->a[5] - 0x7ECCu, rd16(m, r->a[5] + 0x7608u));
    /* 0x088C16 move.w #$1506, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x1506u);
    /* 0x088C1A move.w #$120, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x120u);
    /* 0x088C1E move.w #$10, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x10u);
    /* 0x088C22 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088C26 move.l #$40fff0, d4 */ r->d[4] = 0x0040FFF0u;
    /* 0x088C2C move.w #$332, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x332u);
    /* 0x088C30 jsr $3e3c.l */ push_long(m, r, 0x00088C36u); r->pc = 0x3E3Cu; return 0;
L088C36:
    /* 0x088C36 move.w #$1506, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x1506u);
    /* 0x088C3A move.w #$21, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x21u);
    /* 0x088C3E move.w #$10, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x10u);
    /* 0x088C42 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088C46 move.l #$40fff0, d4 */ r->d[4] = 0x0040FFF0u;
    /* 0x088C4C move.w #$232, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x232u);
    /* 0x088C50 jsr $3e3c.l */ push_long(m, r, 0x00088C56u); r->pc = 0x3E3Cu; return 0;
L088C56:
    /* 0x088C56 move.w #$1507, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x1507u);
    /* 0x088C5A move.w #$140, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x140u);
    /* 0x088C5E move.w #$20, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x20u);
    /* 0x088C62 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088C66 move.l #$43ffff, d4 */ r->d[4] = 0x0043FFFFu;
    /* 0x088C6C move.w #$334, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x334u);
    /* 0x088C70 jsr $3e3c.l */ push_long(m, r, 0x00088C76u); r->pc = 0x3E3Cu; return 0;
L088C76:
    /* 0x088C76 move.w #$150e, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x150Eu);
    /* 0x088C7A tst.b $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) == 0u;
    /* 0x088C7E beq.b $88c82 */ if (take) goto L088C82;
L088C80:
    /* 0x088C80 addq.w #$1, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x1u);
L088C82:
    /* 0x088C82 move.w #$40, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x40u);
    /* 0x088C86 move.w #$30, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x088C8A sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x088C8E moveq #$1, d4 */ r->d[4] = 0x1u;
    /* 0x088C90 move.w #$336, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x336u);
    /* 0x088C94 jsr $3e3c.l */ push_long(m, r, 0x00088C9Au); r->pc = 0x3E3Cu; return 0;
L088C9A:
    /* 0x088C9A subq.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 0x4u);
    /* 0x088C9C subq.w #$2, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - 0x2u);
    /* 0x088C9E move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x088CA2 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x088CA6 move.l #$40700000, d4 */ r->d[4] = 0x40700000u;
    /* 0x088CAC jsr $3e3c.l */ push_long(m, r, 0x00088CB2u); r->pc = 0x3E3Cu; return 0;
L088CB2:
    /* 0x088CB2 move.l -$7ecc(a5), -$7edc(a5) */ wr32(m, r->a[5] - 0x7EDCu, rd32(m, r->a[5] - 0x7ECCu));
    /* 0x088CB8 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088CBC jsr $a86.w */ push_long(m, r, 0x00088CC0u); r->pc = 0xA86u; return 0;
L088CC0:
    /* 0x088CC0 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088CC2 bra.w $88c10 */ goto L088C10;
L088CC6:
    /* 0x088CC6 moveq #$a, d7 */ r->d[7] = 0xAu;
    /* 0x088CC8 lea.l $6121d8.l, a0 */ r->a[0] = 0x006121D8u;
L088CCE:
    /* 0x088CCE movem.l d7/a0-a1, -(a7) */ push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    /* 0x088CD2 movea.l (a1), a1 */ r->a[1] = rd32(m, r->a[1]);
    /* 0x088CD4 jsr $4098.w */ push_long(m, r, 0x00088CD8u); r->pc = 0x4098u; return 0;
L088CD8:
    /* 0x088CD8 movem.l (a7)+, d7/a0-a1 */ r->d[7] = rd32(m, r->a[7]);
    r->a[0] = rd32(m, r->a[7] + 0x4u);
    r->a[1] = rd32(m, r->a[7] + 0x8u);
    r->a[7] += 12u;
    /* 0x088CDC subq.l #$8, a0 */ r->a[0] = r->a[0] - 0x8u;
    /* 0x088CDE addq.l #$4, a1 */ r->a[1] = r->a[1] + 0x4u;
    /* 0x088CE0 dbra d7, $88cce */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L088CCE;
    /* 0x088CE4 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
