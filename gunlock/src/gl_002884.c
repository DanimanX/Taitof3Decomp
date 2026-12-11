/* ROM 0x002884: Clear bit 9 (0x0200) in video/scroll control word at A5-0x7F22 (0x4000DE) */
#include "gl_auto.h"

int Gl_002884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F22u;

    wr16(m, addr, rd16(m, addr) & 0xFDFFu);             /* 0x002884 andi.w #$fdff, -$7f22(a5) */
    r->a[7] += 4u;                                      /* 0x00288A rts */
    return 0;
}
