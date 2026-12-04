/* ROM 0x0D66A0: clear the attack latch when the enemy signals completion. */
#include "bb_auto.h"

int Bb_0D66A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x6Du) != 0u && (rd8(m, object + 2u) & 0x80u)) /* 0x0D66A0-0x0D66AC */
        wr8(m, object + 0x6Du, 0u); /* 0x0D66AE */
    r->a[7] += 4u; /* 0x0D66B2 */
    return 0;
}
