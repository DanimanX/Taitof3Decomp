/* ROM 0x006A6E: write one (colour, glyph) byte pair per bit of the long at
 * 8(A6), from bit count-1 down to bit 0: glyph 'H' (0x48) for a set bit and
 * 'L' (0x4C) for a clear one, the colour byte being 2 * the word at 0x12(A6).
 * D0 = the address after the last pair.
 *
 *   006A6E  link.w a6,#$0 ; movem.l d1-d2/d7/a0,-(a7)
 *   006A76  move.l $8(a6),d7 ; move.w $c(a6),d1 ; movea.l $e(a6),a0
 *   006A82  move.w $12(a6),d2 ; add.w d2,d2
 *   006A88  subq.w #$1,d1 ; blt.b $6a9e
 *   006A8C  move.b d2,(a0)+ ; btst.l d1,d7 ; 'L' when clear, 'H' when set
 *   006A9E  move.l a0,d0 ; movem.l (a7)+,d1-d2/d7/a0 ; unlk a6 ; rts */
#include "ea_auto.h"

int Ea_006A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t d7, a0;
    uint16_t d1, d2;

    wr32(m, a6, r->a[6]);                          /* 0x006A6E link.w a6,#$0 */
    wr32(m, a6 - 16u, r->d[1]);                    /* 0x006A72 movem.l d1-d2/d7/a0,-(a7) */
    wr32(m, a6 - 12u, r->d[2]);
    wr32(m, a6 - 8u, r->d[7]);
    wr32(m, a6 - 4u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                         /* 0x006A76 */
    d1 = rd16(m, a6 + 12u);                        /* 0x006A7A */
    a0 = rd32(m, a6 + 14u);                        /* 0x006A7E */
    d2 = rd16(m, a6 + 18u);                        /* 0x006A82 */
    d2 = (uint16_t)(d2 + d2);                      /* 0x006A86 add.w d2,d2 */
    for (;;) {
        d1 = (uint16_t)(d1 - 1u);                  /* 0x006A88 subq.w #$1,d1 */
        if ((int16_t)d1 < 0)                       /* 0x006A8A blt.b $6a9e */
            break;
        wr8(m, a0, (uint8_t)d2);                   /* 0x006A8C move.b d2,(a0)+ */
        a0 += 1u;
        /* 0x006A8E btst.l d1,d7: the bit number is taken modulo 32 */
        wr8(m, a0, ((d7 >> (d1 & 31u)) & 1u) ? 0x48u : 0x4Cu);
        a0 += 1u;
    }
    r->d[0] = a0;                                  /* 0x006A9E move.l a0,d0 */

    /* 0x006AA0 movem.l (a7)+,d1-d2/d7/a0 ; 0x006AA4 unlk a6: D1 D2 D7 A0 and A6
     * come back as they were on entry. */
    r->a[7] = sp + 4u;                             /* 0x006AA6 rts */
    return 0;
}
