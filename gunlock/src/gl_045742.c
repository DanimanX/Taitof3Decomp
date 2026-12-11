/* ROM 0x045742: arm sub-object slot A4+0x2A0 and set handler A4+0x2A8 to 0x045752. */
#include "gl_auto.h"

int Gl_045742(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x2A8u, 0x00045752u);             /* 0x045742 move.l #$45752,$2a8(a4) */
    wr16(m, a4 + 0x2A0u, 0xFFFFu);                 /* 0x04574A move.w #$ffff,$2a0(a4) */
    r->a[7] += 4u;                                 /* 0x045750 rts */
    return 0;
}
