/* ROM 0x0DE30E: choose the crawler's direction after a wall or floor/ceiling contact. */
#include "bb_auto.h"

int Bb_0DE30E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t wall = rd8(m, enemy + 1u) & 8u;      /* 0x0DE30E */
    uint8_t vertical = rd8(m, enemy + 2u) & 1u;  /* 0x0DE316, 0x0DE326 */
    if (vertical)
        wr8(m, enemy + 0x60u, 1u);           /* 0x0DE31E, 0x0DE32E */
    else if (wall)
        wr8(m, enemy + 0x60u, 3u);           /* 0x0DE336 */
    else
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 1u;    /* 0x0DE33E */
    r->a[7] += 4u;                                 /* 0x0DE342 and the earlier returns */
    return 0;
}
