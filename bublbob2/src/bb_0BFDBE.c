/* ROM 0x0BFDBE: count down the pause and shorten successive pauses. */
#include "bb_auto.h"

int Bb_0BFDBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x35u)) {                                      /* 0x0BFDBE–0x0BFDC2 */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x2Cu) - 1u);
        wr16(m, a6 + 0x2Cu, timer);                                 /* 0x0BFDC4 */
        if (timer & 0x8000u) {                                      /* 0x0BFDC8 */
            wr8(m, a6 + 0x35u, 0u);                                 /* 0x0BFDCA */
            uint16_t reload = rd16(m, a6 + 0x2Eu);
            wr16(m, a6 + 0x2Cu, reload);                            /* 0x0BFDCE */
            reload = (uint16_t)(reload - 2u);                       /* 0x0BFDD4 */
            if (reload & 0x8000u) {                                 /* 0x0BFDDA */
                wr16(m, a6 + 0x2Eu, 0u);                            /* 0x0BFDE6 */
            } else {
                wr16(m, a6 + 0x2Eu, reload);
                wr32(m, a6 + 0x28u, rd32(m, a6 + 0x28u) + 0x2000u); /* 0x0BFDDC–0x0BFDE4 */
            }
        }
    }
    r->a[7] += 4u;                                                   /* 0x0BFDEA */
    return 0;
}
