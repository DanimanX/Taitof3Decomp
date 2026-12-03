/* ROM 0x0D41A0: move horizontally by D5 and set the facing bit. */
#include "bb_auto.h"

int Bb_0D41A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t x = rd32(m, enemy + 6u);
    uint8_t sprite = rd8(m, enemy + 3u);

    if (rd8(m, enemy + 0x66u) == 0u) {                      /* 0x0D41A0-0x0D41A4 */
        wr32(m, enemy + 6u, x + r->d[5]);                   /* 0x0D41A6 */
        wr8(m, enemy + 3u, sprite & (uint8_t)~1u);           /* 0x0D41AA */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);                   /* 0x0D41B2 */
        wr8(m, enemy + 3u, sprite | 1u);                     /* 0x0D41B6 */
    }
    r->a[7] += 4u;                                           /* 0x0D41B0 / 0x0D41BC */
    return 0;
}
