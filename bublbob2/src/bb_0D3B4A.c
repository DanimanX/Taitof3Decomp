/* ROM 0x0D3B4A: reload the attack timer and request state 3 when the
 * target is close vertically and the enemy is allowed to attack. */
#include "bb_auto.h"

int Bb_0D3B4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x6Cu) - 1u);
    uint16_t dy;

    wr16(m, enemy + 0x6Cu, timer);                         /* 0x0D3B4A */
    if (!(timer & 0x8000u))                               /* 0x0D3B4E */
        goto done;
    wr16(m, enemy + 0x6Cu, (uint16_t)(rd16(m, enemy + 0x78u) << 2)); /* 0x0D3B50-0x0D3B56 */
    r->a[0] = rd32(m, enemy + 0x7Cu);                      /* 0x0D3B5A */
    dy = (uint16_t)(rd16(m, enemy + 0x0Au) - rd16(m, r->a[0] + 0x0Au)); /* 0x0D3B5E-0x0D3B62 */
    if (dy == 0u) {                                       /* 0x0D3B66 */
        uint16_t dx = (uint16_t)(rd16(m, enemy + 6u) - rd16(m, r->a[0] + 6u)); /* 0x0D3B68-0x0D3B6C */

        if (dx & 0x8000u)                                /* 0x0D3B70-0x0D3B72 */
            dx = (uint16_t)(0u - dx);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | dx;
        if ((int16_t)dx < 0x50)                           /* 0x0D3B74-0x0D3B78 */
            goto set_d0;
    }
    if (dy & 0x8000u)                                    /* 0x0D3B7A-0x0D3B7E */
        dy = (uint16_t)(0u - dy);
    if ((int16_t)dy <= 0x10 && !(rd8(m, enemy + 2u) & 0x80u)) /* 0x0D3B80-0x0D3B8C */
        wr8(m, enemy + 0x63u, 3u);                        /* 0x0D3B8E */
set_d0:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
done:
    r->a[7] += 4u;                                       /* 0x0D3B94 */
    return 0;
}
