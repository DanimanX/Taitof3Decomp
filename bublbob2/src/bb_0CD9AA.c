/* ROM 0x0CD9AA: advance enemy X by D5 in facing direction +0x68 and update facing bit 0 of +0x3 when +0x6D is clear. */
#include "bb_auto.h"

int Bb_0CD9AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) == 0u) {            /* 0x0CD9AA-0x0CD9AE */
        if (rd8(m, a6 + 0x68u) == 0u) {        /* 0x0CD9B0-0x0CD9B4 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0CD9B6 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u); /* 0x0CD9BA */
        } else {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0CD9C2 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0CD9C6 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CD9C0/0x0CD9CC rts */
    return 0;
}
