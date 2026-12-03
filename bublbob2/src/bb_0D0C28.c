/* ROM 0x0D0C28: dispatch child A6's attached phase using the parent A0 state at +0x6C. */
#include "bb_auto.h"

int Bb_0D0C28(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0C28 moveq; 0x0D0C2A move.b */
    switch (r->d[0]) {                                  /* 0x0D0C2E jsr via table 0x0D0C38 */
    case 0u:
        push_long(m, r, 0x000D0C34u);
        if (Bb_0D0D0E(m, r) < 0)
            return -1;
        break;
    case 1u:
        push_long(m, r, 0x000D0C34u);
        if (Bb_0D0D4A(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0C34u);
        if (Bb_0D0D64(m, r) < 0)
            return -1;
        break;
    case 3u:
        push_long(m, r, 0x000D0C34u);
        if (Bb_0D0D7E(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0x0D0C34 nop */
    r->a[7] += 4u;                                      /* 0x0D0C36 rts */
    return 0;
}
