/* ROM 0x0B9C52: trigger sound 0x56 (unless muted/paused) and spawn a sparkle
 * at (X = +6(A3), Y = D1, id = 0x134) via 0x0AFC24; on success zero +0x2C(A3)
 * and set +0x12(A3) = +0x12(parent) - 1. */
#include "bb_auto.h"

int Bb_0B9C52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3 = r->a[3];

    if (rd8(m, a5 - 0x7E62u) != 0u ||               /* 0x0B9C52 */
        rd8(m, a5 + 0x21Cu) == 0u ||                /* 0x0B9C58 */
        rd8(m, a5 - 0x326Bu) == 2u) {               /* 0x0B9C5E */
        wr16(m, a5 - 0x32B4u, 0x0056u);             /* 0x0B9C74 */
        push_word(m, r, 0x0056u);                   /* 0x0B9C7A */
        push_long(m, r, 0x000B9C84u);               /* 0x0B9C7E jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                              /* 0x0B9C84 */
    }

    r->a[0] = a3;                                   /* 0x0B9C86 */
    push_word(m, r, 0x0134u);                       /* 0x0B9C88 */
    push_word(m, r, rd16(m, a3 + 6u));              /* 0x0B9C8C */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0B9C90 */
    push_long(m, r, 0x000B9C98u);                   /* 0x0B9C92 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x0B9C98 */

    if (!(r->sr & 1u)) {                            /* 0x0B9C9C bcs */
        wr16(m, r->a[3] + 0x2Cu, 0u);               /* 0x0B9C9E */
        wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, r->a[0] + 0x12u) - 1u)); /* 0x0B9CA2-0x0B9CA8 */
    }
    r->a[7] += 4u;                                  /* 0x0B9CAC rts */
    return 0;
}
