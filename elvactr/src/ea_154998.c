/* ROM 0x154998: pick an animation script for an object from the absolute
 * value of its height field 0xD4(a4). 0x3C goes to the timer 0x44(a4). The
 * 6-byte records at 0x1549E2 hold a descending limit word then a long script
 * pointer; the first record whose limit is BELOW the height is taken
 * (cmp/bgt), so a height above 0x30 takes record 0 (pointer 0x415E6) and one
 * between 0x11 and 0x18 record 4 (0x41606). Record 6 is the 0xFFFF sentinel
 * (negative limit) that ends the search with a plain rts.
 *
 * On a match 0xBA(a4) is zeroed and bit 0 of 0xAD(a4) cleared; a non-negative
 * height then sets the bit again, 0xBA(a4) = 0xFFFF and 0x8(a4) = *(long *)(a0+2).
 */
#include "ea_auto.h"

int Ea_154998(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x001549E2u;
    uint32_t d0;
    uint16_t h;

    wr16(m, a4 + 0x0044u, 0x003Cu);                    /* 0x154998 move.w #$3c,$44(a4) */

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x00D4u); /* 0x15499E move.w $d4(a4),d0 */
    if ((int16_t)(uint16_t)d0 < 0)                     /* 0x1549A2 tst.w ; 0x1549A4 bge */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0); /* 0x1549A6 neg.w d0 */

    /* 0x1549A8 lea.l $1549e2(pc),a0 ; 0x1549AC cmp.w (a0),d0 ; 0x1549AE bgt */
    for (;;) {
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0))
            break;                                     /* 0x1549BA match */
        a0 += 6u;                                      /* 0x1549B2 addq.w #6,a0 */
        if ((int16_t)rd16(m, a0) < 0) {                /* 0x1549B4 tst.w (a0) ; 0x1549B6 bge */
            r->d[0] = d0;
            r->a[0] = a0;
            r->a[7] = sp + 4u;                         /* 0x1549B8 rts */
            return 0;
        }
    }

    wr16(m, a4 + 0x00BAu, 0x0000u);                    /* 0x1549BA move.w #0,$ba(a4) */
    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu)); /* 0x1549C0 bclr.b #0 */

    h = rd16(m, a4 + 0x00D4u);                         /* 0x1549C6 tst.w $d4(a4) ; 0x1549CA blt */
    if ((int16_t)h >= 0) {
        wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) | 0x01u)); /* 0x1549CE bset.b #0 */
        wr16(m, a4 + 0x00BAu, 0xFFFFu);                /* 0x1549D4 move.w #$ffff,$ba(a4) */
    }

    /* 0x1549DA move.l $2(a0),$8(a4) */
    wr32(m, a4 + 0x0008u, rd32(m, a0 + 2u));

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x1549E0 rts */
    return 0;
}
