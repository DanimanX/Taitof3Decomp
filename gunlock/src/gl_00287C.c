/* ROM 0x00287C: Clear bit 13 (0x2000) in video/scroll control word at A5-0x7F24 (0x4000DC) */
#include "gl_auto.h"

int Gl_00287C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F24u;

    wr16(m, addr, rd16(m, addr) & 0xDFFFu);             /* 0x00287C andi.w #$dfff, -$7f24(a5) */
    r->a[7] += 4u;                                      /* 0x002882 rts */
    return 0;
}
