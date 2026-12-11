/* ROM 0x00286C: Clear bit 13 (0x2000) in video/scroll control word at A5-0x7F1A (0x4000E6) */
#include "gl_auto.h"

int Gl_00286C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F1Au;

    wr16(m, addr, rd16(m, addr) & 0xDFFFu);             /* 0x00286C andi.w #$dfff, -$7f1a(a5) */
    r->a[7] += 4u;                                      /* 0x002872 rts */
    return 0;
}
