/* ROM 0x044892: decrement the 16-bit counter at A2+4 and return via 0x044786. */
#include "kk_auto.h"

int Kk_044892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[2] + 4u;                  /* 0x044892 subq.w #1,$4(a2) */
    wr16(m, addr, (uint16_t)(rd16(m, addr) - 1u));

    r->a[7] += 4u;                                 /* 0x044896 bra.w $44786 -> rts */
    return 0;
}
