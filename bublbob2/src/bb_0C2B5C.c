/* ROM 0x0C2B5C: periodically enter the attack state when the target is nearby. */
#include "bb_auto.h"

int Bb_0C2B5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) == 3u)                     /* 0x0C2B5C-0x0C2B62 */
        goto out;
    uint16_t timer = rd16(m, enemy + 0x72u) - 1u;         /* 0x0C2B64 */
    wr16(m, enemy + 0x72u, timer);
    if (!(timer & 0x8000u))                              /* 0x0C2B68 */
        goto out;

    timer = rd16(m, enemy + 0x7Au) >> 1;                  /* 0x0C2B6A-0x0C2B6E */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, enemy + 0x72u, timer);                        /* 0x0C2B70 */
    uint32_t target = rd32(m, enemy + 0x7Cu);             /* 0x0C2B74 */
    r->a[0] = target;
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, target + 0xAu); /* 0x0C2B78-0x0C2B7C */
    if (dy & 0x8000u) dy = 0u - dy;                      /* 0x0C2B80-0x0C2B82 */
    r->d[0] = set_word(r->d[0], dy);
    if ((int16_t)dy >= 0x30)                             /* 0x0C2B84-0x0C2B88 */
        goto out;

    uint16_t dx = rd16(m, enemy + 6u) - rd16(m, target + 6u); /* 0x0C2B8A-0x0C2B8E */
    uint16_t distance = dx & 0x8000u ? 0u - dx : dx;       /* 0x0C2B92-0x0C2B94 */
    r->d[0] = set_word(r->d[0], distance);
    if ((int16_t)distance > 0x50)                        /* 0x0C2B96-0x0C2B9A */
        goto out;
    wr8(m, enemy + 0x6Cu, 3u);                           /* 0x0C2B9C */
    wr8(m, enemy + 0x6Du, 0u);                           /* 0x0C2BA2 */
    r->d[0] = set_word(r->d[0], dx);                      /* 0x0C2BA6-0x0C2BAA */
    wr8(m, enemy + 0x66u, dx >> 15);                     /* 0x0C2BAE-0x0C2BB8 */

out:
    r->a[7] += 4u;                                       /* 0x0C2BBC */
    return 0;
}
