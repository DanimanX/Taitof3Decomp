/* ROM 0x0455EA: arm sub-object slot A4+0x280 and set handler A4+0x288 to 0x0455FA. */
#include "gl_auto.h"

int Gl_0455EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x288u, 0x000455FAu);             /* 0x0455EA move.l #$455fa,$288(a4) */
    wr16(m, a4 + 0x280u, 0xFFFFu);                 /* 0x0455F2 move.w #$ffff,$280(a4) */
    r->a[7] += 4u;                                 /* 0x0455F8 rts */
    return 0;
}
