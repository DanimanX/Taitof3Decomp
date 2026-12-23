/* ROM 0x01EDAA: thunk tail-jumping to Kk_0066DE (advance fighter animation script). */
#include "kk_auto.h"

int Kk_01EDAA(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x0066DEu;
    return Kk_0066DE(m, r);                                        /* 0x01EDAA jmp $66de.w */
}
