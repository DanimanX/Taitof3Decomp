/* ROM 0x0D44D4: switch from state 0 to state 3 when the counter reaches 30. */
#include "bb_auto.h"

int Bb_0D44D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    if (rd8(m, object + 0x64u) == 0u &&   /* 0x0D44D4-0x0D44D8 */
        rd8(m, object + 0x6Au) == 0x1Eu) { /* 0x0D44DA-0x0D44E0 */
        wr8(m, object + 0x6Au, 0u);       /* 0x0D44E2 */
        wr8(m, object + 0x64u, 3u);       /* 0x0D44E6 */
    }
    r->a[7] += 4u;                       /* 0x0D44EC */
    return 0;
}
