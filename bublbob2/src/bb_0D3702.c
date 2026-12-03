/* ROM 0x0D3702: load movement speed and copy the direction to the sprite flags. */
#include "bb_auto.h"

int Bb_0D3702(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t speed_index = rd16(m, a6 + 0x4Cu);           /* 0x0D3702 */
    r->d[0] = set_word(r->d[0], speed_index);
    r->d[5] = rd32(m, 0x01BCE0u + (int16_t)speed_index * 4); /* 0x0D3706 */
    uint8_t flags = rd8(m, a6 + 3u) & ~1u;
    if (rd8(m, a6 + 0x62u) != 0u)                      /* 0x0D370E-0x0D3712 */
        flags |= 1u;
    wr8(m, a6 + 3u, flags);                              /* 0x0D3714 / 0x0D371C */
    r->a[7] += 4u;                                      /* 0x0D3722 */
    return 0;
}
