/* ROM 0x0A5758: branch on the preceding signed Y comparison to resolve a bounce. */
#include "bb_auto.h"

static int finish_fall(const f3mem_t *m, f3regs_t *r, int greater)
{
    uint32_t a5 = r->a[5], sprite = r->a[2];

    if (greater) {                            /* 0x0A5758 */
        uint8_t bounces = (uint8_t)(rd8(m, sprite + 0x19u) + 1u);
        uint32_t velocity;

        wr8(m, sprite + 0x19u, bounces);      /* 0x0A575C */
        if (bounces == 1u &&                 /* 0x0A5760–0x0A5788: $6F never equals $8B */
            (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
             rd8(m, a5 - 0x326Bu) == 2u)) {
            wr16(m, a5 - 0x32B4u, 0x6Fu);     /* 0x0A578A */
            push_word(m, r, 0x6Fu);           /* 0x0A5790 */
            push_long(m, r, 0x0A579Au);        /* 0x0A5794 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A579A */
        }
        wr16(m, sprite + 0x1Cu, 0x90u);       /* 0x0A579C */
        velocity = rd32(m, sprite + 0x14u);   /* 0x0A57A2 / 0x0A57A6 */
        r->d[0] = velocity >> 2;              /* 0x0A57A8 */
        r->d[1] = velocity - r->d[0];         /* 0x0A57AA */
        if ((int8_t)bounces <= 5) {          /* 0x0A57AC / 0x0A57B2 */
            wr32(m, sprite + 0x14u, r->d[1]); /* 0x0A57B4 */
            wr8(m, sprite + 0x18u, 2u);       /* 0x0A57B8 */
        } else {
            wr8(m, sprite + 0x18u, 0u);       /* 0x0A5808 */
            push_long(m, r, 0x0850E6u);       /* 0x0A580C */
            push_word(m, r, 0x88u);           /* 0x0A5812 */
            push_long(m, r, 0x612114u);       /* 0x0A5816 */
            push_long(m, r, 0x0A5822u);       /* 0x0A581C */
            Bb_01B434_copy(m, r);
            r->a[7] += 10u;                   /* 0x0A5822 / 0x0A5826 */
        }
    }
    r->a[7] += 4u;                             /* 0x0A575A / 0x0A57BE / 0x0A5828 */
    return 0;
}

int Bb_0A5758(const f3mem_t *m, f3regs_t *r)
{
    int greater = (r->sr & 4u) == 0u &&
                  ((r->sr & 8u) != 0u) == ((r->sr & 2u) != 0u); /* 0x0A5758 BGT tests Z, N, V */

    return finish_fall(m, r, greater);
}
