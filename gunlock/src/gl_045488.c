/* ROM 0x045488: arm right-wing sub-object slot A4+0x260 and set handler A4+0x268 to 0x045498. */
#include "gl_auto.h"

int Gl_045488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x268u, 0x00045498u);             /* 0x045488 move.l #$45498,$268(a4) */
    wr16(m, a4 + 0x260u, 0xFFFFu);                 /* 0x045490 move.w #$ffff,$260(a4) */
    r->a[7] += 4u;                                 /* 0x045496 rts */
    return 0;
}
