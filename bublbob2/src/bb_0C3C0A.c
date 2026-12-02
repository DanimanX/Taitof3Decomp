/* ROM 0x0C3C0A: move the effect toward its parent and retire it on arrival. */
#include "bb_auto.h"

int Bb_0C3C0A(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x101u); /* 0x0C3C0A */
    r->a[0] = rd32(m, r->a[6] + 0x30u); /* 0x0C3C0E */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x6u)); /* 0x0C3C12 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - rd16(m, r->a[6] + 0x6u)); /* 0x0C3C16 */
    if ((int16_t)r->d[0] >= 0) /* 0x0C3C1A */
        goto check_distance;
    r->d[0] = set_word(r->d[0], 0u - (uint16_t)r->d[0]); /* 0x0C3C1C */

check_distance:
    if ((int16_t)r->d[0] > (int16_t)0x5u) /* 0x0C3C1E-0x0C3C22 */
        goto advance;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C3C24 */
    wr8(m, r->a[6], rd8(m, r->a[6]) & ~ 0x80u); /* 0x0C3C2A */
    goto check_parent; /* 0x0C3C2E */

advance:
    r->d[0] = rd32(m, r->a[6] + 0x2Cu); /* 0x0C3C30 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[6] + 0x6u) + r->d[0]); /* 0x0C3C34 */
    push_long(m, r, r->a[6]); /* 0x0C3C38 */
    push_long(m, r, 0x0C3C40u); /* 0x0C3C3A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C3C40 */

check_parent:
    r->a[0] = rd32(m, r->a[6] + 0x30u); /* 0x0C3C44 */
    if (rd16(m, r->a[0] + 0x3Eu) != 0x0u) /* 0x0C3C48-0x0C3C4E */
        goto out;
    wr32(m, r->a[6], 0u); /* 0x0C3C50 */

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C3C52 */
    r->a[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C3C52 */
    r->a[7] += 8u; /* 0x0C3C52 */
    r->a[7] += 4u; /* 0x0C3C56 */
    return 0;
}
