/* ROM 0x0D067A: reset object position to (0xD4, 0x100) and script to 0x0CDF18. */
#include "bb_auto.h"

int Bb_0D067A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 6u, 0x00D4u);                                    /* 0x0D067A */
    wr16(m, a6 + 0x0Au, 0x0100u);                                 /* 0x0D0680 */
    wr32(m, a6 + 0x26u, 0x000CDF18u);                             /* 0x0D0686 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                     /* 0x0D068E */
    wr16(m, a6 + 0x2Eu, 0u);                                      /* 0x0D0694 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                     /* 0x0D0698 */
    r->a[7] += 4u;                                                /* 0x0D069E rts */
    return 0;
}
