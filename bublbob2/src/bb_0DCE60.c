/* ROM 0x0DCE60: diagonal step down-left: x -= D5, y += D5.
 * One of the four handlers 0x0DCE4C/0x0DCE56/0x0DCE60/0x0DCE6A that
 * 0x0DCDFE picks with jsr ([$dce34,pc,d0.w*4]) on the facing byte A6+0x62.
 * A6 = object, D5.l = speed (16.16). Ends with its own rts. */
#include "bb_auto.h"

int Bb_0DCE60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);       /* 0x0DCE60 sub.l d5,6(a6) */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[5]); /* 0x0DCE64 add.l d5,$a(a6) */
    r->a[7] += 4u;                                     /* 0x0DCE68 rts */
    return 0;
}
