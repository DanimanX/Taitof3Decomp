/* ROM 0x0D0FB0: dispatch child A6's entry phase using the parent A0 state at +0x6C. */
#include "bb_auto.h"

int Bb_0D0FB0(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0FB0 moveq; 0x0D0FB2 move.b */
    switch (r->d[0]) {                                  /* 0x0D0FB6 jsr via table 0x0D0FC0 */
    case 0u:                                            /* 0x0D1028 rts */
        break;
    case 1u:
        push_long(m, r, 0x000D0FBCu);
        if (Bb_0D102A(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0FBCu);
        if (Bb_0D1050(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0x0D0FBC nop */
    r->a[7] += 4u;                                      /* 0x0D0FBE rts */
    return 0;
}
