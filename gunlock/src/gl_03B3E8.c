/* ROM 0x03B3E8: set the object's two script pointers and continue in 0x03B450. */
#include "gl_auto.h"

int Gl_03B3E8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003BA3Cu);   /* 0x03B3E8 move.l #$03BA3C,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4E94u);   /* 0x03B3F0 move.l #$0C4E94,$64(a4) */
    return Gl_03B450(m, r);              /* 0x03B3F8 bra.w $3b450 */
}
