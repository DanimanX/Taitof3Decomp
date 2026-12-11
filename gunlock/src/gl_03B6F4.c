/* ROM 0x03B6F4: Set debris frame sequence 0x03B99C and sprite table 0x0C4CCC, then tail-call Gl_03B7C6. */
#include "gl_auto.h"

int Gl_03B6F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03B6F4 move.l #$3b99c, $60(a4) */
    wr32(m, a4 + 0x60u, 0x0003B99Cu);
    /* 0x03B6FC move.l #$c4ccc, $64(a4) */
    wr32(m, a4 + 0x64u, 0x000C4CCCu);
    /* 0x03B704 bra.w $3b7c6 */
    return Gl_03B7C6(m, r);
}
