/* ROM 0x0E9564: clear the byte at A5-0x7ECE (0x400132) and tail-jump to
 * 0x0E98E6, which is not a function of its own in functions.tsv and has no
 * translation, so the capture ends at the jump (ROM 0x0E9568).
 *
 * SEGMENT: the two instructions (0x0E9564 clr.b, 0x0E9568 bra.w) are what the
 * capture grades; the code reached at 0x0E98E6 has no capture (not counted). */
#include "bb_auto.h"

int Bb_0E9564(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x7ECEu, 0u);             /* 0x0E9564 clr.b -$7ece(a5) */
    return 0;                                  /* 0x0E9568 bra.w 0x0E98E6 */
}
