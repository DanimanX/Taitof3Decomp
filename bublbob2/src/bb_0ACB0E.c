/* ROM 0x0ACB0E: effect A4 that just plays its animation (0x0431AE) and
 * removes itself (first long cleared) once it ended (bit 7 of +2). */
#include "bb_auto.h"

int Bb_0ACB0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 2u) & 0x80u) {             /* 0x0ACB0E */
        wr32(m, a4, 0u);                       /* 0x0ACB16 */
    } else {
        r->a[7] -= 4u; wr32(m, r->a[7], a4);   /* 0x0ACB1A pea (a4) */
        push_long(m, r, 0x000ACB22u);          /* 0x0ACB1C jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0ACB22 */
    }
    r->a[7] += 4u;                             /* rts */
    return 0;
}
