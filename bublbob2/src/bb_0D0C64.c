/* ROM 0x0D0C64: dispatch child A6's final phase using the parent A0 state at +0x6C.
 * Fix (stack check): the dispatch jsr pushes 0x0D0C70 for every index, also
 * index 3 whose handler is a bare rts (that rts pops it).
 * Fixed (stack compare): the dispatch jsr return 0x0D0C70 was not pushed for index 3 (bare rts); push it for every index and let that rts pop it (SP was 4 low on those pairs)
 */
#include "bb_auto.h"

int Bb_0D0C64(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0C64 moveq; 0x0D0C66 move.b */
    push_long(m, r, 0x000D0C70u);                       /* 0x0D0C6A jsr via table 0x0D0C74 */
    switch (r->d[0]) {                                  /* 0x0D0C6A jsr via table 0x0D0C74 */
    case 0u:
    case 1u:
    case 2u:
        if (Bb_0D0E36(m, r) < 0)
            return -1;
        break;
    case 3u:                                            /* 0x0D0E50 rts */
        r->a[7] += 4u;                                  /* the bare rts pops the jsr return PC */
        break;
    default:
        return -1;
    }
    /* 0x0D0C70 nop */
    r->a[7] += 4u;                                      /* 0x0D0C72 rts */
    return 0;
}
