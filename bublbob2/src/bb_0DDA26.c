/* ROM 0x0DDA26: update hit feedback and switch to the next handler when health runs out. */
#include "bb_auto.h"
int Bb_0DDA26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    uint8_t status = rd8(m, boss + 0x76u); /* 0x0DDA26 */
    wr8(m, boss + 0xEu, status & 1u ? 0xAEu : 0xAAu); /* 0x0DDA2C–0x0DDA36 */
    uint8_t flash = rd8(m, boss + 0x72u); /* 0x0DDA3C */
    if (flash != 0u) { /* 0x0DDA40 */
        wr8(m, boss + 0x72u, --flash); /* 0x0DDA42 */
        wr8(m, boss, rd8(m, boss) ^ 4u); /* 0x0DDA46 */
    } else { /* 0x0DDA4C */
        wr8(m, boss, rd8(m, boss) | 4u);
    }
    if (rd8(m, boss + 3u) & 0x10u) { /* 0x0DDA50–0x0DDA56 */
        if (!(status & 2u)) { /* 0x0DDA58–0x0DDA5E */
            wr16(m, boss + 0x60u, rd16(m, boss + 0x60u) - 1u); /* 0x0DDA60 */
            wr16(m, globals + 0x6F0Cu, rd16(m, globals + 0x6F0Cu) - 1u); /* 0x0DDA64 */
        }
        wr8(m, boss + 3u, rd8(m, boss + 3u) & ~0x10u); /* 0x0DDA68 */
        if (flash == 0u) /* 0x0DDA6E–0x0DDA72 */
            wr8(m, boss + 0xEu, 0x78u); /* 0x0DDA74 */
        wr8(m, boss + 0x72u, 4u); /* 0x0DDA7A */
    }
    if ((int16_t)rd16(m, boss + 0x60u) <= 0) { /* 0x0DDA80–0x0DDA86 */
        wr32(m, r->a[4], 0x0DCC24u); /* 0x0DDA88 */
        wr32(m, boss + 0x26u, 0x0DC668u); /* 0x0DDA8E */
        wr32(m, boss + 0x2Au, 0x0DC668u); /* 0x0DDA96 */
        wr16(m, boss + 0x2Eu, 0u); /* 0x0DDA9E */
        wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x20u); /* 0x0DDAA2 */
        wr8(m, boss + 0x70u, 0u); /* 0x0DDAA8 */
        wr8(m, boss + 0x73u, 0u); /* 0x0DDAAC */
        wr8(m, boss + 0xEu, 0xACu); /* 0x0DDAB0 */
    }
    r->a[7] += 4u; /* 0x0DDAB6 */
    return 0;
}
