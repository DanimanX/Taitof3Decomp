/* ROM 0x000866: UNVERIFIED (in unver_ok.tsv, fn_000866 has 0 pairs; infinite self-loop jmp $866.l used as RAM-test halt target by Pb_000830/Pb_00084A/Pb_00085C): halt forever at 0x000866. */
#include "pb_auto.h"

int Pb_000866(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->pc = 0x00000866u;                            /* 0x000866 jmp $866.l */
    return 0;
}
