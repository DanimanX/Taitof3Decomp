/* ROM 0x0ABAF2: initialize item state 9, raise its score, and set its sprite or animation. */
#include "bb_auto.h"

int Bb_0ABAF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    int32_t kind = (int16_t)r->d[0];

    wr8(m, item + 0x24u, 9u);                 /* 0x0ABAF2 move.b */
    /* 0x0ABAF8 bra.b 0x0ABB00 */
    wr16(m, item + 0x12u, (uint16_t)(rd16(m, item + 0x12u) + 0x0FA0u)); /* 0x0ABB00 addi.w */
    wr8(m, item + 1u, (uint8_t)(rd8(m, item + 1u) | 0x80u)); /* 0x0ABB06 bset */
    wr16(m, item + 0x26u, 0x04B0u);           /* 0x0ABB0C move.w */
    wr16(m, item + 0x0Au, (uint16_t)(rd16(m, item + 0x0Au) + 5u)); /* 0x0ABB12 addq.w */
    /* 0x0ABB16 bra.w 0x0ABBA0 */
    wr16(m, item + 0x26u, 0x0258u);           /* 0x0ABBA0 move.w */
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
