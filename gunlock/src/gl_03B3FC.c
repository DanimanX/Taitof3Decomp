/* ROM 0x03B3FC: set the object's two script pointers and continue in 0x03B450. */
#include "gl_auto.h"

int Gl_03B3FC(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003BA5Eu);   /* 0x03B3FC move.l #$03BA5E,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4ED6u);   /* 0x03B404 move.l #$0C4ED6,$64(a4) */
    return Gl_03B450(m, r);              /* 0x03B40C bra.w $3b450 */
}
