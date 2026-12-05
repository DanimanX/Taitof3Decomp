/* ROM 0x04A16E: initialise the first raster line-scroll slot at A5+0x2288
 * (phase 0, step 0x100, amplitude 0x400, long step 0, growth 0x1000) and pick
 * the flip-dependent column from the 0x64D4 table, then fall through into the
 * shared slot/buffer setup at 0x04A196 (Bb_04A196). */
#include "bb_auto.h"

int Bb_04A16E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 + 0x2288u;

    r->a[4] = a4;                              /* 0x04A16E lea $2288(a5),a4 */
    wr16(m, a4 + 0x00u, 0u);                   /* 0x04A172 */
    wr16(m, a4 + 0x02u, 0x0100u);              /* 0x04A176 */
    wr16(m, a4 + 0x04u, 0x0400u);              /* 0x04A17C */
    wr32(m, a4 + 0x06u, 0u);                   /* 0x04A182 */
    wr32(m, a4 + 0x0Au, 0x00001000u);          /* 0x04A18A */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x8000u)); /* 0x04A192 */
    return Bb_04A196(m, r);                    /* 0x04A196, ends with its rts */
}
