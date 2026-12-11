/* ROM 0x03B794: Set debris frame sequence 0x03BA3C and sprite table 0x0C4E94, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B794(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B794 move.l #$3ba3c, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003BA3Cu);
    /* 0x03B79C move.l #$c4e94, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4E94u);
    /* 0x03B7A4 bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
