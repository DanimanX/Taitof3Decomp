/* ROM 0x0BF4BC: back away from a wall, flip the direction bit and count the collision. */
#include "bb_auto.h"

int Bb_0BF4BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t collision = rd8(m, enemy + 1u);

    if (collision & 4u) {                               /* 0x0BF4BC–0x0BF4C2 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) - r->d[5]); /* 0x0BF4C4 */
    } else if (collision & 8u) {                        /* 0x0BF4D4–0x0BF4DA */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[5]); /* 0x0BF4DC */
    } else {
        r->a[7] += 4u;                                   /* 0x0BF4EA */
        return 0;
    }

    wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) ^ 1u);  /* 0x0BF4C8, 0x0BF4E0 */
    wr8(m, enemy + 0x6Cu, (uint8_t)(rd8(m, enemy + 0x6Cu) + 1u)); /* 0x0BF4CE, 0x0BF4E6 */
    r->a[7] += 4u;                                       /* 0x0BF4D2, 0x0BF4EA */
    return 0;
}
