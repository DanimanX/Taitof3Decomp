/* ROM 0x0463A6: Set both player words and the flag at A5+0x6CED, optionally playing sound 4. */
#include "bb_auto.h"

int Bb_0463A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0463A6-0x0463B8: these branches permit sound 4.
     * 0x0463BA-0x0463C6: otherwise the pushed constant 4 cannot equal 0x8B. */
    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 4u); /* 0x0463C8-0x0463D2 */
        r->a[7] -= 2u;
        wr16(m, r->a[7], 4u);
        push_long(m, r, 0x0463D8u);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u; /* 0x0463D8 */
    }

    wr16(m, a5 - 0x3652u, 4u); /* 0x0463DA */
    wr16(m, a5 - 0x35D2u, 4u); /* 0x0463E0 */
    wr8(m, a5 + 0x6CEDu, 0xFFu); /* 0x0463E6 */
    r->a[7] += 4u; /* 0x0463EA rts */
    return 0;
}
