/* ROM 0x046466: Set the flag at A5+0x206, optionally playing sound 4. */
#include "bb_auto.h"

int Bb_046466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x046466-0x046478: these branches permit sound 4.
     * 0x04647A-0x046486: otherwise the pushed constant 4 cannot equal 0x8B. */
    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 4u); /* 0x046488-0x046492 */
        r->a[7] -= 2u;
        wr16(m, r->a[7], 4u);
        push_long(m, r, 0x046498u);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u; /* 0x046498 */
    }

    wr8(m, a5 + 0x206u, 0xFFu); /* 0x04649A */
    r->a[7] += 4u; /* 0x04649E rts */
    return 0;
}
