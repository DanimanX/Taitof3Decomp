/* ROM 0x008764: GAME OVER attract-loop delay tail; starts 40-frame countdown/yield via 0x008926 (yields via 0x0014F2). */
#include "gl_auto.h"

int Gl_008764(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00000028u;                              /* 0x008764 moveq #$28, d0 */
    push_long(m, r, 0x0000876Au);                       /* 0x008766 jsr $8926(pc) */
    if (Gl_008926(m, r) < 0)
        return -1;
    if (r->pc != 0u && r->pc != 0x0000876Au)
        return 0;

    /* 0x00876A..0x00878E (no capture resumes past the first yield yet, not counted) */
    return -1;
}
