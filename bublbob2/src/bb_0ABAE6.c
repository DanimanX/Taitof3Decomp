/* ROM 0x0ABAE6: initialize item state 0x0B, clear bit 2, and raise its score and Y. */
#include "bb_auto.h"

int Bb_0ABAE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint32_t kind = (uint32_t)(int32_t)(int16_t)r->d[0];

    wr8(m, item + 0x24u, 0x0Bu);               /* 0x0ABAE6 */
    wr8(m, item, (uint8_t)(rd8(m, item) & ~0x04u)); /* 0x0ABAEC */
    /* 0x0ABAF0 bra 0x0ABB00 */
    wr16(m, item + 0x12u, (uint16_t)(rd16(m, item + 0x12u) + 0xFA0u)); /* 0x0ABB00 */
    wr8(m, item + 1u, (uint8_t)(rd8(m, item + 1u) | 0x80u)); /* 0x0ABB06 */
    wr16(m, item + 0x26u, 0x4B0u);             /* 0x0ABB0C */
    wr16(m, item + 0x0Au, (uint16_t)(rd16(m, item + 0x0Au) + 5u)); /* 0x0ABB12 */
    /* 0x0ABB16 bra 0x0ABBA0 */
    wr16(m, item + 0x26u, 0x258u);             /* 0x0ABBA0 */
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
