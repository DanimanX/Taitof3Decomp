/* ROM 0x03B30C: set animation stream 0x03BA83 and sprite table 0x0C4D08, then enter 0x03B450. */
#include "gl_auto.h"

int Gl_03B30C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x60u, 0x0003BA83u); /* 0x03B30C move.l #$3ba83,$60(a4) */
    wr32(m, a4 + 0x64u, 0x000C4D08u); /* 0x03B314 move.l #$c4d08,$64(a4) */
    return Gl_03B450(m, r);            /* 0x03B31C bra.w $3b450 */
}
