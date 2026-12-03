/* ROM 0x0ABA64: initialize item state 0x25 with a 10-tick timer and select its sprite. */
#include "bb_auto.h"

int Bb_0ABA64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint32_t kind = (uint32_t)(int32_t)(int16_t)r->d[0];

    wr16(m, item + 0x26u, 10u);              /* 0x0ABA64 */
    wr8(m, item + 0x24u, 0x25u);             /* 0x0ABA6A */
    /* 0x0ABA70 bra to 0x0ABA7E */
    wr8(m, item + 1u, rd8(m, item + 1u) | 0x80u); /* 0x0ABA7E; 0x0ABA84 bra */
    if (rd16(m, r->a[3] + kind * 8u) != 0u) {  /* 0x0ABBA6-0x0ABBAA */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        /* 0x0ABBB0 bra to 0x0ABBB6 */
    } else {
        wr16(m, item + 4u, (uint16_t)r->d[2]); /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}
