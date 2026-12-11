/* ROM 0x008800: attract-loop coin-prompt tail; branches to 0x008812 and yields 1 frame via 0x008926 (0x0014F2). */
#include "gl_auto.h"

int Gl_008800(const f3mem_t *m, f3regs_t *r)
{
    /* 0x008800 bra.w $8812 */
    r->d[0] = 1u;                                       /* 0x008812 moveq #$1, d0 */
    push_long(m, r, 0x00008818u);                       /* 0x008814 jsr $8926(pc) */
    if (Gl_008926(m, r) < 0)
        return -1;
    if (r->pc != 0u && r->pc != 0x00008818u)
        return 0;

    /* 0x008818..0x008922 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
