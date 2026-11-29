/* ROM 0x0BD5B6: map a world position (D0 = X, D1 = Y) to an entry of the
 * strip key table whose base is the long at A5+$98C (entry 0x0BD5D8 uses the
 * table at A5+$984).  Out of range returns key $8000 and pointer $0BD5AE:
 *
 *   0BD5B6  move.w d2,-(a7) ; D0 = (X - word@A5+$99A) asr 1
 *   0BD5BE  cmp.w word@A5+$99E,D0 ; bcc out
 *   0BD5C4  D2 = (Y - word@A5+$998) asr 2 ; cmp.w word@A5+$99C,D2 ; bcc out
 *   0BD5D2  a0 = long@A5+$98C
 *   0BD5F8  d0 = word (a0,d0.w*2) ; neg.w d0
 *   0BD5FE  adda.w -2(a0,d0.w*2),a0
 *   0BD604  a0 += 4 while D1 < word (a0)
 *   0BD60A  d0 = word (a0)+ ; adda.w (a0),a0
 *   0BD60E  move.w (a7)+,d2 ; rts
 *   0BD612  (out) d0 = $8000 ; a0 = $0BD5AE ; restore d2 ; rts */
#include "ea_auto.h"

/* asr.w #n on a 16-bit operand: arithmetic, rounds towards -inf. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended, used as an address delta. */
static int32_t sx16(uint16_t v)
{
    return (int32_t)(int16_t)v;
}

int Ea_0BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0, d1, d2, w;

    push_word(m, r, (uint16_t)r->d[2]);              /* 0x0BD5B6 move.w d2,-(a7) */
    d1 = (uint16_t)r->d[1];

    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x099Au)); /* 0x0BD5B8 sub.w $99a(a5),d0 */
    d0 = asr_w(d0, 1u);                              /* 0x0BD5BC asr.w #1,d0 */
    if (d0 >= rd16(m, a5 + 0x099Eu)) {               /* 0x0BD5BE cmp.w $99e(a5) ; bcc */
        goto out_of_range;
    }
    d2 = (uint16_t)(d1 - rd16(m, a5 + 0x0998u));     /* 0x0BD5C6 sub.w $998(a5),d2 */
    d2 = asr_w(d2, 2u);                              /* 0x0BD5CA asr.w #2,d2 */
    if (d2 >= rd16(m, a5 + 0x099Cu)) {               /* 0x0BD5CC cmp.w $99c(a5) ; bcc */
        goto out_of_range;
    }
    a0 = rd32(m, a5 + 0x098Cu);                      /* 0x0BD5D2 movea.l $98c(a5),a0 */

    /* 0x0BD5F8: row = table[X*2]; the row index is negated, so the per-row
     * offset lives at a0-2-2*row (the table is walked downwards). */
    w = rd16(m, a0 + (uint32_t)sx16(d0) * 2u);       /* 0x0BD5F8 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], w);
    d0 = (uint16_t)(0u - w);                         /* 0x0BD5FC neg.w d0 */
    a0 += (uint32_t)sx16(rd16(m, a0 + (uint32_t)sx16(d0) * 2u - 2u)); /* 0x0BD5FE adda.w */

    /* 0x0BD602 subq.w #4,a0 ; 0x0BD604 addq.w #4,a0 (net zero), then walk the
     * 4-byte records while D1 is below their Y key. */
    do {
        a0 += 4u;                                    /* 0x0BD604 addq.w #4,a0 */
    } while ((int16_t)d1 < (int16_t)rd16(m, a0));    /* 0x0BD606/0x0BD608 blt */

    w = rd16(m, a0);                                 /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    r->d[0] = set_word(r->d[0], w);
    a0 += (uint32_t)sx16(rd16(m, a0));               /* 0x0BD60C adda.w (a0),a0 */
    r->a[0] = a0;
    goto restore;

out_of_range:
    r->d[0] = set_word(r->d[0], 0x8000u);            /* 0x0BD612 move.w #$8000,d0 */
    r->a[0] = 0x000BD5AEu;                           /* 0x0BD616 movea.l #$bd5ae,a0 */

restore:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));   /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] = sp + 4u;                               /* 0x0BD610 rts */
    return 0;
}
