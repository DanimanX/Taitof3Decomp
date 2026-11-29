/* ROM 0x0C1DBC: nudge the word at A4+0x00A0 by a signed delta, with the
 * magnitude graded 1/2/4 by two signed-word CMP2 bound checks:
 *
 *   0C1DBC  A0 = long at A4+0x3E                       (object base pointer)
 *   0C1DC0  A1 = long at long at A4+0x72                (16-byte record table;
 *           `([$72,a4])` is memory indirect: A4+0x72 holds a pointer to the
 *           table base, the index is added after that dereference)
 *   0C1DC6  D0.w = word at A4+0x82                     (record index)
 *   0C1DCA  beq: index 0 keeps the table base
 *   0C1DCC  D0 = sign16(D0.w) * 0x10  (muls.w #$10) ; adda.w D0,A1
 *   0C1DD2  D0 = long at A1+0xC ; andi.l #$20        (record flag bit 5)
 *   0C1DDC  beq -> rts
 *   0C1DDE  A0 = long at A4+0x3E
 *   0C1DE2  D1.w = word at A0+0xA
 *   0C1DE6  D2.w = word at A4+0xA0 + word at A4+0xE2 - D1.w   (signed delta)
 *   0C1DF0  beq -> rts
 *   0C1DF2  spl.b D1 / ext.w D1 / add.w D1,D1 / addq.w #1,D1
 *           -> D1.w = -1 when the delta came out negative, else +1
 *   0C1DFA  cmp2.w bounds at 0x0C1DB2 = {0xFFFF, 0xFFFF}
 *   0C1E00  bcc: delta not below that lower bound -> keep the step
 *   0C1E02  add.w D1,D1
 *   0C1E04  cmp2.w bounds at 0x0C1DB6 = {0x0001, 0xFFFB}
 *   0C1E0A  bcc: not below either -> keep the doubled step
 *   0C1E0C  add.w D1,D1
 *   0C1E0E  add.w D1,word at A4+0xA0 ; 0C1E12 rts
 *
 * No stack traffic and no callees; A0/A1/D0/D1/D2 are the only registers the
 * ROM writes, and every write is short-word except the two long loads into D0.
 *
 * The CMP2.W condition is only consumed through `bcc`, so only C is modelled:
 * C = 1 exactly when D2.w is signed-below the lower bound (second bounds word),
 * C = 0 when it is inside or above the upper bound (first bounds word). Both
 * captured frames discriminate this rule: delta -9 (0xFFF7) and -5 (0xFFFB)
 * leave the 0x0C1DB2 check unsatisfied (lower bound 0xFFFF), and at 0x0C1DB6
 * (upper 0x0001, lower 0xFFFB) -9 is below while -5 is exactly the lower bound
 * and therefore in range, which is what makes D1 end at 4 and 2 respectively.
 *
 * The bounds tables are ROM words; their effective addresses come from the
 * PC-relative displacements of the two CMP2 extension words (0x0C1DFC-0x4A
 * and 0x0C1E06-0x50). */
#include "ea_auto.h"

/* CMP2.W <ea>,D2 for this code: signed word compare of the register against
 * the upper bound at <ea> and the lower bound at <ea>+2; returns the C flag. */
static int cmp2w_below(uint32_t rn, uint32_t upper, uint32_t lower)
{
    int32_t v  = (int16_t)(rn & 0xFFFFu);
    int32_t up = (int16_t)(upper & 0xFFFFu);
    int32_t lo = (int16_t)(lower & 0xFFFFu);

    if (v > up) {
        return 0;                    /* above the upper bound: C clear */
    }
    return v < lo;                   /* below the lower bound: C set */
}

int Ea_0C1DBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    /* 0x0C1DBC movea.l $3e(a4),a0 */
    a0 = rd32(m, a4 + 0x003Eu);

    /* 0x0C1DC0 movea.l ([$72,a4]),a1  -- memory-indirect: the long at A4+0x72
     * is the address of the table base, which is then loaded into A1. */
    a1 = rd32(m, rd32(m, a4 + 0x0072u));

    /* 0x0C1DC6 move.w $82(a4),d0 ; 0x0C1DCA beq -> 0x0C1DD2 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0082u);
    if ((d0 & 0xFFFFu) != 0u) {
        /* 0x0C1DCC muls.w #$10,d0 : 16x16 -> full 32-bit product */
        d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 16);
        /* 0x0C1DD0 adda.w d0,a1 : the low word, sign-extended */
        a1 += (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
    }

    /* 0x0C1DD2 move.l $c(a1),d0 ; 0x0C1DD6 andi.l #$20,d0 */
    d0 = rd32(m, a1 + 0x000Cu) & 0x20u;

    /* 0x0C1DDC beq -> 0x0C1E12 (rts) */
    if (d0 == 0u) {
        goto done;
    }

    /* 0x0C1DDE movea.l $3e(a4),a0 */
    a0 = rd32(m, a4 + 0x003Eu);

    /* 0x0C1DE2 move.w $a(a0),d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x000Au);

    /* 0x0C1DE6 move.w $a0(a4),d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x00A0u);
    /* 0x0C1DEA add.w $e2(a4),d2 */
    d2 = (d2 & 0xFFFF0000u)
       | (uint32_t)(uint16_t)((d2 & 0xFFFFu) + rd16(m, a4 + 0x00E2u));
    /* 0x0C1DEE sub.w d1,d2 -- the delta, and the N flag spl.b reads */
    d2 = (d2 & 0xFFFF0000u)
       | (uint32_t)(uint16_t)((d2 & 0xFFFFu) - (d1 & 0xFFFFu));

    /* 0x0C1DF0 beq -> 0x0C1E12 (rts) */
    if ((d2 & 0xFFFFu) == 0u) {
        goto done;
    }

    /* 0x0C1DF2 spl.b d1 : byte = 0xFF when the difference was non-negative */
    if ((d2 & 0x8000u) != 0u) {
        d1 = d1 & 0xFFFFFF00u;                       /* PL false: store 0x00 */
    } else {
        d1 = (d1 & 0xFFFFFF00u) | 0x000000FFu;       /* PL true: store 0xFF */
    }
    /* 0x0C1DF4 ext.w d1 : sign-extend that byte into the low word */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(int16_t)(int8_t)(d1 & 0xFFu);
    /* 0x0C1DF6 add.w d1,d1 */
    d1 = (d1 & 0xFFFF0000u)
       | (uint32_t)(uint16_t)((d1 & 0xFFFFu) + (d1 & 0xFFFFu));
    /* 0x0C1DF8 addq.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u)
       | (uint32_t)(uint16_t)((d1 & 0xFFFFu) + 1u);

    /* 0x0C1DFA cmp2.w $c1db2(pc),d2 ; 0x0C1E00 bcc 0x0C1E0E */
    if (cmp2w_below(d2, rd16(m, 0x0C1DB2u), rd16(m, 0x0C1DB4u))) {
        /* 0x0C1E02 add.w d1,d1 */
        d1 = (d1 & 0xFFFF0000u)
           | (uint32_t)(uint16_t)((d1 & 0xFFFFu) + (d1 & 0xFFFFu));

        /* 0x0C1E04 cmp2.w $c1db6(pc),d2 ; 0x0C1E0A bcc 0x0C1E0E */
        if (cmp2w_below(d2, rd16(m, 0x0C1DB6u), rd16(m, 0x0C1DB8u))) {
            /* 0x0C1E0C add.w d1,d1 */
            d1 = (d1 & 0xFFFF0000u)
               | (uint32_t)(uint16_t)((d1 & 0xFFFFu) + (d1 & 0xFFFFu));
        }
    }

    /* 0x0C1E0E add.w d1,$a0(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x00A0u) + (d1 & 0xFFFFu));
    wr16(m, a4 + 0x00A0u, w);

done:
    /* 0x0C1E12 rts */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
