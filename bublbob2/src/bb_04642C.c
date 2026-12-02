/* ROM 0x04642C: Set the flag at A5+0x20B, optionally playing sound 4. */
#include "bb_auto.h"

int Bb_04642C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x04642C-0x04643E: these branches permit sound 4.
     * 0x046440-0x04644C: otherwise the pushed constant 4 cannot equal 0x8B. */
    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 4u); /* 0x04644E-0x046458 */
        r->a[7] -= 2u;
        wr16(m, r->a[7], 4u);
        push_long(m, r, 0x04645Eu);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u; /* 0x04645E */
    }

    wr8(m, a5 + 0x20Bu, 0xFFu); /* 0x046460 */
    r->a[7] += 4u; /* 0x046464 rts */
    return 0;
}
