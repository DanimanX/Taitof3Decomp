/* ROM 0x000C50: tail-jump to Gl_003BF6 (coin-pulse timer and sound command 3 trigger). */
#include "gl_auto.h"

int Gl_000C50(const f3mem_t *m, f3regs_t *r)
{
    return Gl_003BF6(m, r);                    /* 0x000C50 jmp $3bf6.w */
}
