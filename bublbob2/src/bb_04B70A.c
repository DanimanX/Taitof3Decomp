/* ROM 0x04B70A: initialise the 224-line raster slot at A5+0x2288 (phase 0,
 * step 0x100, amplitude 0xFEE0, long step 0xFFE00000, growth 0xC000) and pass
 * the flip index to the shared setup at 0x04B732 (Bb_04B732). */
#include "bb_auto.h"

int Bb_04B70A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 + 0x2288u;

    r->a[4] = a4;                              /* 0x04B70A lea $2288(a5),a4 */
    wr16(m, a4 + 0x00u, 0u);                   /* 0x04B70E */
    wr16(m, a4 + 0x02u, 0x0100u);              /* 0x04B712 */
    wr16(m, a4 + 0x04u, 0xFEE0u);              /* 0x04B718 */
    wr32(m, a4 + 0x06u, 0xFFE00000u);          /* 0x04B71E */
    wr32(m, a4 + 0x0Au, 0x0000C000u);          /* 0x04B726 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x8000u)); /* 0x04B72E */
    return Bb_04B732(m, r);                    /* 0x04B732, ends with its rts */
}
