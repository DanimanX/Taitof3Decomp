/* ROM 0x034368: fighter AI state segment: update status byte A2+0x67 via Kk_02A770, clear A2+0x58, and yield 1 frame at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

int Kk_034368(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00034368u:
        goto L_034368;
    default:
        /* 0x034378..0x0343A0 (no capture reaches it yet, not counted) */
        return -1;
    }

L_034368:
    /* 0x034368  jsr $2a770.l */
    push_long(m, r, 0x0003436Eu);
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    /* 0x03436E  clr.w $58(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);
    /* 0x034372  jsr $2a8a2.l */
    push_long(m, r, 0x00034378u);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
