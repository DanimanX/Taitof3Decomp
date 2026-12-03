/* ROM 0x0B87CA: read the next long from the table at 0x0B87F6 indexed by
 * A5+0x6E18: if zero skip the store, if negative return with carry set
 * without advancing the index, otherwise store it at *(A5+0x6E14), advance
 * the pointer by 0xA, increment A5+0x6E18, and clear carry. */
#include "bb_auto.h"

int Bb_0B87CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = rd16(m, a5 + 0x6E18u);        /* 0x0B87CA */
    uint32_t d0 = rd32(m, 0x000B87F6u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0B87CE */

    r->d[0] = d0;
    if (d0 == 0u) {                             /* 0x0B87D4 beq.b 0x0B87E6 */
        wr16(m, a5 + 0x6E18u, (uint16_t)(idx + 1u)); /* 0x0B87E6 */
        r->sr &= ~1u;                           /* 0x0B87EA andi.b #$fe,ccr */
    } else if (d0 & 0x80000000u) {              /* 0x0B87D6 bmi.b 0x0B87F0 */
        r->sr |= 1u;                            /* 0x0B87F0 ori.b #1,ccr */
    } else {
        uint32_t a0 = rd32(m, a5 + 0x6E14u);    /* 0x0B87D8 */

        r->a[0] = a0;
        wr32(m, a0, d0);                        /* 0x0B87DC */
        wr32(m, a5 + 0x6E14u, a0 + 0x0Au);      /* 0x0B87DE */
        wr16(m, a5 + 0x6E18u, (uint16_t)(idx + 1u)); /* 0x0B87E6 */
        r->sr &= ~1u;                           /* 0x0B87EA */
    }
    r->a[7] += 4u;                              /* 0x0B87EE / 0x0B87F4 rts */
    return 0;
}
