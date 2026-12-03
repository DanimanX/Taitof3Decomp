/* ROM 0x0ACC18: play sound 0x7B (via 0x0F42E6 unless muted), trigger music 0x9C
 * via 0x045B5C when A5+0x21C == 0 or A5-0x326B == 2, switch item sprite to 0x641,
 * and spawn sparkle 0x108 at (X, Y) offset by (-0x10, -0x20) stored in A4+0x28. */
#include "bb_auto.h"

int Bb_0ACC18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {                    /* 0x0ACC18..0x0ACC38 (0x7B != 0x8B) */
        wr16(m, a5 - 0x32B4u, 0x007Bu);                  /* 0x0ACC3A */
        push_word(m, r, 0x007Bu);                        /* 0x0ACC40 */
        push_long(m, r, 0x000ACC4Au);                    /* 0x0ACC44 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0ACC4A */
    }
    if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0ACC4C..0x0ACC58 */
        wr16(m, a5 + 0x20C8u, 0x009Cu);                  /* 0x0ACC5A */
        push_long(m, r, 0x000ACC66u);                    /* 0x0ACC60 jsr 0x045B5C */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 4u, 0x0641u);                           /* 0x0ACC66 */
    wr32(m, a4 + 0x28u, 0u);                             /* 0x0ACC6C */
    push_word(m, r, 0x0108u);                            /* 0x0ACC70 */
    push_word(m, r, rd16(m, a4 + 6u));                   /* 0x0ACC74 */
    push_word(m, r, rd16(m, a4 + 0x0Au));                /* 0x0ACC78 */
    push_long(m, r, 0x000ACC82u);                        /* 0x0ACC7C jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x0ACC82 lea 6(a7),a7 */
    if ((r->sr & 1u) == 0u) {                            /* 0x0ACC86 bcs */
        uint32_t a3 = r->a[3];

        wr16(m, a3 + 0x2Cu, 0u);                         /* 0x0ACC88 */
        wr16(m, a3 + 6u, (uint16_t)(rd16(m, a3 + 6u) - 0x10u)); /* 0x0ACC8C */
        wr16(m, a3 + 0x0Au, (uint16_t)(rd16(m, a3 + 0x0Au) - 0x20u)); /* 0x0ACC92 */
        wr32(m, a4 + 0x28u, a3);                         /* 0x0ACC98 */
    }
    r->a[7] += 4u;                                       /* 0x0ACC9C rts */
    return 0;
}
