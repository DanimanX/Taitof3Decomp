/* ROM 0x090782: advance stage table cursor A5+0x2FF2 and tail-jump to 0x090600. */
#include "pb_auto.h"

/* ROM 0x090600: load scene descriptor *(A5+0x2FF2)->(0), start palette fade-in via Pb_090132, and arm state 0x090614. */
static int sub_090600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->a[4] = rd32(m, a5 + 0x2FF2u);            /* 0x090600 movea.l $2ff2(a5), a4 */
    r->a[4] = rd32(m, r->a[4]);                 /* 0x090604 movea.l (a4), a4 */

    push_long(m, r, 0x0009060Au);               /* 0x090606 bsr.w $90132 */
    if ((rc = Pb_090132(m, r)) < 0) return rc;

    wr32(m, a5 + 0x2FEEu, 0x00090614u);         /* 0x09060A move.l #$90614, $2fee(a5) */
    r->a[7] += 4u;                              /* 0x090612 rts */
    return 0;
}

int Pb_090782(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x2FF2u, rd32(m, a5 + 0x2FF2u) + 4u); /* 0x090782 addq.l #$4, $2ff2(a5) */
    return sub_090600(m, r);                    /* 0x090786 bra.w $90600 */
}
