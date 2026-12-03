/* ROM 0x0D41BE: classify the target's height and tick the movement timer.
 * On expiry, reload it and toggle the movement mode. */
#include "bb_auto.h"

int Bb_0D41BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t target = rd32(m, enemy + 0x7Cu);               /* 0x0D41BE */
    uint16_t dy = (uint16_t)(rd16(m, target + 0x0Au) - rd16(m, enemy + 0x0Au)); /* 0x0D41C2-0x0D41C6 */
    uint16_t timer;

    r->a[0] = target;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
    if (dy == 0u) {                                         /* 0x0D41CA */
        wr8(m, enemy + 0x6Au, 0u);                          /* 0x0D41CC */
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41D0 */
        wr8(m, enemy + 0x6Du, 2u);                          /* 0x0D41D4 */
    } else if (dy & 0x8000u) {                              /* 0x0D41DC-0x0D41DE */
        wr8(m, enemy + 0x6Du, 0u);                          /* 0x0D41E0 */
    } else {
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41E6 */
        wr8(m, enemy + 0x6Du, 1u);                          /* 0x0D41EA */
    }
    timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);                          /* 0x0D41F0 */
    if (timer & 0x8000u) {                                  /* 0x0D41F4 */
        uint16_t period = rd16(m, enemy + 0x7Au);           /* 0x0D41F6 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | period;
        wr16(m, enemy + 0x60u, period);                     /* 0x0D41FA */
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41FE */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u);  /* 0x0D4202 */
    }
    r->a[7] += 4u;                                           /* 0x0D4208 */
    return 0;
}
