/* ROM 0x03B3D4: select effect script 0x3BA15 and art pointer 0x0C4D38 at
 * A4+0x60/A4+0x64, then run the shared per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B3D4(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003BA15u);        /* 0x03B3D4 move.l #$3ba15,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4D38u);        /* 0x03B3DC move.l #$c4d38,$64(a4) */
    return Gl_03B450(m, r);                       /* 0x03B3E4 bra.w $3b450 */
}
