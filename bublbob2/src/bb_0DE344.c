/* ROM 0x0DE344: choose the crawler's direction after a wall or floor/ceiling contact. */
#include "bb_auto.h"

int Bb_0DE344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t wall = rd8(m, enemy + 1u) & 8u;      /* 0x0DE344 */
    uint8_t vertical = rd8(m, enemy + 2u) & 2u;  /* 0x0DE34C, 0x0DE35C */
    if (vertical)
        wr8(m, enemy + 0x60u, 0u);           /* 0x0DE354, 0x0DE364 */
    else if (wall)
        wr8(m, enemy + 0x60u, 2u);           /* 0x0DE36C */
    else
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u;    /* 0x0DE374 */
    r->a[7] += 4u;                                 /* 0x0DE378 and the earlier returns */
    return 0;
}
