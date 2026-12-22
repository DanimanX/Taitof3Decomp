/* ROM 0x021AA0: tail of the projectile task 0x021A38 (Z/D0 = floor type from 0x04F858): animation by floor and level, flies with
 * 0x0220B6 until +0x54 is set, then spawns task 0x66 and ends. */
#include "kk_auto.h"

int Kk_021AA0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00021AA0u: goto L_021AA0;
    case 0x00021ADAu: goto L_021ADA;
    case 0x00021B06u: goto L_021B06;
    default: return -1;
    }

L_021AA0:
    if ((r->sr & 0x04u) != 0u) goto L_021AC0;                          /* 0x021AA0 beq.b $21ac0: Z left by 0x04F858 */
    if ((uint16_t)r->d[0] != 0x0001u) goto L_021AC0;                   /* 0x021AA2..0x021AA6 cmpi.w #$1, d0 ; bne.b $21ac0 */
    r->a[4] = 0x00022606u;                                             /* 0x021AA8 lea.l $22606(pc), a4 */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x021AAC move.w #$3a, $12(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 3) goto L_021AD0;          /* 0x021AB2..0x021AB8 cmpi.w #$3, $56(a2) ; blt.b $21ad0 */
    r->a[4] = 0x0002275Eu;                                             /* 0x021ABA lea.l $2275e(pc), a4 */
    goto L_021AD0;                                                     /* 0x021ABE bra.b $21ad0 */
L_021AC0:
    r->a[4] = 0x00022564u;                                             /* 0x021AC0 lea.l $22564(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) < 3) goto L_021AD0;          /* 0x021AC4..0x021ACA cmpi.w #$3, $56(a2) ; blt.b $21ad0 */
    r->a[4] = 0x000226BCu;                                             /* 0x021ACC lea.l $226bc(pc), a4 */
L_021AD0:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_021ADC;                 /* 0x021AD0..0x021AD4 tst.w $54(a2) ; bne.b $21adc */
    push_long(m, r, 0x00021ADAu);                                      /* 0x021AD6 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021ADA:
    goto L_021AD0;                                                     /* 0x021ADA bra.b $21ad0 */
L_021ADC:
    wr16(m, r->a[2] + 0x12u, 0x0014u);                                 /* 0x021ADC move.w #$14, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_021AEE;            /* 0x021AE2..0x021AE8 cmpi.w #$6, $14(a3) ; beq.b $21aee */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x021AEA addq.w #$2, $12(a2) */
L_021AEE:
    push_long(m, r, r->a[2]);                                          /* 0x021AEE move.l a2, -(a7) */
    push_word(m, r, 0x0066u);                                          /* 0x021AF0 move.w #$66, -(a7) */
    push_long(m, r, 0x00021AF8u);                                      /* 0x021AF4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021AF8 addq.l #$6, a7 */
    push_long(m, r, 0x00021AFEu);                                      /* 0x021AFA jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021AFE move.w #$1, -(a7) */
    push_long(m, r, 0x00021B06u);                                      /* 0x021B02 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021B06:
    r->a[7] += 2u;                                                     /* 0x021B06 addq.l #$2, a7 */
    push_long(m, r, 0x00021B0Cu);                                      /* 0x021B08 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x00021B10u);                                      /* 0x021B0C jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
