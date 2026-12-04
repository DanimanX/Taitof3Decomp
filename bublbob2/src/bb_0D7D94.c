/* ROM 0x0D7D94: move horizontally and update the sprite facing bit. */
#include "bb_auto.h"

int Bb_0D7D94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    uint32_t speed = r->d[5];
    wr32(m, r->a[7] - 4u, speed);                                 /* 0x0D7D94 */

    if (rd8(m, actor + 0x6Du) == 3u) {                            /* 0x0D7D98 */
        speed <<= 1;                                             /* 0x0D7DA0 */
        uint8_t step = rd8(m, actor + 0x6Eu);
        if (step == 3u || step == 1u)                                 /* 0x0D7DA2-0x0D7DB2 */
            speed = 0u;
    }
    uint32_t position = rd32(m, actor + 6u);
    uint8_t visual = rd8(m, actor + 3u);
    if (rd8(m, actor + 0x66u) == 0u) {                            /* 0x0D7DB4 */
        wr32(m, actor + 6u, position + speed);                     /* 0x0D7DBA */
        wr8(m, actor + 3u, visual & 0xFEu);                       /* 0x0D7DBE */
    } else {
        wr32(m, actor + 6u, position - speed);                     /* 0x0D7DC6 */
        wr8(m, actor + 3u, visual | 1u);                          /* 0x0D7DCA */
    }
    r->d[5] = rd32(m, r->a[7] - 4u);                             /* 0x0D7DD0 */
    r->a[7] += 4u;                                                /* 0x0D7DD4 */
    return 0;
}
