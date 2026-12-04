/* ROM 0x0D66DC: queue a turn when the wall-contact counter reaches 30. */
#include "bb_auto.h"

int Bb_0D66DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x66u) == 0u && rd8(m, object + 0x6Cu) == 0x1Eu) { /* 0x0D66DC-0x0D66E8 */
        wr8(m, object + 0x6Cu, 0u); /* 0x0D66EA */
        wr8(m, object + 0x66u, 3u); /* 0x0D66EE */
    }
    r->a[7] += 4u; /* 0x0D66F4 */
    return 0;
}
