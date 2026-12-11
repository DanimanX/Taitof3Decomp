/* ROM 0x06D754: perspective-divide (D0, D1) by layer-1 camera scale via Gl_02A104 and branch to Gl_06D786. */
#include "gl_auto.h"

int Gl_06D754(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x06D75Au);                         /* 0x06D754 jsr $2a104.l */
    if (Gl_02A104(m, r) < 0)
        return -1;
    return Gl_06D786(m, r);                             /* 0x06D75A bra.b $6d786 */
}
