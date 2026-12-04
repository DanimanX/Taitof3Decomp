/* ROM 0x0EEBBA: clear the four playfield banks selected by the mask
 * at A6+0xD, in descending bank order. */
#include "bb_auto.h"

int Bb_0EEBBA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                           /* 0x0EEBBA */
    wr16(m, r->a[7], (uint16_t)r->d[1]);
    r->d[0] = 3u;                                            /* 0x0EEBBC */
    do {
        unsigned bank = (uint16_t)r->d[0];

        if (rd8(m, r->a[6] + 0xDu) & (1u << bank)) {          /* 0x0EEBBE-0x0EEBC2 */
            r->a[0] = rd32(m, 0x0EEAC4u + bank * 4u);         /* 0x0EEBC4 */
            for (unsigned i = 0; i < 0x800u; ++i) {           /* 0x0EEBCA-0x0EEBD0 */
                wr32(m, r->a[0], 0u);
                r->a[0] += 4u;
            }
        }
        r->d[0] = (uint16_t)(bank - 1u);                     /* 0x0EEBD4 */
    } while (r->d[0] != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]);     /* 0x0EEBD8 */
    r->a[7] += 6u;                                           /* 0x0EEBD8-0x0EEBDA */
    return 0;
}
