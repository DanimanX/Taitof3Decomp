/* ROM 0x0C48C8: move a fragment until its timer expires, then select
 * its second animation and hand it off to 0x0C4990. */
#include "bb_auto.h"

int Bb_0C48C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    uint16_t timer;

    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C48C8 */
    timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u); /* 0x0C48CE */
    wr16(m, effect + 0x24u, timer);
    if (timer & 0x8000u) {                     /* 0x0C48D2 */
        uint32_t offset;

        wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C48D4 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C48DA */
        wr32(m, r->a[4], 0x0C4990u);           /* 0x0C48E0 */
        wr16(m, effect + 0x24u, 8u);           /* 0x0C48E6 */
        r->d[0] = rd8(m, effect + 0x23u);      /* 0x0C48EC-0x0C48EE */
        offset = r->d[0] * 8u;
        if (rd16(m, 0x0C4950u + offset) != 0u) /* 0x0C48F2-0x0C48FC */
            wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u);
        if (rd16(m, 0x0C4952u + offset) != 0u) /* 0x0C4902-0x0C490C */
            wr8(m, effect, rd8(m, effect) | 1u);
        wr32(m, effect + 0x38u, rd32(m, 0x0C4954u + offset)); /* 0x0C4910 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);      /* 0x0C491A */
        wr16(m, effect + 0x3Cu, 0u);           /* 0x0C4920 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu);      /* 0x0C4928 */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C492C */
        r->d[0] = rd32(m, effect + 0x28u);      /* 0x0C4930 */
        wr32(m, effect + 10u, rd32(m, effect + 10u) + r->d[0]); /* 0x0C4934 */
    }
    push_long(m, r, effect);                    /* 0x0C4938 */
    push_long(m, r, 0x0C4940u);                 /* 0x0C493A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C4940 */
    if (rd8(m, effect + 0x24u) != 0u)          /* 0x0C4944-0x0C4948 */
        wr8(m, effect, rd8(m, effect) | 1u);   /* 0x0C494A */
    r->a[7] += 4u;                             /* 0x0C494E rts */
    return 0;
}
