/* ROM 0x0D6BF2: choose the next movement state from left wall and floor flags. */
#include "bb_auto.h"

int Bb_0D6BF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 1u) & 8u) {         /* 0x0D6BF2 / 0x0D6BF8 */
        if (rd8(m, object + 2u) & 2u)      /* 0x0D6BFA / 0x0D6C00 */
            wr8(m, object + 0x6Du, 3u);   /* 0x0D6C02 / 0x0D6C08 */
        else
            wr8(m, object + 0x6Du, 2u);   /* 0x0D6C1A / 0x0D6C20 */
    } else if (rd8(m, object + 2u) & 2u) {   /* 0x0D6C0A / 0x0D6C10 */
        wr8(m, object + 0x6Du, 0u);       /* 0x0D6C12 / 0x0D6C18 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D6C22 / 0x0D6C26 */
    }
    r->a[7] += 4u;
    return 0;
}
