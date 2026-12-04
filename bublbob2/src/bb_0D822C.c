/* ROM 0x0D822C: reset the enemy's animation and attack substate once
 * object flag +2 bit 7 is set. */
#include "bb_auto.h"

int Bb_0D822C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 2u) & 0x80u) {               /* 0x0D822C-0x0D8232 */
        wr32(m, enemy + 0x26u, 0x000D7B3Cu);        /* 0x0D8234 */
        wr32(m, enemy + 0x2Au, 0x000D7B3Cu);        /* 0x0D823C */
        wr16(m, enemy + 0x2Eu, 0u);                 /* 0x0D8242 */
        wr8(m, enemy + 0x6Du, 2u);                  /* 0x0D8246 */
        wr8(m, enemy + 0x6Eu, 0u);                  /* 0x0D824C */
    }
    r->a[7] += 4u;                                 /* 0x0D8250 */
    return 0;
}
