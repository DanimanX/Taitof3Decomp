/* ROM 0x0059C2: yield one frame in the countdown wait loop via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0059C2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                /* 0x0059C2 move.w #$1, -(a7) */
    push_long(m, r, 0x000059CCu);                       /* 0x0059C6 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000059CCu)
        return 0;

    /* 0x0059CC..0x005A3C (no capture reaches past yield yet, not counted) */
    return -1;
}
