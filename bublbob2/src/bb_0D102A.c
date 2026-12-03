/* ROM 0x0D102A: place object A6 at (-0x20, 0x8E) and initialize animation script 0x000CDEC8. */
#include "bb_auto.h"

int Bb_0D102A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 0x06u, 0xFFE0u);                                /* 0x0D102A */
    wr16(m, a6 + 0x0Au, 0x008Eu);                                /* 0x0D1030 */
    wr32(m, a6 + 0x26u, 0x000CDEC8u);                            /* 0x0D1036 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                    /* 0x0D103E */
    wr16(m, a6 + 0x2Eu, 0u);                                     /* 0x0D1044 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                    /* 0x0D1048 */
    r->a[7] += 4u;                                               /* 0x0D104E rts */
    return 0;
}
