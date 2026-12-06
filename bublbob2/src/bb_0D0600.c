/* ROM 0x0D0600: dispatch on the object's state byte A0+0x6C through the long
 * table at 0x0D0610 (0x0D0678 = bare rts, 0x0D067A, 0x0D06A0).
 * Fix (full-register check): the 0x0D0678 entry is a bare rts, so on that path
 * the jsr's pushed return address is popped there and not left on the stack
 * (SP was 4 too low for every captured call, which takes index 0). */
#include "bb_auto.h"

int Bb_0D0600(const f3mem_t *m, f3regs_t *r)
{
    int16_t index;
    uint32_t target;

    r->d[0] = 0u;                                        /* 0x0D0600 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x6Cu);
                                                         /* 0x0D0602 move.b $6c(a0),d0 */
    index = (int16_t)(uint16_t)r->d[0];
    target = rd32(m, 0x000D0610u + 4u * (uint32_t)(int32_t)index);
                                                         /* 0x0D0606 jsr ([$d0610,pc,d0.w*4]) */
    push_long(m, r, 0x000D060Cu);                        /* the jsr pushes its return PC */
    switch (target) {
    case 0x000D0678u:                                   /* bare rts: nothing to run */
        r->a[7] += 4u;                                   /* the entry's rts pops the jsr's return address */
        break;
    case 0x000D067Au:
        if (Bb_0D067A(m, r) < 0)
            return -1;
        break;
    case 0x000D06A0u:
        if (Bb_0D06A0(m, r) < 0)
            return -1;
        break;
    default:                                            /* no capture reaches other entries */
        return -1;
    }
    /* 0x0D060C nop ; 0x0D060E rts */
    r->a[7] += 4u;
    return 0;
}
