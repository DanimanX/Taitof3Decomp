/* ROM 0x0D6B1E: enter mode 4 when the target is within 80 pixels on both axes. */
#include "bb_auto.h"

int Bb_0D6B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t target = rd32(m, object + 0x7Cu);    /* 0x0D6B1E */
    uint16_t distance;

    r->a[0] = target;
    distance = (uint16_t)(rd16(m, object + 6u) - rd16(m, target + 6u)); /* 0x0D6B22–0x0D6B26 */
    if (distance & 0x8000u)                      /* 0x0D6B2A */
        distance = (uint16_t)(0u - distance);    /* 0x0D6B2C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 0x50)                /* 0x0D6B2E–0x0D6B32 */
        goto out;

    distance = (uint16_t)(rd16(m, object + 0x0Au) - rd16(m, target + 0x0Au)); /* 0x0D6B34–0x0D6B38 */
    if (distance & 0x8000u)                      /* 0x0D6B3C */
        distance = (uint16_t)(0u - distance);    /* 0x0D6B3E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 0x50)                /* 0x0D6B40–0x0D6B44 */
        goto out;

    push_long(m, r, object);                     /* 0x0D6B46 */
    r->a[7] -= 2u; wr16(m, r->a[7], 4u);         /* 0x0D6B48 */
    push_long(m, r, 0x0D6B52u);                  /* 0x0D6B4C */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0D6B52 */
    wr8(m, object + 0x6Du, 0u);                  /* 0x0D6B56 */
    if (rd8(m, object + 0x6Du) == 0u)            /* 0x0D6B5A–0x0D6B5E */
        wr8(m, object + 0x6Du, 1u);              /* 0x0D6B60 */
out:
    r->a[7] += 4u;                               /* 0x0D6B66 */
    return 0;
}
