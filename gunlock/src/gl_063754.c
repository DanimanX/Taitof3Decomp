/* ROM 0x063754: clear the active word of the object at A4. */
#include "gl_auto.h"

int Gl_063754(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4], 0u);          /* 0x063754 clr.w (a4) */
    r->a[7] += 4u;                 /* 0x063756 rts */
    return 0;
}
