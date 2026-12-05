/* ROM 0x0D061C: dispatch on the object's state byte A0+0x6C through the long
 * table at 0x0D062C (0x0D0702, 0x0D073E, 0x0D0758, 0x0D098A). */
#include "bb_auto.h"

int Bb_0D061C(const f3mem_t *m, f3regs_t *r)
{
    int16_t index;
    uint32_t target;

    r->d[0] = 0u;                                        /* 0x0D061C moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x6Cu);
                                                         /* 0x0D061E move.b $6c(a0),d0 */
    index = (int16_t)(uint16_t)r->d[0];
    target = rd32(m, 0x000D062Cu + 4u * (uint32_t)(int32_t)index);
                                                         /* 0x0D0622 jsr ([$d062c,pc,d0.w*4]) */
    push_long(m, r, 0x000D0628u);                        /* the jsr pushes its return PC */
    switch (target) {
    case 0x000D0702u:
        if (Bb_0D0702(m, r) < 0)
            return -1;
        break;
    case 0x000D073Eu:
        if (Bb_0D073E(m, r) < 0)
            return -1;
        break;
    case 0x000D0758u:
        if (Bb_0D0758(m, r) < 0)
            return -1;
        break;
    case 0x000D098Au:
        if (Bb_0D098A(m, r) < 0)
            return -1;
        break;
    default:                                            /* no capture reaches other entries */
        return -1;
    }
    /* 0x0D0628 nop ; 0x0D062A rts */
    r->a[7] += 4u;
    return 0;
}
