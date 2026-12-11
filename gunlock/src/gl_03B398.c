/* ROM 0x03B398: select effect script 0x3BA15 and art pointer 0x0C4D8C at
 * A4+0x60/A4+0x64, then run the shared per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B398(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003BA15u);        /* 0x03B398 move.l #$3ba15,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4D8Cu);        /* 0x03B3A0 move.l #$c4d8c,$64(a4) */
    return Gl_03B450(m, r);                       /* 0x03B3A8 bra.w $3b450 */
}
