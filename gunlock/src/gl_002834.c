/* ROM 0x002834: Set bit 13 (0x2000) in video/scroll control word at A5-0x7F1C (0x4000E4) */
#include "gl_auto.h"

int Gl_002834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F1Cu;

    wr16(m, addr, rd16(m, addr) | 0x2000u);             /* 0x002834 ori.w #$2000, -$7f1c(a5) */
    r->a[7] += 4u;                                      /* 0x00283A rts */
    return 0;
}
