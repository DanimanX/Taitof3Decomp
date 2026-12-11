/* ROM 0x001200: branch to Gl_001218 (clear diagnostic tile area and toggle selected page D0.w). */
#include "gl_auto.h"

int Gl_001200(const f3mem_t *m, f3regs_t *r)
{
    return Gl_001218(m, r);                    /* 0x001200 bra.b $1218 */
}
