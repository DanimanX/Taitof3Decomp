/* ROM 0x056CDC: wait until the word A5+0x6734 is not 0. One turn of the loop per run: with 0 it ends with r->pc = 0x056CDC. */
#include "kk_auto.h"

int Kk_056CDC(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x6734u) == 0u) {                            /* 0x056CDC tst.w $6734(a5) */
        r->pc = 0x056CDCu;                                             /* 0x056CE0 beq.b $56cdc */
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                          /* 0x056CE2 rts */
    r->a[7] += 4u;
    return 0;
}
