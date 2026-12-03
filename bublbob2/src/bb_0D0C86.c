/* ROM 0x0D0C86: set A6 position to (0xFFE0, 0x48) and start script 0xCDEB4. */
#include "bb_auto.h"

int Bb_0D0C86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 6u, 0xFFE0u);                                 /* 0x0D0C86 */
    wr16(m, a6 + 0x0Au, 0x0048u);                              /* 0x0D0C8C */
    wr32(m, a6 + 0x26u, 0x000CDEB4u);                          /* 0x0D0C92 */
    wr32(m, a6 + 0x2Au, 0x000CDEB4u);                          /* 0x0D0C9A */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0D0CA0 */
    wr32(m, a6 + 0x66u, 0x000CDEB4u);                          /* 0x0D0CA4 */
    r->a[7] += 4u;                                             /* 0x0D0CAA rts */
    return 0;
}
