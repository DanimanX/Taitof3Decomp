/* ROM 0x0BCBC4: write palette entries from table 0x0BCC0E[idx & 0x1F] to target buffer or A5-0x16F4. */
#include "bb_auto.h"

int Bb_0BCBC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 8u) + 2u;       /* 0x0BCBC8-0x0BCBCC */
    uint16_t d1 = 3u;                          /* 0x0BCBD0 */
    uint16_t flag = rd16(m, sp + 6u);          /* 0x0BCBD4 */
    uint16_t idx;
    uint32_t a1;

    if (flag != 0u) {                          /* 0x0BCBD8 */
        a0 = r->a[5] - 0x16F4u + 2u;           /* 0x0BCBDA-0x0BCBDE */
        d1 = 6u;                               /* 0x0BCBE2 */
    }
    idx = rd16(m, sp + 4u) & 0x1Fu;            /* 0x0BCBE6-0x0BCBEA */
    a1 = rd32(m, 0x0BCC0Eu + (uint32_t)idx * 4u); /* 0x0BCBEE */
    do {
        wr32(m, a0, rd32(m, a1 + (uint32_t)d1 * 4u)); /* 0x0BCBF4 */
        a0 += 0xAu;                            /* 0x0BCBF8 */
    } while ((d1 = (uint16_t)(d1 - 1u)) != 0xFFFFu); /* 0x0BCBFC */
    r->a[7] += 4u;                             /* 0x0BCC04 */
    return 0;
}
