/* ROM 0x0EE84E: calculate and store the text tile cursor from D0/D1. */
#include "bb_auto.h"

int Bb_0EE84E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0EE84E, 0x0EE854, 0x0EE858: select character RAM and wrap tile coordinates. */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x3Fu));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3Fu));

    /* 0x0EE85C, 0x0EE860, 0x0EE862: two bytes per tile, 128 bytes per row. */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 7));
    r->a[0] = 0x61C000u + (uint16_t)r->d[0] * 2u + (uint16_t)r->d[1];
    wr32(m, r->a[5] - 0x78A8u, r->a[0]);       /* 0x0EE864 */
    r->a[7] += 4u;                             /* 0x0EE868 */
    return 0;
}
