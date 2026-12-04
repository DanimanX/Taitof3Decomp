/* ROM 0x0DA6C4: restore the regular action script after the attack. */
#include "bb_auto.h"

int Bb_0DA6C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if ((rd8(m, obj + 0x6Du) & 0x11u) == 0x11u) { /* 0x0DA6C4-0x0DA6D2 */
        wr32(m, obj + 0x22u, 0x000D9F68u);     /* 0x0DA6D4 */
        push_long(m, r, obj);                   /* 0x0DA6DC */
        push_word(m, r, 1u);                    /* 0x0DA6DE */
        push_long(m, r, 0x000DA6E8u);          /* 0x0DA6E2 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA6E8 */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~0x19u); /* 0x0DA6EC-0x0DA6F8 */
    }
    r->a[7] += 4u;                             /* 0x0DA6FE */
    return 0;
}
