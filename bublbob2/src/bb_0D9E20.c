/* ROM 0x0D9E20: reload the animation for the current dash phase when requested. */
#include "bb_auto.h"

int Bb_0D9E20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t flags = rd8(m, a6 + 0x71u);

    if (flags & 1u) {                          /* 0x0D9E20-0x0D9E26 */
        r->d[0] = rd8(m, a6 + 0x70u);        /* 0x0D9E28-0x0D9E2A */
        uint32_t animation = rd32(m, 0x000D9F42u + 4u * r->d[0]); /* 0x0D9E2E */
        wr32(m, a6 + 0x26u, animation);
        wr32(m, a6 + 0x2Au, animation);       /* 0x0D9E38 */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9E3E */
        wr8(m, a6 + 0x71u, flags & ~1u);      /* 0x0D9E42 */
    }
    r->a[7] += 4u;                             /* 0x0D9E48 */
    return 0;
}
