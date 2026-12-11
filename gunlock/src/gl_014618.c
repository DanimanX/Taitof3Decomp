/* ROM 0x014618: Reset the scroll registers and run the layer update. */
#include "gl_auto.h"

int Gl_014618(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x16u, 0x010Au);                    /* 0x014618 */
    push_long(m, r, 0x014624u);                       /* 0x01461E */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x38u, 0x0020u);                    /* 0x014624 */
    wr32(m, a4, 0x014630u);                           /* 0x01462A */
    return Gl_014630(m, r);                           /* 0x014630 fall-through */
}
