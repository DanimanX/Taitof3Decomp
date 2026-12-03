/* ROM 0x0AC080: fill 31 longwords at A5+0x6BA0 with 0x70FF, set object A4
 * state +0x24 = 0x49, and mark visible/active via 0x0ABFC6. */
#include "bb_auto.h"

int Bb_0AC080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int i;

    for (i = 0x1E; i >= 0; i--)                /* 0x0AC080..0x0AC08E */
        wr32(m, a5 + 0x6BA0u + (uint32_t)i * 4u, 0x000070FFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    wr8(m, a4 + 0x24u, 0x49u);                 /* 0x0AC092 */
    /* 0x0AC098 bra.w 0x0ABFC6 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABFC6 */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABFCC */
    r->a[7] += 4u;                             /* 0x0ABFD2 rts */
    return 0;
}
