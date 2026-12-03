/* ROM 0x0D0FCC: dispatch child A6's attached phase using the parent A0 state at +0x6C. */
#include "bb_auto.h"

int Bb_0D0FCC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0FCC moveq; 0x0D0FCE move.b */
    switch (r->d[0]) {                                  /* 0x0D0FD2 jsr via table 0x0D0FDC */
    case 0u:
        push_long(m, r, 0x000D0FD8u);
        if (Bb_0D10B2(m, r) < 0)
            return -1;
        break;
    case 1u:
        push_long(m, r, 0x000D0FD8u);
        if (Bb_0D10EE(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0FD8u);
        if (Bb_0D1108(m, r) < 0)
            return -1;
        break;
    case 3u:
        push_long(m, r, 0x000D0FD8u);
        if (Bb_0D115A(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0x0D0FD8 nop */
    r->a[7] += 4u;                                      /* 0x0D0FDA rts */
    return 0;
}
