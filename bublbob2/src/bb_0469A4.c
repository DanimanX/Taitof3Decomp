/* ROM 0x0469A4: Count down and dispatch the pending sound at expiry. */
#include "bb_auto.h"

int Bb_0469A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t timer = rd16(m, a5 + 0x2286u); /* 0x0469A4-0x0469A8 */

    if (timer != 0u) {
        --timer;
        wr16(m, a5 + 0x2286u, timer); /* 0x0469AA-0x0469AE */
        if (timer == 0u) {
            uint16_t sound = rd16(m, a5 + 0x2284u);
            if (rd8(m, a5 - 0x7E62u) != 0u || /* 0x0469B0-0x0469B4 */
                rd8(m, a5 + 0x21Cu) == 0u || /* 0x0469B6-0x0469BA */
                rd8(m, a5 - 0x326Bu) == 2u || /* 0x0469BC-0x0469C2 */
                sound == 0x8Bu) { /* 0x0469C4-0x0469D0 */
                wr16(m, a5 - 0x32B4u, sound); /* 0x0469D2 */
                r->a[7] -= 2u; /* 0x0469D8 */
                wr16(m, r->a[7], sound);
                push_long(m, r, 0x0469E2u); /* 0x0469DC */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u; /* 0x0469E2 */
            }
        }
    }
    r->a[7] += 4u; /* 0x0469E4 rts */
    return 0;
}
