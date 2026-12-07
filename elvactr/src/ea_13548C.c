/* ROM 0x13548C: consume one record of the score/accumulator list — copy the
 * count word from the record at A5+0x3702 into A5+0x3628 and, when it is
 * positive, step the list pointer by 10 and add the record's two longs at
 * -8/-4 to the accumulators at A5+0x36E0 and A5+0x36E4.  Otherwise signal
 * "end of list" with A5+0x3626 = 0x0B and A5+0x3628 = 0.
 *
 *   13548C  A0 = (A5+0x3702) ; A5+0x3628 = (A0)   (word)
 *   135494  ble 0x1354B6
 *   135498  A5+0x3702 += 10 ; A0 = (A5+0x3702)
 *   1354A4  D0 = -8(A0) ; D1 = -4(A0)
 *   1354AC  A5+0x36E0 += D0 ; A5+0x36E4 += D1 ; rts
 *   1354B6  A5+0x3626 = 0x0B ; A5+0x3628 = 0 ; rts */
#include "ea_auto.h"

int Ea_13548C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 + 0x3702u);               /* 0x13548C */
    uint16_t w = rd16(m, a0);                          /* 0x135490 move.w (a0),$3628(a5) */

    wr16(m, a5 + 0x3628u, w);
    r->a[0] = a0;
    if ((int16_t)w <= 0) {                             /* 0x135494 ble.w */
        wr16(m, a5 + 0x3626u, 0x000Bu);                /* 0x1354B6 */
        wr16(m, a5 + 0x3628u, 0u);                     /* 0x1354BC */
        r->a[7] = sp + 4u;                             /* 0x1354C2 rts pops the caller's PC */
        return 0;
    }
    wr32(m, a5 + 0x3702u, rd32(m, a5 + 0x3702u) + 10u); /* 0x135498 addi.l #$a */
    a0 = rd32(m, a5 + 0x3702u);                        /* 0x1354A0 */
    r->a[0] = a0;
    r->d[0] = rd32(m, a0 - 8u);                        /* 0x1354A4 move.l -8(a0),d0 */
    r->d[1] = rd32(m, a0 - 4u);                        /* 0x1354A8 move.l -4(a0),d1 */
    wr32(m, a5 + 0x36E0u,                              /* 0x1354AC add.l d0,$36e0(a5) */
         rd32(m, a5 + 0x36E0u) + r->d[0]);
    wr32(m, a5 + 0x36E4u,                              /* 0x1354B0 add.l d1,$36e4(a5) */
         rd32(m, a5 + 0x36E4u) + r->d[1]);
    r->a[7] = sp + 4u;                                 /* 0x1354B4 rts pops the caller's PC */
    return 0;
}
