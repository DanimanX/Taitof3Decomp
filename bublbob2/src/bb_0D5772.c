/* ROM 0x0D5772: update movement state 0 from the enemy's collision flags. */
#include "bb_auto.h"

int Bb_0D5772(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int side_contact = (rd8(m, enemy + 1u) & 8u) != 0; /* 0x0D5772-0x0D5778 */

    if (rd8(m, enemy + 2u) & 1u) {          /* 0x0D577A-0x0D5780, 0x0D578A-0x0D5790 */
        wr8(m, enemy + 0x60u, 1u);          /* 0x0D5782, 0x0D5792 */
    } else if (side_contact) {
        wr8(m, enemy + 0x60u, 3u);          /* 0x0D579A */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D57A2 */
    }
    r->a[7] += 4u;                            /* 0x0D5788, 0x0D5798, 0x0D57A0, 0x0D57A6 */
    return 0;
}
