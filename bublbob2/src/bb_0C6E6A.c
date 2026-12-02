/* ROM 0x0C6E6A: update a fan effect using the parent’s orientation and retire it when its animation ends. */
#include "bb_auto.h"

int Bb_0C6E6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];

    push_long(m, r, r->a[0]); /* 0x0C6E6A */
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C6E6E */
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C6E72–0x0C6E78 */
        wr32(m, effect, 0u); /* 0x0C6E7A */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C6E7E */
        r->d[1] = rd32(m, effect + 0x28u); /* 0x0C6E82 */
        if (!(rd8(m, r->a[0]) & 2u)) /* 0x0C6E86–0x0C6E8A */
            r->d[0] = 0u - r->d[0]; /* 0x0C6E8C */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C6E8E */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[1]); /* 0x0C6E92 */
        push_long(m, r, effect); /* 0x0C6E96 */
        push_long(m, r, 0x0C6E9Eu); /* 0x0C6E98 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C6E9E */
    }
    r->a[0] = rd32(m, sp - 4u); /* 0x0C6EA2 */
    r->a[7] = sp + 4u; /* 0x0C6EA6 */
    return 0;
}
