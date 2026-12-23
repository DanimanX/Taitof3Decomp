/* ROM 0x02160C: lobbed projectile task (A2 popped from the task stack, owner A3 = +0x2C): speed by level from 0x021588, falls with
 * gravity -0x8000, bounces at the floor, flies with 0x0220B6 until +0x54 is set, then spawns task 0x45 and ends. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_02160C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002160Cu: goto L_02160C;
    case 0x000216AAu: goto L_0216AA;
    case 0x000216D6u: goto L_0216D6;
    case 0x00022142u: goto L_022142;
    default: return -1;
    }

L_02160C:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x02160C movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x02160E movea.l $2c(a2), a3 */
    r->a[4] = 0x00022198u;                                             /* 0x021612 lea.l $22198(pc), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x021616 move.w $4(a2), d0 */
    push_long(m, r, 0x00021620u);                                      /* 0x02161A..0x021620 jsr $4f858.l ; beq.b $21632 */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_021632;
    if ((uint16_t)r->d[0] != 0x0002u) goto L_021632;                   /* 0x021622..0x021626 cmpi.w #$2, d0 ; bne.b $21632 */
    r->a[4] = 0x00022206u;                                             /* 0x021628 lea.l $22206(pc), a4 */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x02162C move.w #$3a, $12(a2) */
L_021632:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021632 move.w $56(a2), d0 */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x00021588u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x021636 move.l $ff50(a16, d0.w * 4), $34(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0000u);                                 /* 0x02163E move.w #$0, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021644 clr.w $e(a2) */
    r->d[1] = 0x00500000u;                                             /* 0x021648 move.l #$500000, d1 */
    wr32(m, r->a[2] + 0x8u, 0x00400000u);                              /* 0x02164E move.l #$400000, $8(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021656 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02165A clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFF8000u);                             /* 0x02165E move.l #$ffff8000, $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021666 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x0010u);                                 /* 0x02166A move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021670 clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x021674 clr.w $6a(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_021686;          /* 0x021678..0x02167E btst.b #$0, $c(a2) ; beq.b $21686 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x021680 neg.l $34(a2) */
    r->d[1] = (uint32_t)(0u - r->d[1]);                                /* 0x021684 neg.l d1 */
L_021686:
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x021686 add.l d1, $4(a2) */
L_02168A:
    if ((int16_t)rd16(m, r->a[2] + 0x8u) > 0) goto L_0216A0;           /* 0x02168A..0x02168E tst.w $8(a2) ; bgt.b $216a0 */
    wr32(m, r->a[2] + 0x8u, 0x00020000u);                              /* 0x021690 move.l #$20000, $8(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x00060000u);                             /* 0x021698 move.l #$60000, $3c(a2) */
L_0216A0:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_0216AC;                 /* 0x0216A0..0x0216A4 tst.w $54(a2) ; bne.b $216ac */
    push_long(m, r, 0x000216AAu);                                      /* 0x0216A6 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    if (r->pc == 0x00000CFEu) return sKk_000CFE(m, r);
L_0216AA:
    goto L_02168A;                                                     /* 0x0216AA bra.b $2168a */
L_0216AC:
    wr16(m, r->a[2] + 0x12u, 0x0010u);                                 /* 0x0216AC move.w #$10, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_0216BE;            /* 0x0216B2..0x0216B8 cmpi.w #$6, $14(a3) ; beq.b $216be */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x0216BA addq.w #$2, $12(a2) */
L_0216BE:
    push_long(m, r, r->a[2]);                                          /* 0x0216BE move.l a2, -(a7) */
    push_word(m, r, 0x0045u);                                          /* 0x0216C0 move.w #$45, -(a7) */
    push_long(m, r, 0x000216C8u);                                      /* 0x0216C4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0216C8 addq.l #$6, a7 */
    push_long(m, r, 0x000216CEu);                                      /* 0x0216CA jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0216CE move.w #$1, -(a7) */
    push_long(m, r, 0x000216D6u);                                      /* 0x0216D2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0216D6:
    r->a[7] += 2u;                                                     /* 0x0216D6 addq.l #$2, a7 */
    push_long(m, r, 0x000216DCu);                                      /* 0x0216D8 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x000216E0u);                                      /* 0x0216DC jsr $cfe.w */
    return sKk_000CFE(m, r);

L_022142:                                                              /* resume inside 0x0220B6, which returns here */
    r->pc = 0x00022142u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    if (r->pc == 0x00000CFEu) return sKk_000CFE(m, r);
    r->pc = rd32(m, r->a[7]);                                          /* 0x02214C rts */
    r->a[7] += 4u;
    if (r->pc != 0x000216AAu) return 0;                                /* called from another place */
    goto L_0216AA;
}
