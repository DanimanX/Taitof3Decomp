/* ROM 0x04B950: compute 0x01000000u / (0x100u - (D0 & 0xFFu)) into D0. */
#include "pb_auto.h"

int Pb_04B950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t d1;

    r->a[7] = save_sp;                              /* 0x04B950 movem.l d1,-(a7) */
    wr32(m, save_sp, r->d[1]);

    d1 = 0x0100u - (r->d[0] & 0x00FFu);             /* 0x04B954..0x04B95E andi.w #$ff,d0 ; move.l #$100,d1 ; sub.w d0,d1 */
    if (d1 == 0u) {
        return -1;
    }
    r->d[0] = 0x01000000u / d1;                     /* 0x04B960..0x04B966 move.l #$1000000,d0 ; divu.l d1,d0 */

    r->d[1] = rd32(m, save_sp);                     /* 0x04B96A movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                              /* 0x04B96E rts */
    return 0;
}
