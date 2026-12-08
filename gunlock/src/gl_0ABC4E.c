/* ROM 0x0ABC4E: turn the two video-mix bytes at 0x4000D0/0x4000D2 into two
 * 32-bit 8.16-ish scale factors in D0/D1 (different multipliers for the two
 * screen modes selected by the byte at 0x4022AF). */
#include "gl_auto.h"

int Gl_0ABC4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                               /* 0x0ABC4E moveq #$0,d0 */

    if (rd8(m, a5 - 0x5D51u) == 0u) {           /* 0x0ABC50 tst.b -$5d51(a5) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd8(m, 0x4000D0u) * 0xD7; /* 0x0ABC58/0x0ABC5E */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd8(m, 0x4000D2u) * 0xD3; /* 0x0ABC62/0x0ABC68 */
    } else {                                    /* 0x0ABC54 bne.w $abc72 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd8(m, 0x4000D0u) * (int16_t)0xFF79; /* 0x0ABC72/0x0ABC78 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd8(m, 0x4000D2u) * (int16_t)0xFF7D; /* 0x0ABC7C/0x0ABC82 */
    }

    r->d[0] <<= 8;                              /* 0x0ABC86 lsl.l #$8,d0 */
    r->d[1] <<= 8;                              /* 0x0ABC88 lsl.l #$8,d1 */
    r->a[7] += 4u;                              /* 0x0ABC8A rts */
    return 0;
}
