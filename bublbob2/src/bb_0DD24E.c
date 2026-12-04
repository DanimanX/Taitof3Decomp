/* ROM 0x0DD24E: initialize the action animation and advance the phase. */
#include "bb_auto.h"

int Bb_0DD24E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr32(m, obj + 0x26u, 0x0DC674u);            /* 0x0DD24E */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD256 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DD25C */
    wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD260 */
    r->a[7] += 4u;                             /* 0x0DD264 */
    return 0;
}
