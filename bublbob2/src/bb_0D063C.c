/* ROM 0x0D063C: dispatch on the object's state byte A0+0x6C through the long
 * table at 0x0D064C (/w 0x0D09A4, 0x0D09EE, 0x0D0A5A). */
#include "bb_auto.h"

int Bb_0D063C(const f3mem_t *m, f3regs_t *r)
{
    int16_t index;
    uint32_t target;

    r->d[0] = 0u;                                        /* 0x0D063C moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x6Cu);
                                                         /* 0x0D063E move.b $6c(a0),d0 */
    index = (int16_t)(uint16_t)r->d[0];
    target = rd32(m, 0x000D064Cu + 4u * (uint32_t)(int32_t)index);
                                                         /* 0x0D0642 jsr ([$d064c,pc,d0.w*4]) */
    push_long(m, r, 0x000D0648u);                        /* the jsr pushes its return PC */
    switch (target) {
    case 0x000D09A4u:
        if (Bb_0D09A4(m, r) < 0)
            return -1;
        break;
    case 0x000D09EEu:
        if (Bb_0D09EE(m, r) < 0)
            return -1;
        break;
    case 0x000D0A5Au:
        if (Bb_0D0A5A(m, r) < 0)
            return -1;
        break;
    default:                                            /* no capture reaches other entries */
        return -1;
    }
    /* 0x0D0648 nop ; 0x0D064A rts */
    r->a[7] += 4u;
    return 0;
}
