/* ROM 0x0A0D58: reset sub-state A5-0x3F6 via Pb_0916C6 and set main state 0x41F772 to 0x25. */
#include "pb_auto.h"

int Pb_0A0D58(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A0D5Eu);                   /* 0x0A0D58 jsr $916c6.l */
    if (Pb_0916C6(m, r) < 0) return -1;

    wr16(m, 0x0041F772u, 0x0025u);                  /* 0x0A0D5E move.w #$25, $41f772.l */
    r->a[7] += 4u;                                  /* 0x0A0D66 rts */
    return 0;
}
