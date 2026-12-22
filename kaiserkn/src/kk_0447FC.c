/* ROM 0x0447FC: viewer handler: advance the frame index A2+0x16C (up to the last one, A2+0x16E) and reload A2+0x16A via 0x0448EE. */
#include "kk_auto.h"

int Kk_0447FC(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x16Cu));             /* 0x0447FC move.w $16c(a2),d1 */
    if ((uint16_t)r->d[1] == rd16(m, r->a[2] + 0x16Eu))                 /* 0x044800 cmp.w $16e(a2),d1; 0x044804 beq $448ee */
        return Kk_0448EE(m, r);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u));    /* 0x044808 addq.w #1,d1 */
    return Kk_0448EE(m, r);                                             /* 0x04480A bra $448ee */
}
