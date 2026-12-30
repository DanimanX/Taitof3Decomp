/* ROM 0x0ACFB6: update main bubble animation and next-bubble preview sprite for player object A0. */
#include "pb_auto.h"

int Pb_0ACFB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t flags;

    r->a[7] -= 20u;                                     /* 0x0ACFB6 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    flags = rd8(m, a0);                                 /* 0x0ACFBA btst #7,(a0) */
    if ((flags & 0x80u) != 0u) {
        if ((flags & 0x08u) != 0u || (flags & 0x40u) != 0u) { /* 0x0ACFC0..0x0ACFCA */
            push_long(m, r, 0x000ACFD0u);               /* 0x0ACFCC bsr.w $acae8 */
            if (Pb_0ACAE8(m, r) < 0)
                return -1;
        }
    }

    push_long(m, r, 0x000ACFD4u);                       /* 0x0ACFD0 bsr.w $acba2 */
    if (Pb_0ACBA2(m, r) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0ACFD4 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0ACFD8 rts */
    return 0;
}
