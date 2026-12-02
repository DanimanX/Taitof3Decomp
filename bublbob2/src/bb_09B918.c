/* ROM 0x09B918: reset the palette-slot map and its allocation flags. */
#include "bb_auto.h"

int Bb_09B918(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_long(m, r, r->a[0]);                 /* 0x09B918 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);

    uint32_t slot_map = a5 + 0x23BCu;         /* 0x09B91C */
    for (unsigned i = 0; i < 0x40u; ++i)     /* 0x09B920 / 0x09B928 */
        wr8(m, slot_map + i, 0u);            /* 0x09B924 */

    uint32_t allocation = a5 + 0x22BCu;       /* 0x09B92C */
    for (unsigned i = 0; i < 0x100u; ++i)    /* 0x09B930 / 0x09B938 */
        wr8(m, allocation + i, 0u);          /* 0x09B934 */

    r->d[0] = rd32(m, r->a[7]);              /* 0x09B93C movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                            /* 0x09B940 rts */
    return 0;
}
