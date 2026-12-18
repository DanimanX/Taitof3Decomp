/* ROM 0x007722: compute forward X distance in d0.w to target (a2+0x6C), or 0x7FFF if behind. */
#include "kk_auto.h"

int Kk_007722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t self_x = rd16(m, a2 + 4u);                            /* 0x007722 move.w $4(a2),d0 */
    uint16_t targ_x = rd16(m, rd32(m, a2 + 0x6Cu) + 4u);
    uint16_t d0_w = (uint16_t)(self_x - targ_x);                   /* 0x007726 sub.w ([$6c,a2],$4),d0 */

    if (d0_w != 0u) {                                              /* 0x00772E beq.b $774c */
        if ((int16_t)self_x > (int16_t)targ_x) {                   /* 0x00773E (no capture reaches it yet, not counted) */
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u)
                d0_w = 0x7FFFu;
        } else {
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u)                /* 0x007748 (no capture reaches it yet, not counted) */
                d0_w = 0x7FFFu;
            else
                d0_w = (uint16_t)(-(int16_t)d0_w);                 /* 0x00773A neg.w d0 */
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->a[7] += 4u;                                                 /* 0x00773C / 0x007746 / 0x00774C rts */
    return 0;
}
