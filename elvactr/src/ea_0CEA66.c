/* ROM 0x0CEA66: run one tick of the falling / elevator object at A4 -- first
 * Ea_0CE834 (0x0CE834) refreshes the object, then the 0x0CEA7A helper advances
 * it toward the target field A4+0x16, bank the facing word A4+0x0A and either
 * re-arm or finish the ride (A4+0x04 = 0).
 *
 *   0CEA66  bsr.w $ce834
 *   0CEA6A  bsr.w $cea7a
 *   0CEA6E  rts
 *
 * No registers are saved; the callees leave D0/D1/A0 modified. */
#include "ea_auto.h"

/* ROM 0x0CEA7A: advance the object at A4 while A4+0x04 is non-zero.
 * A4+0x1A accumulates the per-tick step (A4+0x1E is added to A4+0x22 and then
 * consumed), 0x0BD516 tests whether the step direction is blocked, and the
 * epilogue at 0x0CEADC parks the object and re-aims A4+0x0A from the
 * PC-relative bounds pair at 0x0CEB14 (0..0xA8). */
static void s_0CEA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t lo, hi, v;

    if (rd16(m, a4 + 0x0004u) == 0u)                /* 0x0CEA7A tst.w $4(a4) ; beq.w */
        goto L_CEADC;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0022u));  /* 0x0CEA82 move.w $22(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x001Eu))); /* 0x0CEA86 */
    r->d[0] = d0;
    wr16(m, a4 + 0x0022u, 0u);                      /* 0x0CEA8A clr.w $22(a4) */
    wr16(m, a4 + 0x001Au, (uint16_t)d0);            /* 0x0CEA8E move.w d0,$1a(a4) */
    if ((int16_t)(uint16_t)d0 < 0)                  /* 0x0CEA92 bmi.b */
        goto L_CEAAE;

    /* 0x0CEA94 moveq #$3a,d1: the whole long is zero / sign-extended */
    d1 = 0x0000003Au;
    d0 = set_word(d0, rd16(m, a4 + 0x000Cu));       /* 0x0CEA96 move.w $c(a4),d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0010u))); /* 0x0CEA9A */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000CEAA4u);                   /* 0x0CEA9E jsr $bd516 */
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CEAA4 beq.b */
        goto L_CEAC8;
    wr16(m, a4 + 0x000Au, 0xFFFFu);                 /* 0x0CEAA6 move.w #$ffff,$a(a4) */
    goto L_CEADC;                                   /* 0x0CEAAC bra.b */

L_CEAAE:
    /* 0x0CEAAE moveq #$7,d1 */
    d1 = 0x00000007u;
    d0 = set_word(d0, rd16(m, a4 + 0x000Cu));       /* 0x0CEAB0 move.w $c(a4),d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0010u))); /* 0x0CEAB4 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000CEABEu);                   /* 0x0CEAB8 jsr $bd516 */
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CEABE beq.b */
        goto L_CEAC8;
    wr16(m, a4 + 0x000Au, 0x0001u);                 /* 0x0CEAC0 move.w #$1,$a(a4) */
    goto L_CEADC;                                   /* 0x0CEAC6 bra.b */

L_CEAC8:
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0010u));  /* 0x0CEAC8 move.w $10(a4),d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 == rd16(m, a4 + 0x0016u))      /* 0x0CEACC cmp.w $16(a4),d0 ; beq.b */
        goto L_CEADC;
    d0 = set_word(r->d[0], rd16(m, a4 + 0x001Au));  /* 0x0CEAD2 move.w $1a(a4),d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x0010u,                           /* 0x0CEAD6 add.w d0,$10(a4) */
         (uint16_t)(rd16(m, a4 + 0x0010u) + (uint16_t)d0));
    r->a[7] += 4u;                                  /* 0x0CEADA rts */
    return;

L_CEADC:
    wr16(m, a4 + 0x001Eu, 0u);                      /* 0x0CEADC clr.w $1e(a4) */
    wr16(m, a4 + 0x001Au, 0u);                      /* 0x0CEAE0 clr.w $1a(a4) */
    wr16(m, a4 + 0x0004u, 0u);                      /* 0x0CEAE4 clr.w $4(a4) */
    wr16(m, a4 + 0x0006u, 0x0080u);                 /* 0x0CEAE8 move.w #$80,$6(a4) */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0010u));  /* 0x0CEAEE move.w $10(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu))); /* 0x0CEAF2 */
    r->d[0] = d0;
    /* 0x0CEAF6 cmp2.w $ceb12(pc),d0: the bound pair follows the instruction
     * (Ghidra prints the EA two short), so lo/hi are the words at 0x0CEB14. */
    lo = rd16(m, 0x0CEB14u);
    hi = rd16(m, 0x0CEB16u);
    v = (uint16_t)d0;
    if (!((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi)) /* 0x0CEAFC bcc.b */
        goto L_CEB10;
    wr16(m, a4 + 0x000Au, 0x0001u);                 /* 0x0CEAFE move.w #$1,$a(a4) */
    if ((int16_t)v < (int16_t)rd16(m, 0x0CEB14u))   /* 0x0CEB04 cmp.w $ceb14(pc),d0 ; blt.b */
        goto L_CEB10;
    wr16(m, a4 + 0x000Au, 0xFFFFu);                 /* 0x0CEB0A move.w #$ffff,$a(a4) */

L_CEB10:
    r->a[7] += 4u;                                  /* 0x0CEB10 rts */
}

int Ea_0CEA66(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000CEA6Au);                   /* 0x0CEA66 bsr.w $ce834 */
    Ea_0CE834(m, r);

    push_long(m, r, 0x000CEA6Eu);                   /* 0x0CEA6A bsr.w $cea7a */
    s_0CEA7A(m, r);

    r->a[7] += 4u;                                  /* 0x0CEA6E rts */
    return 0;
}
