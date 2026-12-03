/* ROM 0x0B5498: initialize the six default high-score entries. */
#include "bb_auto.h"

int Bb_0B5498(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    unsigned region = rd16(m, 0x0FFFFEu) & 3u;            /* 0x0B5498-0x0B549E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | region;
    wr16(m, a5 + 0x6DBCu, rd16(m, 0x0B552Cu + region * 2u)); /* 0x0B54A2 */

    for (int i = 5; i >= 0; --i) {                        /* 0x0B54AA, 0x0B54F6 */
        uint32_t word = (unsigned)i * 2u;
        uint32_t lng = (unsigned)i * 4u;
        uint32_t name = (unsigned)i * 8u;

        wr32(m, a5 + 0x6D6Cu + lng, rd32(m, 0x0B550Cu + lng)); /* 0x0B54AE */
        r->a[1] = rd32(m, 0x0B54FCu + region * 4u);       /* 0x0B54B8 */
        wr32(m, a5 + 0x6DCCu + name, rd32(m, r->a[1] + name)); /* 0x0B54BE */
        wr32(m, a5 + 0x6DD0u + name, rd32(m, r->a[1] + name + 4u)); /* 0x0B54C6 */
        wr16(m, a5 + 0x6D8Cu + word, rd16(m, 0x0B5534u + word)); /* 0x0B54CE */
        wr16(m, a5 + 0x6D98u + word, rd16(m, 0x0B5544u + word)); /* 0x0B54D8 */
        wr8(m, a5 + 0x6DFCu + i, rd8(m, 0x0B5554u + i));  /* 0x0B54E2 */
        wr16(m, a5 + 0x6DA4u + word, 0u);                 /* 0x0B54EA */
        wr8(m, a5 + 0x6E08u + i, 0u);                    /* 0x0B54F0 */
    }
    r->d[0] |= 0xFFFFu;                                   /* 0x0B54F6 */
    r->a[7] += 4u;                                        /* 0x0B54FA */
    return 0;
}
