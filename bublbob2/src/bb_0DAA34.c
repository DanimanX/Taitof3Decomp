/* ROM 0x0DAA34: tick the movement timer, toggling the state selector on expiry. */
#include "bb_auto.h"

int Bb_0DAA34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) != 3u) {                  /* 0x0DAA34-0x0DAA3A */
        uint16_t timer = (uint16_t)(rd16(m, obj + 0x74u) - 1u);

        wr16(m, obj + 0x74u, timer);                  /* 0x0DAA3C */
        if (timer & 0x8000u) {                        /* 0x0DAA40 */
            wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) ^ 1u); /* 0x0DAA42 */
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x7Au) - 8u)); /* 0x0DAA48-0x0DAA4C */
            wr16(m, obj + 0x74u, (uint16_t)r->d[1]);  /* 0x0DAA4E */
        }
        if (rd8(m, obj + 0x6Du) & 1u) {              /* 0x0DAA52-0x0DAA58 */
            wr8(m, obj + 0x6Cu, 0u);                 /* 0x0DAA5A-0x0DAA60 */
        } else {
            wr8(m, obj + 0x64u, 0u);                 /* 0x0DAA62 */
            wr8(m, obj + 0x6Cu, 1u);                 /* 0x0DAA66 */
        }
    }
    r->a[7] += 4u;                                    /* 0x0DAA6C */
    return 0;
}
