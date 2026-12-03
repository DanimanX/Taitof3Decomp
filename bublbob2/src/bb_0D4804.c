/* ROM 0x0D4804: move the enemy and reverse its rotation at the selected angle (0x40 or 0xC0). */
#include "bb_auto.h"

int Bb_0D4804(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    wr32(m, object + 6u, rd32(m, object + 6u) + r->d[6]); /* 0x0D4804 */
    wr32(m, object + 0x0Au, rd32(m, object + 0x0Au) + r->d[7]); /* 0x0D4808 */
    uint8_t flags = rd8(m, object + 0x61u);
    flags &= (uint8_t)~0x40u;
    wr8(m, object + 0x61u, flags);                       /* 0x0D480C */
    const uint8_t target = ((flags & 1u) != 0u) != ((flags & 0x08u) != 0u) ? 0xC0u : 0x40u; /* 0x0D4812-0x0D4826 / 0x0D4838-0x0D4844 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | target;
    if (rd8(m, object + 0x60u) == target)               /* 0x0D482A-0x0D482E / 0x0D4848-0x0D484C */
        wr8(m, object + 0x61u, (uint8_t)(flags ^ 1u));  /* 0x0D4830-0x0D4836 / 0x0D484E */
    r->a[7] += 4u;                                     /* 0x0D4854 */
    return 0;
}
