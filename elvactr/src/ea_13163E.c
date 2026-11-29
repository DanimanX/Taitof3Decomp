/* ROM 0x13163E: copy the 10-long palette row selected by the tick counter at
 * A5+0x34EC into palette RAM 0x441084. The counter is divided by 10 with the
 * quotient/remainder swapped, so D0.W is the row index (remainder) that
 * selects the ROM row at 0x131664 + index*4.
 *
 *   13163E  clr.l d0 ; move.w $34ec(a5),d0 ; divs.w #$a,d0 ; swap d0
 *   13164A  lea.l $18(pc,d0.w*4),a0   (PC = extension word 0x13164C)
 *   131652  lea.l $441084.l,a1 ; move.w #$9,d0
 *   13165C  move.l (a0)+,(a1)+ ; dbra d0,13165C ; rts */
#include "ea_auto.h"

int Ea_13163E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0;
    uint16_t dividend;
    int16_t quotient, remainder;
    uint32_t i;

    d0 = 0u;                                        /* 0x13163E clr.l d0 */
    dividend = rd16(m, a5 + 0x34ECu);               /* 0x131640 move.w $34ec(a5),d0 */
    d0 = (uint32_t)dividend;
    quotient = (int16_t)(dividend / 10);            /* 0x131644 divs.w #$a,d0 */
    remainder = (int16_t)(dividend % 10);
    d0 = ((uint32_t)(uint16_t)remainder << 16)      /* quotient low, remainder high */
       | (uint16_t)quotient;
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x131648 swap d0 */
    r->d[0] = d0;

    /* 0x13164A lea.l $18(PC,d0.w*4),a0 -- PC = extension word at 0x13164C */
    a0 = 0x13164Cu + 0x18u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u;
    /* 0x131652 lea.l $441084,a1 */
    a1 = 0x441084u;
    r->a[0] = a0;
    r->a[1] = a1;

    /* 0x131658 move.w #$9,d0 ; 0x13165C..0x13165E dbra (10 longs) */
    d0 = set_word(d0, 0x0009u);
    for (i = 0; i <= 9u; ++i) {
        wr32(m, a1, rd32(m, a0));                   /* 0x13165C move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
    }
    r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;         /* dbra's final -1 in the low word */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x131662 rts */
    return 0;
}
