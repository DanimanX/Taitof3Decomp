/* ROM 0x0C0C00: walk, turn at walls, and count down until the next maneuver */
#include "bb_auto.h"

int Bb_0C0C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0C00-0x0C0C04 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0C06 / 0x0C0C1E */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C0C0A / 0x0C0C22 */
        wr8(m, enemy + 0x65u, rd8(m, enemy + 0x65u) + 1u); /* 0x0C0C12 / 0x0C0C2A */
        wr8(m, enemy + 0x60u, left ? 0u : 1u);         /* 0x0C0C16 / 0x0C0C2E */
        if (!left) {                                 /* 0x0C0C1C */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((int8_t)rd8(m, enemy + 0x65u) > 5) {     /* 0x0C0C32-0x0C0C38 */
        uint8_t timer = rd8(m, enemy + 0x6Du) - 1u;     /* 0x0C0C3A */
        wr8(m, enemy + 0x6Du, timer);
        if (timer & 0x80u) {                          /* 0x0C0C3E */
            wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 1u); /* 0x0C0C40 */
            wr8(m, enemy + 0x6Du, 0x7F);              /* 0x0C0C46 */
        }
    }
    r->a[7] += 4u;                                   /* 0x0C0C1C / 0x0C0C4C */
    return 0;
}
