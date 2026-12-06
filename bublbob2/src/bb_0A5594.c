/* ROM 0x0A5594: advance the second credit rise counter and publish its jitter offset. */
#include "bb_auto.h"

int Bb_0A5594(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t counter = a5 - 0x7D6Cu;
    uint16_t rise = rd16(m, counter);          /* 0x0A559C */

    if (rd8(m, a5 + 0x698Au) != 0u && (int16_t)rise < 0) { /* 0x0A5594–0x0A55A2 */
        int16_t phase = (int16_t)rd16(m, a5 + 0x6986u); /* 0x0A55BA */
        uint32_t offset = (uint32_t)((int32_t)phase * 2);
        uint16_t dx = rd16(m, 0x0A5900u + offset); /* 0x0A55AC / 0x0A55BE */

        push_movem(m, r, 0x0C03u);             /* 0x0A55A4 movem.l d0-d1/a2-a3,-(a7) */
        r->a[2] = a5 - 0x6B98u;                /* 0x0A55A8 lea -$6b98(a5),a2 */
        r->a[3] = 0x000A5900u;                 /* 0x0A55AC lea $a5900(pc),a3 */
        wr16(m, counter, (uint16_t)(rise + 1u)); /* 0x0A55B2 */
        wr16(m, a5 - 0x7D80u, dx);            /* 0x0A55BE */
        r->d[0] = rd32(m, r->a[7] + 0u);       /* 0x0A55C4 movem.l (a7)+,d0-d1/a2-a3 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[3] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;                            /* 0x0A55CC / 0x0A55CE */
    return 0;
}
