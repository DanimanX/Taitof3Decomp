/* ROM 0x0AD758: move an object vertically, reverse at the top or bottom,
 * and step its animation while the script is active. */
#include "bb_auto.h"

int Bb_0AD758(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], y;
    int16_t row;

    r->d[0] = rd32(m, a4 + 0x2Cu);                      /* 0x0AD758 */
    y = rd32(m, a4 + 0xAu) + r->d[0];                   /* 0x0AD75C */
    wr32(m, a4 + 0xAu, y);
    row = (int16_t)(y >> 16);
    if (row < 0x1F || row > 0x21)                       /* 0x0AD760-0x0AD774 */
        wr32(m, a4 + 0x2Cu, 0u - r->d[0]);
    if ((rd8(m, a4 + 2u) & 0x80u) == 0u) {               /* 0x0AD778-0x0AD77E */
        push_long(m, r, a4);                            /* 0x0AD780 */
        push_long(m, r, 0x0AD788u);                     /* 0x0AD782 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                  /* 0x0AD788 */
    }
    r->a[7] += 4u;                                      /* 0x0AD78C */
    return 0;
}
