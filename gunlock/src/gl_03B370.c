/* ROM 0x03B370: select effect script 0x3B987 and art pointer 0x0C4CA8 at
 * A4+0x60/A4+0x64, then run the shared per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B370(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003B987u);        /* 0x03B370 move.l #$3b987,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4CA8u);        /* 0x03B378 move.l #$c4ca8,$64(a4) */
    return Gl_03B450(m, r);                       /* 0x03B380 bra.w $3b450 */
}
