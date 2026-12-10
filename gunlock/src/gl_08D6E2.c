/* ROM 0x08D6E2: Update the direction and timed position of the boss component. */
#include "gl_auto.h"

int Gl_08D6E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t mode = rd16(m, obj + 0x1ECu); /* 0x08D6E2 */
    r->d[0] = set_word(r->d[0], mode);
    if (mode != 0) { /* 0x08D6E6 */
        int16_t height = (int16_t)rd16(m, obj + 0x1EEu);
        if (mode == 2u || (mode == 3u && height <= 8)) /* 0x08D6E8–0x08D704 */
            wr16(m, obj + 0x1E8u, 0); /* 0x08D706 */
        else if (mode != 3u && height >= 8) /* 0x08D6F4–0x08D6FC */
            wr16(m, obj + 0x1E8u, 1); /* 0x08D70E */
    }

    uint16_t timer = rd16(m, obj + 0x1E6u); /* 0x08D714 */
    if ((int16_t)timer < 0) { /* 0x08D718 */
        uint16_t direction = rd16(m, obj + 0x1E8u); /* 0x08D71A */
        r->d[0] = set_word(r->d[0], direction);
        if (direction > 2u) { /* 0x08D71E–0x08D72C */
            direction = 0;
            r->d[0] = 0; /* 0x08D72E */
        }
        timer = rd16(m, 0x08D784u + 2u * direction);
        wr16(m, obj + 0x1E6u, timer); /* 0x08D730 / 0x08D748 / 0x08D764 */
        uint16_t position = rd16(m, obj + 0x1E4u);
        if (direction == 0) { /* 0x08D738–0x08D746 */
            --position;
            wr16(m, obj + 0x1E4u, (int16_t)position < 0 ? 0 : position);
        } else { /* 0x08D750–0x08D762 / 0x08D76C–0x08D77C */
            ++position;
            if ((int16_t)position > 3)
                position = direction == 1 ? 3u : 2u;
            wr16(m, obj + 0x1E4u, position);
        }
    }
    wr16(m, obj + 0x1E6u, (uint16_t)(timer - 1u)); /* 0x08D77E */
    r->a[7] += 4u; /* 0x08D782 */
    return 0;
}
