/* ROM 0x031C64: set AI animation table 0x031E38 and call Kk_031FAC (yields 1 frame at 0x000A86). */
#include "kk_auto.h"

int Kk_031C64(const f3mem_t *m, f3regs_t *r)
{
    /* 0x031C64: lea.l $31e38.l, a0 */
    r->a[0] = 0x00031E38u;
    /* 0x031C6A: jsr $31fac.l */
    push_long(m, r, 0x00031C70u);
    return Kk_031FAC(m, r);
    /* 0x031C70..0x031CCA (no capture reaches it yet, not counted) */
}
