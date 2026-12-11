/* ROM 0x005344: attract/demo wait task; yields via Gl_0014F2. */
#include "gl_auto.h"

int Gl_005344(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                        /* 0x005344 move.w #$1, -(a7) */
    push_long(m, r, 0x0000534Eu);               /* 0x005348 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0000534Eu)                   /* yielded to scheduler */
        return 0;

    /* 0x00534E..0x005374 (no capture resumes past yield yet, not counted) */
    return -1;
}
