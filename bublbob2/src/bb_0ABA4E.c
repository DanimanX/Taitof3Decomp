/* ROM 0x0ABA4E: initialize item state 4, its hit box and timer, then select its sprite or animation. */
#include "bb_auto.h"

int Bb_0ABA4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint32_t kind = (uint32_t)(int32_t)(int16_t)r->d[0];

    wr8(m, item + 0x24u, 4u);                     /* 0x0ABA4E */
    wr16(m, item + 0x18u, 0x7575u);               /* 0x0ABA54 */
    wr16(m, item + 0x26u, 0x0708u);               /* 0x0ABA5A */
    if (rd16(m, r->a[3] + kind * 8u) != 0u) {     /* 0x0ABA60, 0x0ABBA6-0x0ABBAA */
        push_long(m, r, 0x000ABBB0u);             /* 0x0ABBAC */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
    } else {
        /* 0x0ABBB2 (no capture reaches it yet, not counted): fixed sprite. */
        wr16(m, item + 4u, (uint16_t)r->d[2]);
    }
    r->pc = rd32(m, r->a[7]);                     /* 0x0ABBB6 rts */
    r->a[7] += 4u;
    return 0;
}
