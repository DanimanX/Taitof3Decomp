/* ROM 0x0046F6: check ROM word 0x0FFFFE == 2 (skipping the coin prompt on rev 3) and yield via Gl_0014F2 at 0x00475A. */
#include "gl_auto.h"

int Gl_0046F6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x000FFFFEu) == 2u) {           /* 0x0046F6..0x0046FE cmpi.w #$2, $ffffe.l ; bne.b $475a (no capture reaches it yet, not counted) */
        return -1;
    }

    push_word(m, r, 1u);                        /* 0x00475A move.w #$1, -(a7) */
    push_long(m, r, 0x00004764u);               /* 0x00475E jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00004764u)                   /* yielded to scheduler */
        return 0;

    /* 0x004764.. (no capture resumes past yield yet, not counted) */
    return -1;
}
