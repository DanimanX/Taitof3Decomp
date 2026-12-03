/* ROM 0x0AE84C: increase the player's pickup level, with an upper limit of three. */
#include "bb_auto.h"

int Bb_0AE84C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t amount = (uint16_t)(r->d[5] + 1u);         /* 0x0AE84C */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | amount;
    uint32_t dest = r->a[5] + 0x262u + (int32_t)(int16_t)r->d[1];
    uint8_t level = (uint8_t)(rd8(m, dest) + amount);   /* 0x0AE84E–0x0AE854 */
    if ((int8_t)level > 3)                             /* 0x0AE856–0x0AE85A */
        level = 3u;                                   /* 0x0AE85C */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | level;
    wr8(m, dest, level);                               /* 0x0AE860 */
    r->a[7] += 4u;                                     /* 0x0AE866 */
    return 0;
}
