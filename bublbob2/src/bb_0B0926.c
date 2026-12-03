/* ROM 0x0B0926: rotate the selected player and save the previous target. */
#include "bb_auto.h"

int Bb_0B0926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint8_t player = rd8(m, base + 0x6D09u);
    wr8(m, base + 0x6D0Au, player);                   /* 0x0B0926 */
    wr32(m, base + 0x6D00u, rd32(m, base + 0x6CFCu)); /* 0x0B092C */
    wr8(m, base + 0x6D09u, player ^ 1u);              /* 0x0B0932 */
    r->d[0] = player;                                /* 0x0B0938 bfextu */
    if (rd8(m, base - 0x3280u + player) != 2u) {       /* 0x0B093E-0x0B0946 */
        player ^= 1u;                                /* 0x0B0948 */
        r->d[0] = player;
        if (rd8(m, base - 0x3280u + player) != 2u) {   /* 0x0B094C-0x0B0954 */
            wr32(m, base + 0x6CFCu, UINT32_MAX);       /* 0x0B0964 */
            r->a[7] += 4u;                           /* 0x0B096C */
            return 0;
        }
        wr8(m, base + 0x6D09u, player);               /* 0x0B0956 */
    }
    wr32(m, base + 0x6CFCu, rd32(m, 0x0B089Cu + 4u * player)); /* 0x0B095A */
    r->a[7] += 4u;                                   /* 0x0B0962 */
    return 0;
}
