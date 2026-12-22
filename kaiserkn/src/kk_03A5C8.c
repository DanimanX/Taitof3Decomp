/* ROM 0x03A5C8: AI handlers 0x03A5C8-0x03A5CB (reached by jsr 0x03AFA8), ending in 0x03A5DA */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A5C8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = 2u;                                                      /* 0x03A5C8 moveq #$2, d0 */
    return leave(r, 0x03A5DAu);                                        /* 0x03A5CA bra.b $3a5da */
}
