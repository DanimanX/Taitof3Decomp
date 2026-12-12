/* ROM 0x004400: Synthetic entry inside the JSR at 0x0043FE. Cancel three tasks. */
#include "gl_auto.h"

int Gl_004400(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t ids[] = {11, 17, 12};
    r->d[0] |= 0x76u;                         /* 0x004400 */
    for (unsigned i = 0; i < 3; ++i) {        /* 0x004404..0x004422 */
        r->a[7] += 2u;
        push_word(m, r, ids[i]);
        push_long(m, r, 0x004410u + 12u*i);
        if (Gl_001576(m, r) < 0) return -1;
    }
    r->pc = 0x004428u;
    return 0;
}
