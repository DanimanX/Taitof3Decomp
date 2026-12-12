/* ROM 0x006188: yield for one tick before drawing the switch test. */
#include "gl_auto.h"

int Gl_006188(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                /* 0x006188 move.w #1,-(a7) */
    push_long(m, r, 0x006192u);         /* 0x00618C jsr $14f2 */
    /* Execution continues in the next task. The port test resumes at 0x006192. */
    return Gl_0014F2(m, r);
}
