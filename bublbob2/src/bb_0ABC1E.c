/* ROM 0x0ABC1E: initialize item state 0x10, set its timer, clear flag 6
 * in byte +2, and choose its sprite or animation. */
#include "bb_auto.h"

int Bb_0ABC1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    int32_t kind = (int16_t)r->d[0];

    wr16(m, item + 0x26u, 0x0708u);           /* 0x0ABC1E move.w */
    wr8(m, item + 2u, (uint8_t)(rd8(m, item + 2u) & ~0x40u)); /* 0x0ABC24 bclr */
    wr8(m, item + 0x24u, 0x10u);              /* 0x0ABC2A move.b */
    /* 0x0ABC30 bra.w 0x0ABBA6 */
    if (rd16(m, r->a[3] + (uint32_t)(kind * 8)) != 0u) { /* 0x0ABBA6 tst.w ; 0x0ABBAA beq.b */
        push_long(m, r, 0x000ABBB0u);         /* 0x0ABBAC bsr.w 0x0ABE70 */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        /* 0x0ABBB0 bra.b 0x0ABBB6 */
    } else {
        wr16(m, item + 4u, (uint16_t)r->d[2]); /* 0x0ABBB2 move.w */
    }
    r->a[7] += 4u;                            /* 0x0ABBB6 rts */
    return 0;
}
