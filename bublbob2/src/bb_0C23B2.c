/* ROM 0x0C23B2: track the target height and refresh the movement timer. */
#include "bb_auto.h"

int Bb_0C23B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    r->a[0] = rd32(m, enemy + 0x7Cu);                         /* 0x0C23B2 */
    uint16_t dy = rd16(m, r->a[0] + 0xAu) - rd16(m, enemy + 0xAu); /* 0x0C23B6-0x0C23BA */
    r->d[0] = set_word(r->d[0], dy);
    if (dy == 0u) {                                           /* 0x0C23BE */
        wr8(m, enemy + 0x6Cu, 0u);                            /* 0x0C23C0 */
        wr8(m, enemy + 0x66u, 0u);                            /* 0x0C23C4 */
        wr8(m, enemy + 0x6Fu, 2u);                            /* 0x0C23C8-0x0C23CE */
    } else if (dy & 0x8000u) {                                /* 0x0C23D0-0x0C23D2 */
        wr8(m, enemy + 0x6Fu, 0u);                            /* 0x0C23D4-0x0C23D8 */
    } else {
        wr8(m, enemy + 0x66u, 0u);                            /* 0x0C23DA */
        wr8(m, enemy + 0x6Fu, 1u);                            /* 0x0C23DE */
    }

    uint16_t timer = rd16(m, enemy + 0x60u) - 1u;             /* 0x0C23E4 */
    wr16(m, enemy + 0x60u, timer);
    if (timer & 0x8000u) {                                    /* 0x0C23E8 */
        timer = rd16(m, enemy + 0x7Au);                       /* 0x0C23EA */
        r->d[1] = set_word(r->d[1], timer);
        wr16(m, enemy + 0x60u, timer);                        /* 0x0C23EE */
        wr8(m, enemy + 0x66u, 0u);                            /* 0x0C23F2 */
        wr8(m, enemy + 0x69u, rd8(m, enemy + 0x69u) ^ 1u);   /* 0x0C23F6 */
    }
    r->a[7] += 4u;                                            /* 0x0C23FC */
    return 0;
}
