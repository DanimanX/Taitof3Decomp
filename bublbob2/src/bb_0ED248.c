/* ROM 0x0ED248: enable both shared coin inputs when the credit count is below nine. */
#include "bb_auto.h"

int Bb_0ED248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];
    uint8_t outputs = rd8(m, a2);

    if (rd8(m, a5 - 0x7D8Cu) || rd16(m, a5 - 0x7DE0u) >= 9u) /* 0x0ED248-0x0ED254 */
        wr8(m, a2, (uint8_t)(outputs & ~3u)); /* 0x0ED256-0x0ED25E */
    else
        wr8(m, a2, (uint8_t)(outputs | 3u));  /* 0x0ED260-0x0ED264 */
    r->a[7] += 4u;                           /* 0x0ED268 */
    return 0;
}
