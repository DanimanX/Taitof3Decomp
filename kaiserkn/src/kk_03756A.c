/* ROM 0x03756A: Random choice between returning to guard and trying the close attack. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03756A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03756Eu);                                        /* 0x03756A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x037360u);              /* 0x03756E bmi.w $37360 */
    return leave(r, 0x0374FCu);                                        /* 0x037572 bra.b $374fc */
}
