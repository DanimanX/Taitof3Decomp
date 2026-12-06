/* ROM 0x0ED7B6: clear timed callback slots whose tag differs from D0.B.
 * Fixed: added the movem.l d7/a0,-(a7) save (D7 at the lower address) and
 * its restore before the rts. */
#include "bb_auto.h"

int Bb_0ED7B6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0ED7B6 / 0x0ED7D2: D7 and A0 are preserved. */
    uint32_t slot = r->a[5] - 0x795Cu;         /* 0x0ED7BA */
    uint8_t tag = (uint8_t)r->d[0];
    uint32_t entry_sp = r->a[7];

    r->a[7] -= 8u;                             /* 0x0ED7B6 movem.l d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);            /* D7 at the lower address */
    wr32(m, r->a[7] + 4u, r->a[0]);

    for (unsigned i = 0; i < 8u; ++i) {      /* 0x0ED7BE / 0x0ED7CE */
        if (rd8(m, slot + 1u) != tag) {      /* 0x0ED7C0 / 0x0ED7C4 */
            wr8(m, slot, 0u);               /* 0x0ED7C6 */
            wr8(m, slot + 1u, 0u);          /* 0x0ED7C8 */
        }
        slot += 8u;                        /* 0x0ED7CC */
    }
    r->d[7] = rd32(m, r->a[7] + 0u);       /* 0x0ED7D2 movem.l (a7)+,d7/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = entry_sp + 4u;              /* 0x0ED7D6 rts */
    return 0;
}
