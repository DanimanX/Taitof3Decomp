/* ROM 0x03B334: Select the trail animation and sprite data, then run the first step. */
#include "gl_auto.h"

int Gl_03B334(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60, 0x03BA83); /* 0x03B334 */
    wr32(m, r->a[4] + 0x64, 0x0C4F24); /* 0x03B33C */
    return Gl_03B450(m, r); /* 0x03B344 tail branch */
}
