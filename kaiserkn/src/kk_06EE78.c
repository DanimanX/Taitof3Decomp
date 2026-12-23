/* ROM 0x06EE78: clear the pair of words selected by the player table. */
#include "kk_auto.h"

int Kk_06EE78(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x138Au; /* 0x06EE78 */
    r->a[1] = r->a[5] + 0x138Eu; /* 0x06EE7C */
    uint8_t side = rd8(m, 0x0006EE9Au + (int16_t)r->d[0]); /* 0x06EE80 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | side;
    if (side) { /* 0x06EE84..0x06EE86 */
        r->a[0] = r->a[5] + 0x138Cu; /* 0x06EE88 */
        r->a[1] = r->a[5] + 0x1390u; /* 0x06EE8C */
    }
    wr16(m, r->a[0], 0); /* 0x06EE90 */
    wr16(m, r->a[1], 0); /* 0x06EE94 */
    r->a[7] += 4u; /* 0x06EE98 */
    return 0;
}
