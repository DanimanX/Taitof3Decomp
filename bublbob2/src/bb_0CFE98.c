/* ROM 0x0CFE98: dispatch the boss part's position update by the parent state. */
#include "bb_auto.h"

int Bb_0CFE98(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                       /* 0x0CFE98-0x0CFE9A */
    uint32_t target = rd32(m, 0x000CFEA8u + 4u * r->d[0]);   /* 0x0CFE9E */

    push_long(m, r, 0x000CFEA4u);                            /* 0x0CFE9E jsr */
    switch (target) {
    case 0x000D008Au:
        if (Bb_0D008A(m, r) < 0)
            return -1;
        break;
    case 0x000D00A4u:
        r->a[7] += 4u;                                      /* 0x0D00A4 rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                          /* 0x0CFEA4 nop; 0x0CFEA6 rts */
    return 0;
}
