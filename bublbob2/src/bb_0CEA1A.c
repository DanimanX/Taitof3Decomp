/* ROM 0x0CEA1A: dispatch the boss movement for state A6+0x6C. */
#include "bb_auto.h"

int Bb_0CEA1A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x6Cu);               /* 0x0CEA1A moveq, 0x0CEA1C move.b */
    push_long(m, r, 0x000CEA26u);                    /* 0x0CEA20 jsr via table 0x0CEA2A */
    switch (r->d[0]) {
    case 0u:
        if (Bb_0CEA36(m, r) < 0)
            return -1;
        break;
    case 1u:                                        /* ROM 0x0CEAC8: return immediately. */
        r->a[7] += 4u;                               /* 0x0CEAC8 rts */
        break;
    case 2u:                                        /* ROM 0x0CEACA: return immediately. */
        r->a[7] += 4u;                               /* 0x0CEACA rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                    /* 0x0CEA26 nop, 0x0CEA28 rts */
    return 0;
}
