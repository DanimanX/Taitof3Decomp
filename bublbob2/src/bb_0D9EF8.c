/* ROM 0x0D9EF8: clear the action state and shorten the dash once per activation. */
#include "bb_auto.h"

int Bb_0D9EF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x64u, 0u);                   /* 0x0D9EF8 */
    if (rd8(m, a6 + 0x6Du) == 3u) {           /* 0x0D9EFC-0x0D9F02 */
        uint8_t phase = rd8(m, a6 + 0x70u);   /* 0x0D9F04 */
        uint8_t flags = rd8(m, a6 + 0x71u);   /* 0x0D9F0C */
        if (phase != 2u && !(flags & 2u)) {   /* 0x0D9F0A-0x0D9F12 */
            wr8(m, a6 + 0x71u, flags | 3u);   /* 0x0D9F14-0x0D9F1A */
            wr16(m, a6 + 0x6Eu, (uint16_t)(rd16(m, a6 + 0x6Eu) - 0x14u)); /* 0x0D9F20 */
            r->d[0] = phase;                   /* 0x0D9F26-0x0D9F28 */
            uint32_t animation = rd32(m, 0x000D9F42u + 4u * phase); /* 0x0D9F2C-0x0D9F34 */
            wr32(m, a6 + 0x26u, animation);
            wr32(m, a6 + 0x2Au, animation);   /* 0x0D9F36 */
            wr16(m, a6 + 0x2Eu, 0u);          /* 0x0D9F3C */
        }
    }
    r->a[7] += 4u;                             /* 0x0D9F40 */
    return 0;
}
