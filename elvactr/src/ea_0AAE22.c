/* ROM 0x0AAE22: object state init. Halve the signed 16-bit value that
 * Ea_001338 returns (a randomised field at A5-0x785E), store it in the
 * object's +0x64, install state handler 0x0AAE3C in +0x0C, and tail-dispatch
 * through the object's current handler pointer (A4+0x10):
 *
 *   0AAE22  jsr 0x001338
 *   0AAE28  ext.l D0 ; asr.l #1,D0
 *   0AAE2C  move.l D0,A4+0x64
 *   0AAE30  move.l #$0AAE3C,A4+0x0C
 *   0AAE38  jmp ([A4+0x10])          (run the object's handler chain and ret)
 *
 * Capture: A4 = 0x41A000 with A4+0x10 poked to a bare ROM `rts` (0x003FF2),
 * so the dispatch returns; post is that return with SP + 4. */
#include "ea_auto.h"

int Ea_0AAE22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0;

    push_long(m, r, 0x0AAE28u);                    /* 0x0AAE22 jsr $1338.l */
    Ea_001338(m, r);                               /* pops the return address */
    d0 = (int32_t)(int16_t)(uint16_t)r->d[0];      /* 0x0AAE28 ext.l d0 */
    d0 >>= 1;                                      /* 0x0AAE2A asr.l #1,d0 */
    r->d[0] = (uint32_t)d0;
    wr32(m, a4 + 0x0064u, (uint32_t)d0);           /* 0x0AAE2C */
    wr32(m, a4 + 0x000Cu, 0x0AAE3Cu);              /* 0x0AAE30 */
    /* 0x0AAE38 jmp $3fd8.w: the object's +0x10 step slot runs and returns to our caller. */
    if (rd32(m, a4 + 0x0010u) == 0x003FF2u) {      /* a bare rts in the slot */
        r->a[7] += 4u;
        return 0;
    }
    return Ea_003FD8(m, r);
}
