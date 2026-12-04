/* ROM 0x0D9ECA: end phase 2 once the timer expires and restore the normal animation. */
#include "bb_auto.h"

int Bb_0D9ECA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u); /* 0x0D9ECA */

    wr16(m, a6 + 0x6Eu, timer);
    if (timer & 0x8000u) {                     /* 0x0D9ECE */
        wr8(m, a6 + 0x6Du, 0u);               /* 0x0D9ED0 */
        wr16(m, a6 + 0x6Eu, 0u);              /* 0x0D9ED4 */
        wr8(m, a6 + 0x70u, 0u);               /* 0x0D9ED8 */
        wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & ~1u); /* 0x0D9EDC */
        wr32(m, a6 + 0x26u, 0x000D97BCu);     /* 0x0D9EE2 */
        wr32(m, a6 + 0x2Au, 0x000D97BCu);     /* 0x0D9EEA */
        wr16(m, a6 + 0x2Eu, 0u);              /* 0x0D9EF0 */
    }
    r->a[7] += 4u;                             /* 0x0D9EF4 */
    return 0;
}
