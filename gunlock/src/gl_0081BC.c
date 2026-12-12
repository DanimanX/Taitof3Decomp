/* ROM 0x0081BC: Initialize the character viewer and yield before the first redraw. */
#include "gl_auto.h"

int Gl_0081BC(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0xFFFFFFFFu;                             /* 0x0081BC */
    r->d[7] = set_word(r->d[7], 0x200);               /* 0x0081BE */
    push_word(m, r, 1);                                /* 0x0081C2 */
    push_long(m, r, 0x0081CCu);                        /* 0x0081C6 */
    return Gl_0014F2(m, r);
}
