/* ROM 0x0A4212: reflect the direction of a sprite moving out of bounds. */
#include "bb_auto.h"

int Bb_0A4212(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[2];
    int16_t x = (int16_t)rd16(m, sprite + 6u);
    uint8_t angle = rd8(m, sprite + 0x1Cu);
    uint8_t reflection;

    if (x < 0 || x > 0x140) { /* 0x0A4212-0x0A4220 */
        int points_left = angle >= 0x40u && angle <= 0xC0u;

        if (points_left != (x < 0)) /* 0x0A4234-0x0A4256 */
            goto done;
        reflection = angle >= 0x80u ? 0xF0u : 0x80u; /* 0x0A426C-0x0A428E */
    } else {
        int16_t y = (int16_t)rd16(m, sprite + 0xAu);

        if (y < 0) { /* 0x0A4222-0x0A4228 */
            if (angle > 0x80u) /* 0x0A4258-0x0A4260 */
                goto done;
        } else if (y > 0x100) { /* 0x0A422A-0x0A4230 */
            if (angle < 0x80u) /* 0x0A4262-0x0A426A */
                goto done;
        } else {
            goto done; /* 0x0A4232 */
        }
        reflection = 0xFFu; /* 0x0A4294-0x0A429E */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle; /* 0x0A4274, 0x0A4284, 0x0A4294 */
    angle = (uint8_t)(reflection - angle);   /* 0x0A427C, 0x0A428C, 0x0A429C */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | angle;
    wr8(m, sprite + 0x1Cu, angle);           /* 0x0A427E, 0x0A428E, 0x0A429E */

done:
    r->a[7] += 4u; /* 0x0A4232, 0x0A4282, 0x0A4292, 0x0A42A2 */
    return 0;
}
