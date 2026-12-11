/* ROM 0x004A68: game-over/continue wait loop body; flash palette via Gl_005950 and yield via Gl_0014F2. */
#include "gl_auto.h"

int Gl_004A68(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00004A6Cu);                          /* 0x004A68 jsr $5950(pc) */
    if (Gl_005950(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                   /* 0x004A6C move.w #$1, -(a7) */
    push_long(m, r, 0x00004A76u);                          /* 0x004A70 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00004A76u)                              /* yielded to scheduler */
        return 0;

    /* 0x004A76..0x00514A (no capture resumes past the first yield yet, not counted) */
    return -1;
}
