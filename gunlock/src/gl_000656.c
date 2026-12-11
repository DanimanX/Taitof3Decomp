/* ROM 0x000656: expand the ROM palette from RGB555 into palette RAM. */
#include "gl_auto.h"

int Gl_000656(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x440000u; /* 0x000656 */
    r->a[1] = 0x0B2192u; /* 0x00065C */
    r->a[2] = 0x0B4812u; /* 0x000662 */
    do {
        /* 0x000668, 0x00066C, 0x00066E */
        push_long(m, r, 0x00066Cu);
        if (Gl_000672(m, r) < 0)
            return -1;
    } while (r->a[1] < r->a[2]);
    /* 0x000670 */
    r->a[7] += 4u;
    return 0;
}
