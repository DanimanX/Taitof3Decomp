/* ROM 0x000AA4: tail-jump to the reset entry routine 0x000A7C. */
#include "gl_auto.h"

int Gl_000AA4(const f3mem_t *m, f3regs_t *r)
{
    return Gl_000A7C(m, r);                         /* 0x000AA4 jmp $000A7C.l */
}
