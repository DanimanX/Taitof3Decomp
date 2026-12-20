/* ROM 0x044886: call 0x044A66 (step portrait/stage select entry) and 0x044AF4 (rebuild entry offset tables), then return via 0x044786. */
#include "kk_auto.h"

int Kk_044886(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004488Au);                                  /* 0x044886 jsr $44a66(pc) */
    if (Kk_044A66(m, r) != 0)
        return -1;
    push_long(m, r, 0x0004488Eu);                                  /* 0x04488A jsr $44af4(pc) */
    if (Kk_044AF4(m, r) != 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x04488E bra.w $44786 -> rts */
    return 0;
}
