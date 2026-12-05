/* ROM 0x01BCC4: return point of the 0x01BC70 palette-setup routine after its
 * Line-A 0xA01F copy trap — drop the 16 argument bytes, restore the
 * d0-d2/a0 frame and return:
 *
 *   01BCC4  adda.w #$10,a7
 *   01BCC8  bra.b $1bcd6
 *   01BCD6  movem.l (a7)+,d0-d2/a0
 *   01BCDA  rts
 *
 * The capture (F3_INJECT_ABORT, exit 0x01BCDA) takes its post state at the
 * rts, so the draft stops with the SP the ROM has there (entry + 0x20) and
 * does not model the rts pop. */
#include "bb_auto.h"

int Bb_01BCC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;

    r->a[7] += 0x10u;                          /* 0x01BCC4 adda.w #$10,a7 */
    sp = r->a[7];                              /* 0x01BCC8 bra.b $1bcd6 */
    r->d[0] = rd32(m, sp + 0u);                /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 0x10u;
    return 0;                                  /* 0x01BCDA rts (captured exit) */
}
