/* ROM 0x0D57A8: update movement state 1 from the enemy's collision flags. */
#include "bb_auto.h"

int Bb_0D57A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int side_contact = (rd8(m, enemy + 1u) & 8u) != 0; /* 0x0D57A8-0x0D57AE */

    if (rd8(m, enemy + 2u) & 2u) {          /* 0x0D57B0-0x0D57B6, 0x0D57C0-0x0D57C6 */
        wr8(m, enemy + 0x60u, 0u);          /* 0x0D57B8, 0x0D57C8 */
    } else if (side_contact) {
        wr8(m, enemy + 0x60u, 2u);          /* 0x0D57D0 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D57D8 */
    }
    r->a[7] += 4u;                            /* 0x0D57BE, 0x0D57CE, 0x0D57D6, 0x0D57DC */
    return 0;
}
