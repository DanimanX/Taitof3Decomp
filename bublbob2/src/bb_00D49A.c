/* ROM 0x00D49A: translate each player's state byte (A5-0x3280 + p) via
 * table 0x00D4B6 into the two player HUD state words at A5+0x184. */
#include "bb_auto.h"

int Bb_00D49A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;                          /* 0x00D49A moveq #0,d0 */
    uint16_t d1 = 1u;                          /* 0x00D49C moveq #1,d1 */
    uint32_t d2 = 0u;                          /* 0x00D49E moveq #0,d2 */

    for (;;) {
        uint16_t w;
        d2 = (d2 & 0xFFFFFF00u) | rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)d0); /* 0x00D4A0 */
        w = rd16(m, 0x0000D4B6u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x00D4A6 */
        wr16(m, a5 + 0x0184u + (uint32_t)(int32_t)(int16_t)d0 * 2u, w);
        d0 += 1u;                              /* 0x00D4AE addq.l #1,d0 */
        d1 = (uint16_t)(d1 - 1u);              /* 0x00D4B0 dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = d0;
    r->d[1] = d1;                              /* moveq cleared the high word: d1 = 0x0000FFFF */
    r->d[2] = d2;
    r->a[7] += 4u;                             /* 0x00D4B4 rts */
    return 0;
}
