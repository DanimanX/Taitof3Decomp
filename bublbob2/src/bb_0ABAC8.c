/* ROM 0x0ABAC8: initialize item state 7, adding 0x600 to its score. */
#include "bb_auto.h"

int Bb_0ABAC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint32_t kind = (uint32_t)(int32_t)(int16_t)r->d[0];

    wr8(m, item + 0x24u, 7u);                  /* 0x0ABAC8 */
    /* 0x0ABACE bra 0x0ABAD6 */
    wr16(m, item + 0x12u, (uint16_t)(rd16(m, item + 0x12u) + 0x600u)); /* 0x0ABAD6 */
    wr16(m, item + 0x26u, 0x384u);             /* 0x0ABADC */
    /* 0x0ABAE2 bra 0x0ABBA6 */
    if (rd16(m, r->a[3] + kind * 8u) != 0u) { /* 0x0ABBA6-0x0ABBAA */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        /* 0x0ABBB0 bra 0x0ABBB6 */
    } else {
        wr16(m, item + 4u, (uint16_t)r->d[2]); /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                            /* 0x0ABBB6 rts */
    return 0;
}
