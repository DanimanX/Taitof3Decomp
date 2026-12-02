/* ROM 0x0C4610: advance the effect animation, select its movement
 * animation on completion, and clear it when the parent is inactive. */
#include "bb_auto.h"

int Bb_0C4610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7], saved_a0 = r->a[0];

    wr32(m, sp - 8u, r->d[0]);                 /* 0x0C4610 movem.l */
    wr32(m, sp - 4u, saved_a0);
    r->a[7] = sp - 8u;
    if (rd8(m, effect + 2u) & 0x80u) {         /* 0x0C4614-0x0C461A */
        wr32(m, r->a[4], 0x0C4666u);           /* 0x0C461C */
        wr32(m, effect + 0x38u, rd16(m, effect + 0x2Cu) & 0x8000u
             ? 0x0C3158u : 0x0C30D8u);         /* 0x0C4622-0x0C4632 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);      /* 0x0C463A */
        wr16(m, effect + 0x3Cu, 0u);           /* 0x0C4640 */
    }
    r->a[0] = rd32(m, effect + 0x30u);         /* 0x0C4646 */
    if (rd16(m, r->a[0] + 0x3Eu) == 0u)       /* 0x0C464A-0x0C4650 */
        wr32(m, effect, 0u);                   /* 0x0C4652 */
    push_long(m, r, effect);                    /* 0x0C4654 */
    push_long(m, r, 0x0C465Cu);                 /* 0x0C4656 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C465C */
    r->a[0] = saved_a0;                        /* 0x0C4660 movem.l */
    r->a[7] = sp + 4u;                         /* 0x0C4664 rts */
    return 0;
}
