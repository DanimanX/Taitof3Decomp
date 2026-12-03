/* ROM 0x0A57C0: move the ending sprite vertically, scroll while it is
 * below the threshold, and switch its motion state as velocity runs out. */
#include "bb_auto.h"

int Bb_0A57C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t velocity = rd32(m, a2 + 0x14u);                  /* 0x0A57C0 */

    r->d[0] = velocity;
    wr32(m, a2 + 0x0Au, rd32(m, a2 + 0x0Au) - velocity);      /* 0x0A57C4 */
    if ((int16_t)rd16(m, a2 + 0x0Au) > 0x30 &&               /* 0x0A57C8-0x0A57CE */
        (rd8(m, a5 + 0x698Cu) & 4u) == 0u) {                /* 0x0A57D0-0x0A57D6 */
        wr32(m, a5 - 0x7D6Cu, rd32(m, a5 - 0x7D6Cu) + velocity); /* 0x0A57D8 */
        wr32(m, a5 - 0x7D64u, rd32(m, a5 - 0x7D64u) + velocity); /* 0x0A57DC */
        if ((int16_t)rd16(m, a5 - 0x7D6Cu) >= -0x60)         /* 0x0A57E0-0x0A57E6 */
            wr8(m, a5 + 0x698Cu, rd8(m, a5 + 0x698Cu) | 4u); /* 0x0A57E8 */
    }
    wr32(m, a2 + 0x14u, rd32(m, a2 + 0x14u) - 0x8000u);      /* 0x0A57EE */
    if (rd16(m, a2 + 0x14u) == 0u)                           /* 0x0A57F6-0x0A57FC */
        wr8(m, a2 + 0x18u, 1u);                             /* 0x0A5800 */
    r->a[7] += 4u;                                          /* 0x0A57FE / 0x0A5806 */
    return 0;
}
