/* ROM 0x0B096E: rebuild the two bits for active, eligible players. */
#include "bb_auto.h"

int Bb_0B096E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint32_t flags = base + 0x6D08u;
    wr8(m, flags, rd8(m, flags) & 0xFCu);             /* 0x0B096E bfclr */
    for (int player = 1; player >= 0; --player) {      /* 0x0B0974, 0x0B0994 */
        r->a[0] = rd32(m, 0x0B089Cu + 4u * (uint32_t)player); /* 0x0B0978 */
        if (rd8(m, base - 0x3280u + (uint32_t)player) == 2u && /* 0x0B097E-0x0B0986 */
            !(rd8(m, r->a[0] + 1u) & 0x80u))        /* 0x0B0988-0x0B098E */
            wr8(m, flags, rd8(m, flags) | (1u << player)); /* 0x0B0990 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);             /* 0x0B0994 */
    r->a[7] += 4u;                                   /* 0x0B0998 */
    return 0;
}
