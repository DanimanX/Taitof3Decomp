/* ROM 0x0DE3B0: choose the crawler's direction after a wall or floor/ceiling contact. */
#include "bb_auto.h"

int Bb_0DE3B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t wall = rd8(m, enemy + 1u) & 4u;      /* 0x0DE3B0 */
    uint8_t vertical = rd8(m, enemy + 2u) & 1u;  /* 0x0DE3B8, 0x0DE3C8 */
    if (vertical)
        wr8(m, enemy + 0x60u, 2u);           /* 0x0DE3C0, 0x0DE3D0 */
    else if (wall)
        wr8(m, enemy + 0x60u, 0u);           /* 0x0DE3D8 */
    else
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u;    /* 0x0DE3E0 */
    r->a[7] += 4u;                                 /* 0x0DE3E4 and the earlier returns */
    return 0;
}
