/* ROM 0x0C2B08: select the height-relative movement state and refresh its timer. */
#include "bb_auto.h"

int Bb_0C2B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) != 3u) {                   /* 0x0C2B08-0x0C2B0E */
        r->a[0] = rd32(m, enemy + 0x7Cu);                /* 0x0C2B10 */
        uint16_t dy = rd16(m, r->a[0] + 0xAu) - rd16(m, enemy + 0xAu); /* 0x0C2B14-0x0C2B18 */
        r->d[0] = set_word(r->d[0], dy);
        if (dy == 0u) {                                  /* 0x0C2B1C */
            wr8(m, enemy + 0x6Au, 0u);                   /* 0x0C2B1E */
            wr8(m, enemy + 0x64u, 0u);                   /* 0x0C2B22 */
            wr8(m, enemy + 0x6Cu, 2u);                   /* 0x0C2B26-0x0C2B2C */
        } else if (dy & 0x8000u) {                       /* 0x0C2B2E-0x0C2B30 */
            wr8(m, enemy + 0x6Cu, 0u);                   /* 0x0C2B32-0x0C2B36 */
        } else {
            wr8(m, enemy + 0x64u, 0u);                   /* 0x0C2B38 */
            wr8(m, enemy + 0x6Cu, 1u);                   /* 0x0C2B3C */
        }
    }

    uint16_t timer = rd16(m, enemy + 0x60u) - 1u;         /* 0x0C2B42 */
    wr16(m, enemy + 0x60u, timer);
    if (timer & 0x8000u) {                                /* 0x0C2B46 */
        timer = rd16(m, enemy + 0x7Au);                   /* 0x0C2B48 */
        r->d[1] = set_word(r->d[1], timer);
        wr16(m, enemy + 0x60u, timer);                    /* 0x0C2B4C */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0C2B50 */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u); /* 0x0C2B54 */
    }
    r->a[7] += 4u;                                       /* 0x0C2B5A */
    return 0;
}
