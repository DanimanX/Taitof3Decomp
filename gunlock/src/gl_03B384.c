/* ROM 0x03B384: select effect script 0x3B9F1 and art pointer 0x0C4D8C at
 * A4+0x60/A4+0x64, then run the shared per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B384(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003B9F1u);        /* 0x03B384 move.l #$3b9f1,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4D8Cu);        /* 0x03B38C move.l #$c4d8c,$64(a4) */
    return Gl_03B450(m, r);                       /* 0x03B394 bra.w $3b450 */
}
