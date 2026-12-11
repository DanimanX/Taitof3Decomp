/* ROM 0x014600: Set the first scroll layer's starting position and run its first update. */
#include "gl_auto.h"

/* ROM 0x014618: Reset the scroll registers and install the layer update. */
static int start_layer(const f3mem_t *m, f3regs_t *r)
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

int Gl_014600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = 0;                                     /* 0x014600 */
    wr32(m, a4 + 8u, r->d[0]);                       /* 0x014602 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                    /* 0x014606 */
    wr32(m, a4 + 0x10u, 0x00090000u);                /* 0x01460A */
    wr16(m, a4 + 0x14u, 0xE667u);                    /* 0x014612 */
    return start_layer(m, r);                        /* 0x014618 fall-through */
}
