/* ROM 0x00F010: discard the Line-A argument and advance the round timer
 * when the operation returned a nonnegative status in D0. */
#include "bb_auto.h"

int Bb_00F010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t timer = r->a[5] + 0x1E4u;

    r->a[7] += 2u;                             /* 0x00F010 addq.l */
    if ((r->d[0] & 0x80000000u) == 0u)         /* 0x00F012-0x00F014 tst.l; bmi */
        wr16(m, timer, (uint16_t)(rd16(m, timer) + 1u)); /* 0x00F016 addq.w */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;      /* 0x00F01A rts */
    r->a[7] += 4u;
    return 0;
}
