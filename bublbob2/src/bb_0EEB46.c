/* ROM 0x0EEB46: copy tile words into a playfield rectangle, attaching
 * the attribute in D0 with bits 14 and 15 set. Rows and columns are
 * traversed backwards in the destination and forwards in the source. */
#include "bb_auto.h"

int Bb_0EEB46(const f3mem_t *m, f3regs_t *r)
{
    uint16_t columns = (uint16_t)r->d[2];
    uint16_t rows = (uint16_t)r->d[3];

    r->d[0] |= 0xC000u;                                      /* 0x0EEB46 */
    r->d[1] += (uint16_t)((uint32_t)rows << 8);                /* 0x0EEB4A-0x0EEB50 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)columns;             /* 0x0EEB52-0x0EEB54 */
    r->d[1] += r->d[4] * 4u + 4u;                            /* 0x0EEB56-0x0EEB5E */
    do {
        uint16_t remaining = columns;                        /* 0x0EEB68 */

        r->a[1] = r->d[1];                                   /* 0x0EEB60 */
        r->d[1] -= 0x100u;                                   /* 0x0EEB62 */
        do {
            uint16_t tile = rd16(m, r->a[0]);                 /* 0x0EEB6A */

            r->a[0] += 2u;
            r->a[1] -= 2u;
            wr16(m, r->a[1], tile);
            r->a[1] -= 2u;                                   /* 0x0EEB6C */
            wr16(m, r->a[1], (uint16_t)r->d[0]);
        } while (remaining-- != 0u);                         /* 0x0EEB6E */
    } while (rows-- != 0u);                                   /* 0x0EEB72 */
    r->d[4] |= 0xFFFFu;
    r->d[3] |= 0xFFFFu;
    r->a[7] += 4u;                                           /* 0x0EEB76 */
    return 0;
}
