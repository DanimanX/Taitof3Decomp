/* ROM 0x03B320: set animation stream 0x03BA87 and sprite table 0x0C4E94, then enter 0x03B450. */
#include "gl_auto.h"

int Gl_03B320(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x60u, 0x0003BA87u); /* 0x03B320 move.l #$3ba87,$60(a4) */
    wr32(m, a4 + 0x64u, 0x000C4E94u); /* 0x03B328 move.l #$c4e94,$64(a4) */
    return Gl_03B450(m, r);            /* 0x03B330 bra.w $3b450 */
}
