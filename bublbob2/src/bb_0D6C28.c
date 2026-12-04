/* ROM 0x0D6C28: choose the next movement state from right wall and floor flags. */
#include "bb_auto.h"

int Bb_0D6C28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 1u) & 4u) {         /* 0x0D6C28 / 0x0D6C2E */
        if (rd8(m, object + 2u) & 2u)      /* 0x0D6C30 / 0x0D6C36 */
            wr8(m, object + 0x6Du, 0u);   /* 0x0D6C38 / 0x0D6C3E */
        else
            wr8(m, object + 0x6Du, 1u);   /* 0x0D6C50 / 0x0D6C56 */
    } else if (rd8(m, object + 2u) & 2u) {   /* 0x0D6C40 / 0x0D6C46 */
        wr8(m, object + 0x6Du, 3u);       /* 0x0D6C48 / 0x0D6C4E */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D6C58 / 0x0D6C5C */
    }
    r->a[7] += 4u;
    return 0;
}
