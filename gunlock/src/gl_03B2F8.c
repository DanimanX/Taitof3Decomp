/* ROM 0x03B2F8: set animation stream 0x03BA83 and sprite table 0x0C4F30, then enter 0x03B450. */
#include "gl_auto.h"

int Gl_03B2F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x60u, 0x0003BA83u); /* 0x03B2F8 move.l #$3ba83,$60(a4) */
    wr32(m, a4 + 0x64u, 0x000C4F30u); /* 0x03B300 move.l #$c4f30,$64(a4) */
    return Gl_03B450(m, r);            /* 0x03B308 bra.w $3b450 */
}
