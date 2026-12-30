/* ROM 0x0A0E9E: reset transition/fade state via Pb_094B76 and set main state 0x41F772 to 0x11. */
#include "pb_auto.h"

int Pb_0A0E9E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A0EA4u);                   /* 0x0A0E9E jsr $94b76.l */
    if (Pb_094B76(m, r) < 0) return -1;

    wr16(m, 0x0041F772u, 0x0011u);                  /* 0x0A0EA4 move.w #$11, $41f772.l */
    r->a[7] += 4u;                                  /* 0x0A0EAC rts */
    return 0;
}
