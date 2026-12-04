/* ROM 0x0D6C5E: choose the next movement state from right wall and ceiling flags. */
#include "bb_auto.h"

int Bb_0D6C5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 1u) & 4u) {         /* 0x0D6C5E / 0x0D6C64 */
        if (rd8(m, object + 2u) & 1u)      /* 0x0D6C66 / 0x0D6C6C */
            wr8(m, object + 0x6Du, 1u);   /* 0x0D6C6E / 0x0D6C74 */
        else
            wr8(m, object + 0x6Du, 0u);   /* 0x0D6C86 / 0x0D6C8C */
    } else if (rd8(m, object + 2u) & 1u) {   /* 0x0D6C76 / 0x0D6C7C */
        wr8(m, object + 0x6Du, 2u);       /* 0x0D6C7E / 0x0D6C84 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D6C8E / 0x0D6C92 */
    }
    r->a[7] += 4u;
    return 0;
}
