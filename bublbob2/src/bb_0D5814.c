/* ROM 0x0D5814: update movement state 3 from the enemy's collision flags. */
#include "bb_auto.h"

int Bb_0D5814(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int side_contact = (rd8(m, enemy + 1u) & 4u) != 0; /* 0x0D5814-0x0D581A */

    if (rd8(m, enemy + 2u) & 1u) {          /* 0x0D581C-0x0D5822, 0x0D582C-0x0D5832 */
        wr8(m, enemy + 0x60u, 2u);          /* 0x0D5824, 0x0D5834 */
    } else if (side_contact) {
        wr8(m, enemy + 0x60u, 0u);          /* 0x0D583C */
    } else {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u; /* 0x0D5844 */
    }
    r->a[7] += 4u;                            /* 0x0D582A, 0x0D583A, 0x0D5842, 0x0D5848 */
    return 0;
}
