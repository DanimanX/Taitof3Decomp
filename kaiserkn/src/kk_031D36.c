/* ROM 0x031D36: set AI animation table 0x031F4C and call Kk_031FAC (yields 1 frame at 0x000A86) */
#include "kk_auto.h"

int Kk_031D36(const f3mem_t *m, f3regs_t *r)
{
    /* 0x031D36: lea.l $31f4c.l, a0 */
    r->a[0] = 0x00031F4Cu;
    /* 0x031D3C: jsr $31fac.l */
    push_long(m, r, 0x00031D42u);
    return Kk_031FAC(m, r);
    /* 0x031D42..0x031D4C (no capture reaches it yet, not counted) */
}
