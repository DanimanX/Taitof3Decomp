/* ROM 0x00471A: pick which of the two player states (A5-0x842 for player 1,
 * A5+0x9A for player 2) an elevator/object should follow, and return its
 * "floor" word (+0xBA) in D0 and its column word (+0x66) in D1. With neither
 * state active it returns the camera origin (A5+0x1BC4/+0x1BC6) offset by
 * (0xA0,0x78) and A0 = 0. When both are active it keeps the one whose +0x66
 * matches A4+0x4A, and on a tie the one whose +0xBA is closer to A4+0x46.
 *
 *   00471A  a0 = A5-0x842 ; a1 = A5+0x9A
 *   004722  tst.w (a0) ; bge 472C ; tst.w (a1) ; bge 4772 ; bra 4734
 *   00472C  tst.w (a1) ; bge 477C ; a0 = a1 ; bra 4772
 *   004734  d0 = $4a(a4) ; d1 = d0 ; d0 -= $66(a0) ; d1 -= $66(a1)
 *   00474A  cmp.w d0,d1 ; beq 4756 ; tst.w d0 ; beq 4772 ; a0 = a1 ; bra 4772
 *   004756  d0 = $46(a4) ; d1 = d0 ; d0 -= $ba(a0) ; |d0| ; d1 -= $ba(a1) ; |d1|
 *   00476C  cmp.w d0,d1 ; bge 4772 ; a0 = a1
 *   004772  d0 = $ba(a0) ; d1 = $66(a0) ; rts
 *   00477C  d0 = $1bc4(a5)+$a0 ; d1 = $1bc6(a5)+$78 ; a0 = 0 ; rts */
#include "ea_auto.h"

/* .w writes to a data register keep the upper half (capture convention). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_00471A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0 = a5 - 0x0842u;                   /* 0x00471A lea -$842(a5),a0 */
    uint32_t a1 = a5 + 0x009Au;                   /* 0x00471E lea $9a(a5),a1 */
    uint32_t d0, d1;

    if ((int16_t)rd16(m, a0) < 0) {               /* 0x004722 tst.w (a0)/bge */
        if ((int16_t)rd16(m, a1) < 0)             /* 0x004726 tst.w (a1)/bge */
            goto l4734;                           /* 0x00472A bra.b */
        goto l4772;
    }
    if ((int16_t)rd16(m, a1) >= 0)                /* 0x00472C tst.w (a1)/bge */
        goto l477c;
    a0 = a1;                                      /* 0x004730 movea.l a1,a0 */
    goto l4772;

l4734:
    d0 = wset(r->d[0], rd16(m, a4 + 0x004Au));    /* 0x00473C move.w $4a(a4),d0 */
    d1 = wset(r->d[1], (uint16_t)d0);             /* 0x004740 move.w d0,d1 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - rd16(m, a0 + 0x0066u))); /* 0x004742 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - rd16(m, a1 + 0x0066u))); /* 0x004746 */
    if ((uint16_t)d0 == (uint16_t)d1)             /* 0x00474A cmp.w/beq */
        goto l4756;
    if ((uint16_t)d0 == 0u)                       /* 0x00474E tst.w/beq */
        goto l4772;
    a0 = a1;                                      /* 0x004752 movea.l a1,a0 */
    goto l4772;

l4756:
    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));    /* 0x004756 move.w $46(a4),d0 */
    d1 = wset(r->d[1], (uint16_t)d0);             /* 0x00475A move.w d0,d1 */
    {
        uint16_t s0 = rd16(m, a0 + 0x00BAu);
        uint16_t s1 = rd16(m, a1 + 0x00BAu);
        int16_t old0 = (int16_t)(uint16_t)d0;
        int16_t old1 = (int16_t)(uint16_t)d1;
        d0 = wset(d0, (uint16_t)((uint16_t)d0 - s0)); /* 0x00475C */
        if (old0 < (int16_t)s0)                   /* 0x004760 bge/neg.w */
            d0 = wset(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x004762 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - s1)); /* 0x004764 */
        if (old1 < (int16_t)s1)                   /* 0x004768 bge/neg.w */
            d1 = wset(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x00476A */
    }
    if ((int16_t)(uint16_t)d1 >= (int16_t)(uint16_t)d0) /* 0x00476C cmp.w d0,d1/bge */
        goto l4772;
    a0 = a1;                                      /* 0x004770 movea.l a1,a0 */

l4772:
    r->d[0] = wset(r->d[0], rd16(m, a0 + 0x00BAu)); /* 0x004772 move.w $ba(a0),d0 */
    r->d[1] = wset(r->d[1], rd16(m, a0 + 0x0066u)); /* 0x004776 move.w $66(a0),d1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                /* 0x00477A rts */
    return 0;

l477c:
    d0 = wset(r->d[0], rd16(m, a5 + 0x1BC4u));    /* 0x00477C move.w $1bc4(a5),d0 */
    d1 = wset(r->d[1], rd16(m, a5 + 0x1BC6u));    /* 0x004780 move.w $1bc6(a5),d1 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + 0x00A0u)); /* 0x004784 addi.w #$a0 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 + 0x0078u)); /* 0x004788 addi.w #$78 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = 0u;                                 /* 0x00478C movea.l #$0,a0 */
    r->a[1] = a1;
    r->a[7] += 4u;                                /* 0x004792 rts */
    return 0;
}
