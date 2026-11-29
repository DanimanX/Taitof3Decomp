/* ROM 0x14F494: window gate for an actor.  Reads the actor pointer from the
 * stack ($14(a7)), the y/key value $12(a7), the x/key value $10(a7) and a
 * signed word bound pair $18(a7)/$1A(a7); rejects (D0 = 0) when the value is
 * above the actor's +0x66 field, when that field is above the routed
 * 0x0BD9F2 result, or when the +0xBA offset difference falls outside the
 * bounds.  On success D0.w is the difference, or 1 when it was zero.
 *
 *   14F494  movem.l d1-d2/a1,-(a7)
 *   14F498  D0.w = word entrySP+6 ; A1 = long entrySP+8
 *   14F4A0  D2.w = word A1+0x66 ; subi.w #0 (no-op, flags rewritten by cmp)
 *   14F4A8  cmp.w D2,D0 ; bgt -> 14F4E4 (D0 = 0)
 *   14F4AE  D1.w = D0.w ; D0.w = word entrySP+4 ; jsr 0x0BD9F2
 *   14F4BA  cmp.w D0,D2 ; bgt -> 14F4E4
 *   14F4C0  D0.w = word A1+0xBA + 8 - word entrySP+4 ; D1.w = D0.w
 *   14F4CC  bne -> 14F4D4 ; D0.w = 1
 *   14F4D4  cmp2.w (entrySP+0xC),D1 ; bcs -> 14F4E4
 *   14F4DE  movem.l (a7)+,d1-d2/a1 ; rts  (D0 = 1 or the difference)
 *   14F4E4  moveq #0,D0 ; movem.l (a7)+,d1-d2/a1 ; rts
 *
 * D1/D2/A1 come back from the stack, so every register except D0 is exactly
 * as at entry; only the 12 stack bytes and whatever 0x0BD9F2 touches change. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: the 68020 sets C when v is outside the signed word bounds
 * {lo,hi}, inclusive at both ends; when lo > hi the span wraps. */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

int Ea_14F494(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];      /* points at the caller's return address */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1], d2 = r->d[2];
    uint32_t a1 = r->a[1];
    uint16_t arg0, w;

    /* 0x14F494 movem.l d1-d2/a1,-(a7): highest register first, so ascending
     * memory holds D1, D2, A1. */
    r->a[7] = sp0 - 12u;
    wr32(m, sp0 - 12u, d1);
    wr32(m, sp0 - 8u, d2);
    wr32(m, sp0 - 4u, a1);

    /* 0x14F498 move.w $12(a7),d0 */
    d0 = set_word(d0, rd16(m, sp0 + 6u));

    /* 0x14F49C movea.l $14(a7),a1 */
    a1 = rd32(m, sp0 + 8u);

    /* 0x14F4A0 move.w $66(a1),d2 ; 0x14F4A4 subi.w #$0,d2 (value unchanged) */
    d2 = set_word(d2, rd16(m, a1 + 0x0066u));

    /* 0x14F4A8 cmp.w d2,d0 ; 0x14F4AA bgt.w $14f4e4 */
    if ((int16_t)d0 > (int16_t)d2)
        goto zero;

    /* 0x14F4AE move.w d0,d1 ; 0x14F4B0 move.w $10(a7),d0 */
    d1 = set_word(d1, (uint16_t)d0);
    arg0 = rd16(m, sp0 + 4u);
    d0 = set_word(d0, arg0);

    /* 0x14F4B4 jsr $bd9f2.l: D0.w = routed value; D1/D2/A1 are live across it
     * and are taken back from the callee's register file. */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = a1;
    push_long(m, r, 0x14F4BAu);
    (void)Ea_0BD9F2(m, r);
    d0 = r->d[0];
    d2 = r->d[2];
    a1 = r->a[1];

    /* 0x14F4BA cmp.w d0,d2 ; 0x14F4BC bgt.w $14f4e4 */
    if ((int16_t)d2 > (int16_t)d0)
        goto zero;

    /* 0x14F4C0 move.w $ba(a1),d0 ; 0x14F4C4 addq.w #$8,d0 ;
     * 0x14F4C6 sub.w $10(a7),d0 */
    w = (uint16_t)(uint16_t)(rd16(m, a1 + 0x00BAu) + 8u);
    w = (uint16_t)(w - arg0);
    d0 = set_word(d0, w);

    /* 0x14F4CA move.w d0,d1 ; 0x14F4CC bne.w $14f4d4 ; 0x14F4D0 move.w #$1,d0 */
    d1 = set_word(d1, w);
    if (w == 0u)
        d0 = set_word(d0, 1u);

    /* 0x14F4D4 cmp2.w $18(a7),d1 ; 0x14F4DA bcs.w $14f4e4 */
    if (cmp2_w_out((int16_t)(uint16_t)d1,
                   (int16_t)rd16(m, sp0 + 0x000Cu),
                   (int16_t)rd16(m, sp0 + 0x000Eu)))
        goto zero;

    /* 0x14F4DE movem.l (a7)+,d1-d2/a1 ; 0x14F4E2 rts */
    r->d[0] = d0;
    r->d[1] = rd32(m, sp0 - 12u);
    r->d[2] = rd32(m, sp0 - 8u);
    r->a[1] = rd32(m, sp0 - 4u);
    r->a[7] = sp0 + 4u;
    return 0;

zero:
    /* 0x14F4E4 moveq #$0,d0 ; 0x14F4E6 movem.l (a7)+,d1-d2/a1 ; 0x14F4EA rts */
    r->d[0] = 0u;
    r->d[1] = rd32(m, sp0 - 12u);
    r->d[2] = rd32(m, sp0 - 8u);
    r->a[1] = rd32(m, sp0 - 4u);
    r->a[7] = sp0 + 4u;
    return 0;
}
