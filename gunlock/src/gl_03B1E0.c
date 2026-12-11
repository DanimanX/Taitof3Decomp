/* ROM 0x03B1E0: initialize debris animation 0x03BA83 / 0x0C4F30 and arm 0x03B418 */
#include "gl_auto.h"

int Gl_03B1E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x60u, 0x0003BA83u);                   /* 0x03B1E0 move.l #$3ba83,$60(a4) */
    wr32(m, a4 + 0x64u, 0x000C4F30u);                   /* 0x03B1E8 move.l #$c4f30,$64(a4) */
    wr32(m, a4 + 0x04u, 0x0003B418u);                   /* 0x03B410 move.l #$3b418,$4(a4) */
    return Gl_03B418(m, r);                             /* 0x03B1F0 bra.w $3b410 -> falls into 0x03B418 */
}
