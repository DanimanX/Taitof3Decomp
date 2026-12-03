/* ROM 0x00E908: advance to the next sprite slot and initialize the
 * remaining descriptor records until the 0xFFFF sentinel. */
#include "bb_auto.h"

int Bb_00E908(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[0];
    uint32_t descriptor = r->a[1];

    for (;;) {
        uint16_t x;

        sprite += 0x20u;                      /* 0x00E908-0x00E90C */
        x = rd16(m, descriptor);              /* 0x00E8D8 */
        descriptor += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
        if (x == 0xFFFFu)                     /* 0x00E8DA-0x00E8DE */
            break;

        wr8(m, sprite, rd8(m, sprite) | 0x80u); /* 0x00E8E0 */
        wr16(m, sprite + 0x10u, 0u);          /* 0x00E8E4 */
        wr16(m, sprite + 6u, x);              /* 0x00E8EA */
        wr16(m, sprite + 0xAu, rd16(m, descriptor)); /* 0x00E8EE */
        descriptor += 2u;
        wr16(m, sprite + 4u, rd16(m, descriptor)); /* 0x00E8F2 */
        descriptor += 3u;                     /* 0x00E8F2-0x00E8F6 */
        wr8(m, sprite + 0xEu, rd8(m, descriptor)); /* 0x00E8FA */
        descriptor++;
        wr16(m, sprite + 0x12u, rd16(m, descriptor) + 0xF800u); /* 0x00E8FE-0x00E902 */
        descriptor += 2u;
    }

    r->a[0] = sprite;
    r->a[1] = descriptor;
    r->a[7] += 4u;                             /* 0x00E90E */
    return 0;
}
