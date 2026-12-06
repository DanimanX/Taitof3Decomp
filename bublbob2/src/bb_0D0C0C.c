/* ROM 0x0D0C0C: dispatch child A6's entry phase using the parent A0 state at +0x6C.
 * Fixed (stack check): push/pop 0x000D0C18 return address for case 0 (0x0D0C12 jsr via table). */
#include "bb_auto.h"

int Bb_0D0C0C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0C0C moveq; 0x0D0C0E move.b */
    switch (r->d[0]) {                                  /* 0x0D0C12 jsr via table 0x0D0C1C */
    case 0u:                                            /* 0x0D0C84 rts */
        push_long(m, r, 0x000D0C18u);
        r->a[7] += 4u;
        break;
    case 1u:
        push_long(m, r, 0x000D0C18u);
        if (Bb_0D0C86(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0C18u);
        if (Bb_0D0CAC(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0x0D0C18 nop */
    r->a[7] += 4u;                                      /* 0x0D0C1A rts */
    return 0;
}
