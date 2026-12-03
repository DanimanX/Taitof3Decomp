/* ROM 0x0D57DE: update movement state 2 from the enemy's collision flags. */
#include "bb_auto.h"

int Bb_0D57DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int side_contact = (rd8(m, enemy + 1u) & 4u) != 0; /* 0x0D57DE-0x0D57E4 */

    if (rd8(m, enemy + 2u) & 2u) {          /* 0x0D57E6-0x0D57EC, 0x0D57F6-0x0D57FC */
        wr8(m, enemy + 0x60u, 3u);          /* 0x0D57EE, 0x0D57FE */
    } else if (side_contact) {
        wr8(m, enemy + 0x60u, 1u);          /* 0x0D5806 */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D580E */
    }
    r->a[7] += 4u;                            /* 0x0D57F4, 0x0D5804, 0x0D580C, 0x0D5812 */
    return 0;
}
