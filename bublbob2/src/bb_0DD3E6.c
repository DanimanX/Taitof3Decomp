/* ROM 0x0DD3E6: initialize the orbit heading, animation, and timer. */
#include "bb_auto.h"

int Bb_0DD3E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x62u, 0u);                  /* 0x0DD3E6 */
    wr8(m, r->a[5] + 0x6F3Cu, 1u);            /* 0x0DD3EA */
    if (rd8(m, obj) & 2u) {                    /* 0x0DD3F0-0x0DD3F4 */
        wr8(m, obj + 0x62u, 0x80u);            /* 0x0DD3F6 */
        wr8(m, r->a[5] + 0x6F3Cu, 0u);        /* 0x0DD3FC */
    }
    wr32(m, obj + 0x26u, 0x0DC674u);           /* 0x0DD400 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD408 */
    wr16(m, obj + 0x2Eu, 0u);                 /* 0x0DD40E */
    wr16(m, obj + 0x64u, rd16(m, obj + 0x78u)); /* 0x0DD412 */
    wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD418 */
    r->a[7] += 4u;                             /* 0x0DD41C */
    return 0;
}
