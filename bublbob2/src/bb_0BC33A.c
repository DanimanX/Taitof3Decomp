/* ROM 0x0BC33A: set the falling enemy's fixed palette and enter mode 4. */
#include "bb_auto.h"

int Bb_0BC33A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x0Eu, 0xAAu);               /* 0x0BC33A */
    wr8(m, a6 + 0x5Eu, 0xAAu);               /* 0x0BC340 */
    push_long(m, r, 0x000BC34Au);            /* 0x0BC346 */
    if (Bb_0BC1DA(m, r) < 0)
        return -1;
    r->a[7] += 4u;                           /* 0x0BC34A */
    return 0;
}
