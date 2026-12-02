/* ROM 0x0C5BDE: advance a projectile or clear it when its animation ends. */
#include "bb_auto.h"

int Bb_0C5BDE(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x3u); /* 0x0C5BDE */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5BE2 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C5BE8 */
    wr8(m, r->a[6] + 0x3u, rd8(m, r->a[6] + 0x3u) | 0x40u); /* 0x0C5BEE */
    if ((rd8(m, r->a[6] + 0x2u) & 0x80u) == 0u) /* 0x0C5BF4-0x0C5BFA */
        goto advance;
    wr32(m, r->a[6], 0u); /* 0x0C5BFC */
    goto animate; /* 0x0C5BFE */

advance:
    r->d[0] = rd32(m, r->a[6] + 0x2Cu); /* 0x0C5C00 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[6] + 0x6u) + r->d[0]); /* 0x0C5C04 */
    r->d[0] = rd32(m, r->a[6] + 0x28u); /* 0x0C5C08 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[6] + 0xAu) + r->d[0]); /* 0x0C5C0C */

animate:
    push_long(m, r, r->a[6]); /* 0x0C5C10 */
    push_long(m, r, 0x0C5C18u); /* 0x0C5C12 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5C18 */
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5C1C */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5C1C */
    r->a[7] += 8u; /* 0x0C5C1C */
    r->a[7] += 4u; /* 0x0C5C20 */
    return 0;
}
