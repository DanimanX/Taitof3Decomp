/* ROM 0x014040: synthetic entry inside MOVE.L at 0x01403E, initialize the object. */
#include "gl_auto.h"

int Gl_014040(const f3mem_t *m, f3regs_t *r)
{
    /* 0x014040 ori.b #0,d2 leaves the byte unchanged. */
    r->d[1] = set_word(r->d[1], 0xAAABu); /* 0x014044 */
    r->a[0] = 0x014070u;                 /* 0x014048 */
    push_long(m, r, 0x014050u);          /* 0x01404C */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x014056u);         /* 0x014050 */
    r->pc = 0x014056u;
    return 0;
}
