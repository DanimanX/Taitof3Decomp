/* ROM 0x0C0D98: restart the animation script and advance the enemy state */
#include "bb_auto.h"

int Bb_0C0D98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 2u) & 0x80u) {                /* 0x0C0D98-0x0C0D9E */
        wr32(m, enemy + 0x26u, 0x0C08B0u);           /* 0x0C0DA0 */
        wr32(m, enemy + 0x2Au, 0x0C08B0u);           /* 0x0C0DA8 */
        wr16(m, enemy + 0x2Eu, 0);                    /* 0x0C0DB0 */
        wr8(m, enemy + 0x6Bu, rd8(m, enemy + 0x6Bu) + 1u); /* 0x0C0DB4 */
    }
    r->a[7] += 4u;                                   /* 0x0C0DB8 */
    return 0;
}
