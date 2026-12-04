/* ROM 0x0ED54C: pace queued coin sounds and issue sound 0x8B when enabled. */
#include "bb_auto.h"

int Bb_0ED54C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], pending = a5 - 0x7D8Eu, timer = a5 - 0x7D8Du;

    if (!rd8(m, pending)) {                    /* 0x0ED54C-0x0ED550 */
        wr8(m, timer, 0u);                     /* 0x0ED5A4 */
        goto out;
    }
    if (rd8(m, timer) != 4u) {                 /* 0x0ED552-0x0ED558 */
        wr8(m, timer, (uint8_t)(rd8(m, timer) + 1u)); /* 0x0ED59E */
        goto out;
    }
    wr8(m, timer, 0u);                         /* 0x0ED55A */
    wr8(m, pending, (uint8_t)(rd8(m, pending) - 1u)); /* 0x0ED55E */
    if (rd8(m, a5 - 0x7E62u))                  /* 0x0ED562-0x0ED566 */
        goto out;
    if (!rd8(m, a5 - 0x7E62u) && rd8(m, a5 + 0x21Cu) &&
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x0ED568-0x0ED57A */
        uint16_t sound;

        r->a[7] -= 2u;                         /* 0x0ED57C */
        wr16(m, r->a[7], 0x8Bu);
        sound = rd16(m, r->a[7]);              /* 0x0ED580 */
        r->a[7] += 2u;                         /* 0x0ED584 */
        if (sound != 0x8Bu)                    /* 0x0ED588 */
            goto out;
    }
    wr16(m, a5 - 0x32B4u, 0x8Bu);              /* 0x0ED58A */
    r->a[7] -= 2u;                             /* 0x0ED590 */
    wr16(m, r->a[7], 0x8Bu);
    push_long(m, r, 0x000ED59Au);               /* 0x0ED594 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0ED59A */

out:
    r->a[7] += 4u;                             /* 0x0ED59C / 0x0ED5A2 / 0x0ED5A8 */
    return 0;
}
