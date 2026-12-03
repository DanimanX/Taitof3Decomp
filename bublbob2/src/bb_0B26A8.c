/* ROM 0x0B26A8: animate the effect, pause at y=100 and remove it on collision. */
#include "bb_auto.h"

int Bb_0B26A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    push_long(m, r, effect);                  /* 0x0B26A8 */
    push_long(m, r, 0x0B26B0u);               /* 0x0B26AA */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                            /* 0x0B26B0 */

    uint16_t y = rd16(m, effect + 0xAu);      /* 0x0B26B4 */
    if (y == 0x64u) {                         /* 0x0B26BA */
        uint8_t pause = rd8(m, effect + 0x2Cu);
        wr8(m, effect + 0x2Cu, pause - 1u);   /* 0x0B26CA */
        if (pause != 0u)                      /* 0x0B26CE */
            goto done;
    }
    wr16(m, effect + 0xAu, y + 2u);           /* 0x0B26BC */
    if (rd8(m, effect + 3u) & 0x20u)         /* 0x0B26C0-0x0B26C6 */
        wr32(m, effect, 0u);                 /* 0x0B26D2 */

done:
    r->a[7] += 4u;                            /* 0x0B26C8 / 0x0B26D0 / 0x0B26D4 */
    return 0;
}
