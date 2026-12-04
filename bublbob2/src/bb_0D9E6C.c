/* ROM 0x0D9E6C: move in phase 0, then switch to phase 1 when the timer expires. */
#include "bb_auto.h"

/* ROM 0x0D9DE0: move horizontally and reverse facing upon hitting a wall. */
static int move_dash(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), speed = r->d[5];

    if (rd8(m, a6 + 0x66u) == 0u) {           /* 0x0D9DE0-0x0D9DE4 */
        wr32(m, a6 + 6u, x + speed);          /* 0x0D9DE6 */
        if (rd8(m, a6 + 1u) & 0x04u) {       /* 0x0D9DEA-0x0D9DF0 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0D9DF2 */
            wr8(m, a6 + 0x66u, 1u);           /* 0x0D9DF8 */
            wr32(m, a6 + 6u, x);              /* 0x0D9DFE */
        }
    } else {                                   /* 0x0D9E02 */
        wr32(m, a6 + 6u, x - speed);          /* 0x0D9E04 */
        if (rd8(m, a6 + 1u) & 0x08u) {       /* 0x0D9E08-0x0D9E0E */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u); /* 0x0D9E10 */
            wr8(m, a6 + 0x66u, 0u);           /* 0x0D9E16 */
            wr32(m, a6 + 6u, x);              /* 0x0D9E1A */
        }
    }
    r->a[7] += 4u;                             /* 0x0D9E1E */
    return 0;
}

int Bb_0D9E6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000D9E70u);              /* 0x0D9E6C */
    move_dash(m, r);
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u); /* 0x0D9E70 */
    wr16(m, a6 + 0x6Eu, timer);
    if (timer & 0x8000u) {                     /* 0x0D9E74 */
        uint8_t phase = (uint8_t)(rd8(m, a6 + 0x70u) + 1u); /* 0x0D9E76 */
        wr8(m, a6 + 0x70u, phase);
        r->d[0] = phase;                       /* 0x0D9E7A-0x0D9E7C */
        wr16(m, a6 + 0x6Eu, rd16(m, 0x000D9E66u + 2u * phase)); /* 0x0D9E80 */
        wr32(m, a6 + 0x26u, 0x000D981Cu);     /* 0x0D9E86 */
        wr32(m, a6 + 0x2Au, 0x000D981Cu);     /* 0x0D9E8E */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9E94 */
    }
    r->a[7] += 4u;                             /* 0x0D9E98 */
    return 0;
}
