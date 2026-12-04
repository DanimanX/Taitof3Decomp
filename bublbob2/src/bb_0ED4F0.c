/* ROM 0x0ED4F0: pulse one coin output for eight ticks, then clear it for
 * eight ticks before resetting the phase and consuming a queued pulse. */
#include "bb_auto.h"

int Bb_0ED4F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t phase = r->a[0] + 2u;
    uint8_t mask = (uint8_t)(1u << (r->d[1] & 7u));
    uint8_t tick = (uint8_t)(rd8(m, phase) + 1u); /* 0x0ED4F0 */
    uint8_t d0 = (uint8_t)(tick - 8u);           /* 0x0ED4F4-0x0ED4F8 */

    wr8(m, phase, tick);
    if ((int8_t)tick < 8) {                     /* 0x0ED4FC */
        wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) | mask)); /* 0x0ED4FE-0x0ED500 */
    } else {
        uint8_t first = d0;

        d0 = (uint8_t)(d0 - 8u);                /* 0x0ED502 */
        if ((int8_t)first < 8) {                /* 0x0ED506 */
            wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) & ~mask)); /* 0x0ED508-0x0ED50A */
        } else {
            uint32_t pending = r->a[0] + 1u;

            wr8(m, phase, 0u);                  /* 0x0ED50C */
            wr8(m, pending, (uint8_t)(rd8(m, pending) - 1u)); /* 0x0ED510 */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->a[7] += 4u;                              /* 0x0ED514 */
    return 0;
}
