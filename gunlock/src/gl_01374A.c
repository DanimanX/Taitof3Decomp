/* ROM 0x01374A: Begin round initialization through the first task switch. */
#include "gl_auto.h"

int Gl_01374A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01374Eu);                        /* 0x01374A */
    return Gl_013886(m, r);
}
