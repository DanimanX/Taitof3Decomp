/* ROM 0x0AE474: accelerate the effect downward, then move and clip it. */
#include "bb_auto.h"

int Bb_0AE474(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t vy = rd32(m, a4 + 0x28u) + 0x2000u;       /* 0x0AE474 */
    wr32(m, a4 + 0x28u, vy);
    if ((int32_t)vy > 0x40000)                          /* 0x0AE47C–0x0AE484 */
        wr32(m, a4 + 0x28u, 0x40000u);                  /* 0x0AE486 */

    /* 0x0AE48E tail branch to 0x0AE022. */
    r->d[0] = rd32(m, a4 + 0x2Cu);                     /* 0x0AE022 */
    wr32(m, a4 + 6u, rd32(m, a4 + 6u) + r->d[0]);      /* 0x0AE026 */
    r->d[0] = rd32(m, a4 + 0x28u);                     /* 0x0AE02A */
    wr32(m, a4 + 0xAu, rd32(m, a4 + 0xAu) + r->d[0]);  /* 0x0AE02E */

    int16_t x = (int16_t)rd16(m, a4 + 6u);
    int16_t y = (int16_t)rd16(m, a4 + 0xAu);
    if (x < -16 || x > 0x150 || y < -16 || y > 0xF0)    /* 0x0AE032–0x0AE050 */
        wr32(m, a4, 0u);                               /* 0x0AE054 */
    r->a[7] += 4u;                                     /* 0x0AE052 / 0x0AE056 */
    return 0;
}
