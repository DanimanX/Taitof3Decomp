/* ROM 0x0C5FB8: advance a projectile and retire it when its animation ends. */
#include "bb_auto.h"

int Bb_0C5FB8(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0xFu); /* 0x0C5FB8 */
    r->d[0] = rd32(m, r->a[6] + 0x2Cu); /* 0x0C5FBC */
    r->d[1] = rd32(m, r->a[6] + 0x28u); /* 0x0C5FC0 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[6] + 0x6u) + r->d[0]); /* 0x0C5FC4 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[6] + 0xAu) + r->d[1]); /* 0x0C5FC8 */
    if ((rd8(m, r->a[6] + 0x2u) & 0x80u) == 0u) /* 0x0C5FCC-0x0C5FD2 */
        goto animate;
    wr32(m, r->a[6], 0u); /* 0x0C5FD4 */

animate:
    push_long(m, r, r->a[6]); /* 0x0C5FD6 */
    push_long(m, r, 0x0C5FDEu); /* 0x0C5FD8 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5FDE */
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5FE2 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5FE2 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5FE2 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5FE2 */
    r->a[7] += 16u; /* 0x0C5FE2 */
    r->a[7] += 4u; /* 0x0C5FE6 */
    return 0;
}
