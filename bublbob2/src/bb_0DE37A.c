/* ROM 0x0DE37A: choose the crawler's direction after a wall or floor/ceiling contact. */
#include "bb_auto.h"

int Bb_0DE37A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t wall = rd8(m, enemy + 1u) & 4u;      /* 0x0DE37A */
    uint8_t vertical = rd8(m, enemy + 2u) & 2u;  /* 0x0DE382, 0x0DE392 */
    if (vertical)
        wr8(m, enemy + 0x60u, 3u);           /* 0x0DE38A, 0x0DE39A */
    else if (wall)
        wr8(m, enemy + 0x60u, 1u);           /* 0x0DE3A2 */
    else
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u;    /* 0x0DE3AA */
    r->a[7] += 4u;                                 /* 0x0DE3AE and the earlier returns */
    return 0;
}
