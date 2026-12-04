/* ROM 0x0DCF72: fall with acceleration until landing or passing the lower edge. */
#include "bb_auto.h"

int Bb_0DCF72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if ((int16_t)rd16(m, a6 + 0xAu) > 0xD8 || (rd8(m, a6 + 2u) & 2u)) { /* 0x0DCF72-0x0DCF80 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCF82 */
        wr32(m, a6 + 0x26u, 0x0DC5E4u);             /* 0x0DCF86 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DCF8E */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DCF94 */
        wr8(m, a6 + 0xEu, 0xAAu);                   /* 0x0DCF98 */
        wr16(m, a6 + 0x68u, 0x10u);                 /* 0x0DCF9E */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);   /* 0x0DCFA4-0x0DCFAA */
    } else {
        uint32_t velocity = rd32(m, a6 + 0x6Cu) + 0x800u;
        wr32(m, a6 + 0x6Cu, velocity);               /* 0x0DCFAC */
        r->d[0] = velocity;                          /* 0x0DCFB4 */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + velocity); /* 0x0DCFB8 */
    }
    r->a[7] += 4u;                                   /* 0x0DCFBC */
    return 0;
}
