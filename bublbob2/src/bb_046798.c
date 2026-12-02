/* ROM 0x046798: Count down and request sound 3 at multiples of eight. */
#include "bb_auto.h"

int Bb_046798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t timer = rd16(m, a5 + 0x21D6u); /* 0x046798-0x04679C */

    if (timer != 0u) {
        --timer;
        wr16(m, a5 + 0x21D6u, timer); /* 0x04679E */
        /* 0x0467A2-0x0467BC: test the timer's low three bits and sound state.
         * 0x0467BE-0x0467CA: constant 3 cannot match the exception 0x8B. */
        if ((timer & 7u) == 0u &&
            (rd8(m, a5 - 0x7E62u) != 0u ||
             rd8(m, a5 + 0x21Cu) == 0u ||
             rd8(m, a5 - 0x326Bu) == 2u)) {
            wr16(m, a5 - 0x32B4u, 3u); /* 0x0467CC */
            r->a[7] -= 2u; /* 0x0467D2 */
            wr16(m, r->a[7], 3u);
            push_long(m, r, 0x0467DCu); /* 0x0467D6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u; /* 0x0467DC */
        }
    }
    r->a[7] += 4u; /* 0x0467DE rts */
    return 0;
}
