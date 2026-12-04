/* ROM 0x0D6BBC: choose the next movement state from left wall and ceiling flags. */
#include "bb_auto.h"

int Bb_0D6BBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 1u) & 8u) {         /* 0x0D6BBC / 0x0D6BC2 */
        if (rd8(m, object + 2u) & 1u)      /* 0x0D6BC4 / 0x0D6BCA */
            wr8(m, object + 0x6Du, 2u);   /* 0x0D6BCC / 0x0D6BD2 */
        else
            wr8(m, object + 0x6Du, 3u);   /* 0x0D6BE4 / 0x0D6BEA */
    } else if (rd8(m, object + 2u) & 1u) {   /* 0x0D6BD4 / 0x0D6BDA */
        wr8(m, object + 0x6Du, 1u);       /* 0x0D6BDC / 0x0D6BE2 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D6BEC / 0x0D6BF0 */
    }
    r->a[7] += 4u;
    return 0;
}
