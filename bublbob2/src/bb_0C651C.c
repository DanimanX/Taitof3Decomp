/* ROM 0x0C651C: set the effect's ending dimensions and clear completed effects. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C651C(const f3mem_t *m, f3regs_t *r)
{

    uint32_t effect = r->a[6];
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) & ~0x80u); /* 0x0C651C */
    wr16(m, effect + 0x18u, 0x1717u); /* 0x0C6522 */
    if (rd8(m, effect + 2u) & 0x80u) /* 0x0C6528–0x0C6530 */
        wr32(m, effect, 0u);
    animate(m, r, 0x0C653Au); /* 0x0C6532–0x0C653A */
    r->a[7] += 4u; /* 0x0C653E */
    return 0;
}
