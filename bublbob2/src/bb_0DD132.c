/* ROM 0x0DD132: descend half a pixel per tick and advance at the target row. */
#include "bb_auto.h"

int Bb_0DD132(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD132 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD138 */
    uint32_t y = rd32(m, a6 + 0xAu) + 0x8000u;
    wr32(m, a6 + 0xAu, y);                           /* 0x0DD13E */
    r->d[0] = rd16(m, a6 + 0x5Au);                   /* 0x0DD146-0x0DD148 */
    if (r->d[0] == y >> 16) {                         /* 0x0DD14C-0x0DD150 */
        wr8(m, a6 + 0x73u, 0u);                     /* 0x0DD152 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DD156 */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) & ~0x80u);  /* 0x0DD15A */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x40u);  /* 0x0DD160 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x40u);  /* 0x0DD166 */
    }
    r->a[7] += 4u;                                   /* 0x0DD16C */
    return 0;
}
