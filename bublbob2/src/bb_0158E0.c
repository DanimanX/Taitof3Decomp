/* ROM 0x0158E0: restore the previous X position on a left-edge collision within the playable rows. */
#include "bb_auto.h"

int Bb_0158E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x0158E0 */
    uint16_t probe = (uint16_t)(rd16(m, object + 6u) - 1u + rd16(m, box)); /* 0x0158E4-0x0158EA */

    if ((uint16_t)(probe - 16u) & 0x8000u) /* 0x0158EC-0x0158F6 */
        goto collision;
    uint16_t column = probe >> 3; /* 0x0158F8 */
    uint16_t y = rd16(m, object + 0xAu);
    int first = (int16_t)(rd16(m, box + 4u) + y) >> 3; /* 0x0158FA-0x015902 */
    if (first < 3 || first >= 27) /* 0x015904-0x015910 */
        goto done;
    int last = (int16_t)(rd16(m, box + 6u) + y) >> 3; /* 0x015914-0x01591C */
    if (last < 3 || last >= 27) /* 0x01591E-0x01592A */
        goto done;
    if (last < first) /* 0x01592E-0x015930 */
        goto done;
    uint32_t tile = r->a[5] - 0xB22u + (int16_t)(first * 36 + column); /* 0x015932-0x015938 */
    for (int row = first; row <= last; ++row, tile += 36u) { /* 0x01593E-0x01594A */
        if (rd8(m, tile) == 0)
            goto collision;
    }
    goto done;

collision:
    wr32(m, object + 6u, rd32(m, object + 0x1Au)); /* 0x01594C */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x08u); /* 0x015952 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x015958 */

done:
    r->a[7] += 4u; /* 0x01595E-0x015962 */
    return 0;
}
