/* ROM 0x0D4856: move the enemy and reverse its rotation at the selected angle (0x00 or 0x80). */
#include "bb_auto.h"

int Bb_0D4856(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    wr32(m, object + 6u, rd32(m, object + 6u) + r->d[6]); /* 0x0D4856 */
    wr32(m, object + 0x0Au, rd32(m, object + 0x0Au) + r->d[7]); /* 0x0D485A */
    uint8_t flags = rd8(m, object + 0x61u);
    const uint8_t target = ((flags & 1u) != 0u) != ((flags & 0x20u) != 0u) ? 0x80u : 0u; /* 0x0D485E-0x0D4872 / 0x0D4884-0x0D4890 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | target;
    if (rd8(m, object + 0x60u) == target)               /* 0x0D4876-0x0D487A / 0x0D4894-0x0D4898 */
        wr8(m, object + 0x61u, (uint8_t)(flags ^ 1u));  /* 0x0D487C-0x0D4882 / 0x0D489A */
    r->a[7] += 4u;                                     /* 0x0D48A0 */
    return 0;
}
