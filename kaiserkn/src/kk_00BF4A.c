/* ROM 0x00BF4A: decrement D6.w by 1 and return. */
#include "kk_auto.h"

int Kk_00BF4A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[6] = set_word(r->d[6], (uint16_t)((r->d[6] & 0xFFFFu) - 1u)); /* 0x00BF4A subq.w #$1,d6 */
    r->a[7] += 4u;                                                 /* 0x00BF4C rts */
    return 0;
}
