/* ROM 0x06EEA0: erase two adjacent pairs of longwords on successive rows. */
#include "kk_auto.h"

int Kk_06EEA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = (uint16_t)r->d[0];
    r->d[1] = set_word(r->d[1], index); /* 0x06EEA0 */
    uint16_t off = (uint16_t)(index << 2); /* 0x06EEA2 */
    r->a[0] = rd32(m, 0x0006EECAu + (int16_t)off); /* 0x06EEA4 */
    uint16_t delta = r->d[0] >> 16; /* 0x06EEA8 */
    if ((int16_t)index < 4) delta >>= 1; /* 0x06EEAA..0x06EEB0 */
    delta = (uint16_t)-delta; /* 0x06EEB2 */
    r->d[0] = ((uint32_t)off << 16) | delta;
    uint32_t p = r->a[0] + (int16_t)delta;
    wr32(m, p - 4u, 0); /* 0x06EEB4 */
    wr32(m, p - 8u, 0); /* 0x06EEB8 */
    wr32(m, p - 132u, 0); /* 0x06EEBC */
    wr32(m, p - 136u, 0); /* 0x06EEC2 */
    r->a[7] += 4u; /* 0x06EEC8 */
    return 0;
}
