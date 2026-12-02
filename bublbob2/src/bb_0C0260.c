/* ROM 0x0C0260: load movement speed and mirror the facing flag. */
#include "bb_auto.h"

int Bb_0C0260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t speed = rd16(m, a6 + 0x4Cu);
    r->d[0] = set_word(r->d[0], speed);                             /* 0x0C0260 */
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed * 4u); /* 0x0C0264 */
    if (rd8(m, a6 + 0x62u)) {                                      /* 0x0C026C–0x0C0270 */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u);                    /* 0x0C027A */
    } else {
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & 0xFEu);                 /* 0x0C0272–0x0C0278 */
    }
    r->a[7] += 4u;                                                  /* 0x0C0280 */
    return 0;
}
