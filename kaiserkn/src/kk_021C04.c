/* ROM 0x021C04: projectile task (A2 popped from the task stack, owner A3 = +0x2C): speed by level +0x56, animation by level and by the
 * floor type under it (0x04F858), flies with 0x0220B6 until +0x54 is set, then spawns task 0x44 and ends. */
#include "kk_auto.h"

int Kk_021C04(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00021C04u: goto L_021C04;
    case 0x00021CB0u: goto L_021CB0;
    case 0x00021CDCu: goto L_021CDC;
    default: return -1;
    }

L_021C04:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021C04 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x021C06 movea.l $2c(a2), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021C0A move.w $56(a2), d0 */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x000215ECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x021C0E move.l $f9dc(a16, d0.w * 4), $34(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x021C16 clr.l $3c(a2) */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0004u)); /* 0x021C1A addq.w #$4, $12(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0625u);                                 /* 0x021C1E move.w #$625, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021C24 clr.w $e(a2) */
    wr16(m, r->a[2] + 0x8u, 0u);                                       /* 0x021C28 clr.w $8(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021C2C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021C30 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021C34 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x0010u);                                 /* 0x021C38 move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021C3E clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x021C42 clr.w $6a(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x021C46 moveq #$ff, d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_021C54;          /* 0x021C48..0x021C4E btst.b #$0, $c(a2) ; beq.b $21c54 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x021C50 neg.l $34(a2) */
L_021C54:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021C54 move.w $4(a2), d0 */
    push_long(m, r, 0x00021C5Eu);                                      /* 0x021C58..0x021C5E jsr $4f858.l ; beq.b $21c8a */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_021C8A;
    if ((uint16_t)r->d[0] != 0x0002u) goto L_021C8A;                   /* 0x021C60..0x021C64 cmpi.w #$2, d0 ; bne.b $21c8a */
    r->a[4] = 0x00022AC4u;                                             /* 0x021C66 lea.l $22ac4(pc), a4 */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x021C6A move.w #$3a, $12(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 2) goto L_021CA6;          /* 0x021C70..0x021C76 cmpi.w #$2, $56(a2) ; blt.b $21ca6 */
    r->a[4] = 0x00022CECu;                                             /* 0x021C78 lea.l $22cec(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 4) goto L_021CA6;          /* 0x021C7C..0x021C82 cmpi.w #$4, $56(a2) ; blt.b $21ca6 */
    r->a[4] = 0x00022F62u;                                             /* 0x021C84 lea.l $22f62(pc), a4 */
    goto L_021CA6;                                                     /* 0x021C88 bra.b $21ca6 */
L_021C8A:
    r->a[4] = 0x000229D4u;                                             /* 0x021C8A lea.l $229d4(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 2) goto L_021CA6;          /* 0x021C8E..0x021C94 cmpi.w #$2, $56(a2) ; blt.b $21ca6 */
    r->a[4] = 0x00022BC8u;                                             /* 0x021C96 lea.l $22bc8(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 4) goto L_021CA6;          /* 0x021C9A..0x021CA0 cmpi.w #$4, $56(a2) ; blt.b $21ca6 */
    r->a[4] = 0x00022E24u;                                             /* 0x021CA2 lea.l $22e24(pc), a4 */
L_021CA6:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_021CB2;                 /* 0x021CA6..0x021CAA tst.w $54(a2) ; bne.b $21cb2 */
    push_long(m, r, 0x00021CB0u);                                      /* 0x021CAC jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021CB0:
    goto L_021CA6;                                                     /* 0x021CB0 bra.b $21ca6 */
L_021CB2:
    wr16(m, r->a[2] + 0x12u, 0x0014u);                                 /* 0x021CB2 move.w #$14, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_021CC4;            /* 0x021CB8..0x021CBE cmpi.w #$6, $14(a3) ; beq.b $21cc4 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x021CC0 addq.w #$2, $12(a2) */
L_021CC4:
    push_long(m, r, r->a[2]);                                          /* 0x021CC4 move.l a2, -(a7) */
    push_word(m, r, 0x0044u);                                          /* 0x021CC6 move.w #$44, -(a7) */
    push_long(m, r, 0x00021CCEu);                                      /* 0x021CCA jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021CCE addq.l #$6, a7 */
    push_long(m, r, 0x00021CD4u);                                      /* 0x021CD0 jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021CD4 move.w #$1, -(a7) */
    push_long(m, r, 0x00021CDCu);                                      /* 0x021CD8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021CDC:
    r->a[7] += 2u;                                                     /* 0x021CDC addq.l #$2, a7 */
    push_long(m, r, 0x00021CE2u);                                      /* 0x021CDE jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x00021CE6u);                                      /* 0x021CE2 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                    /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                         /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                               /* 0x000D08 bra.w $a92 */
    return 0;
}
