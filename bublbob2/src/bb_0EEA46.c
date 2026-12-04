/* ROM 0x0EEA46: text-script op 2: clear the whole 8 KiB character map
 * (0x61C000-0x61DFFF) with 256 movem.l stores of zero (D1-D7 and A1 are
 * cleared first, so every long written is 0), then re-seat the text cursor
 * through 0x0EE84E (A5-0x78A8 = 0x61C000). D0 ends as 0xFFFF. */
#include "bb_auto.h"

int Bb_0EEA46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, d0;

    /* 0x0EEA46 movem.l d1-d7/a1,-(a7) */
    r->a[7] -= 32u;
    for (unsigned i = 0; i < 8u; ++i)
        wr32(m, r->a[7] + 4u * i, (i < 7u) ? r->d[1u + i] : r->a[1]);

    r->d[0] = 0u;                                     /* 0x0EEA4A clr.l d0 */
    r->d[1] = 0u;                                     /* 0x0EEA4C clr.l d1 */
    push_long(m, r, 0x000EEA52u);                     /* 0x0EEA4E bsr.w 0x0EE84E */
    if (Bb_0EE84E(m, r) < 0)
        return -1;
    r->d[0] = 0u;                                     /* 0x0EEA52 clr.l d0 */
    r->d[2] = 0u;                                     /* 0x0EEA54 clr.l d2 */
    r->d[3] = 0u;
    r->d[4] = 0u;
    r->d[5] = 0u;
    r->d[6] = 0u;
    r->d[7] = 0u;
    r->a[1] = 0u;                                     /* 0x0EEA5E suba.l a1,a1 */
    a0 = 0x0061E000u;                                 /* 0x0EEA60 lea.l $61e000 */
    d0 = 0xFFu;                                       /* 0x0EEA66 move.w #$ff,d0 */

    for (;;) {
        a0 -= 32u;                                    /* 0x0EEA6A movem.l d1-d7/a1,-(a0) */
        for (unsigned i = 0; i < 8u; ++i)
            wr32(m, a0 + 4u * i, (i < 7u) ? r->d[1u + i] : r->a[1]);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x0EEA6E dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }

    /* 0x0EEA72 movem.l (a7)+,d1-d7/a1 */
    for (unsigned i = 0; i < 8u; ++i) {
        uint32_t v = rd32(m, r->a[7] + 4u * i);

        if (i < 7u)
            r->d[1u + i] = v;
        else
            r->a[1] = v;
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 36u;                                   /* 0x0EEA76 rts */
    return 0;
}
