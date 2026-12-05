/* ROM 0x01C008: drift case of the airborne enemy physics 0x01BEFA (entered
 * from the 16-entry jump table at 0x01BFC2, index 3, 11 and 13): the
 * velocity d0 is halved arithmetically and subtracted from the object's x
 * (+6). It then branches to the shared tail 0x01C032 of 0x01BEAC, so this
 * fragment owns 0x01C008-0x01C00E only.
 * Capture: injected call plus the natural enemy/player physics hits, exit PC
 * 0x01C032 (the bra target), so a7 is left as at entry - the epilogue and rts
 * belong to 0x01BEAC and are not part of it. */
#include "bb_auto.h"

int Bb_01C008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d0;

    d0 = (uint32_t)((int32_t)r->d[0] >> 1);    /* 0x01C008 asr.l #1,d0 */
    r->d[0] = d0;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);   /* 0x01C00A sub.l d0,$6(a6) */
    /* 0x01C00E bra.b 0x01C032 - the shared tail of 0x01BEAC (capture exit) */
    return 0;
}
