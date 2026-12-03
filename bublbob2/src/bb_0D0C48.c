/* ROM 0x0D0C48: dispatch child A6's moving phase using the parent A0 state at +0x6C. */
#include "bb_auto.h"

int Bb_0D0C48(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0C48 moveq; 0x0D0C4A move.b */
    switch (r->d[0]) {                                  /* 0x0D0C4E jsr via table 0x0D0C58 */
    case 0u:
        push_long(m, r, 0x000D0C54u);
        if (Bb_0D0D98(m, r) < 0)
            return -1;
        break;
    case 1u:
        push_long(m, r, 0x000D0C54u);
        if (Bb_0D0DE2(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0C54u);
        if (Bb_0D0E36(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0x0D0C54 nop */
    r->a[7] += 4u;                                      /* 0x0D0C56 rts */
    return 0;
}
