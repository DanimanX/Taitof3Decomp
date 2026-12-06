/* ROM 0x0B0D88: clear the four D7-indexed long words at A5+0x6D0C and A5+0x6D1C.
 *
 * Fixed (stack check): the move.l d7,-(a7) save at SP-4 and its pop are now
 * written. */
#include "bb_auto.h"

int Bb_0B0D88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved7 = r->d[7];
    uint16_t d7 = 3u;

    r->a[7] -= 4u;                           /* 0x0B0D88 move.l d7,-(a7) */
    wr32(m, r->a[7], saved7);

    /* 0x0B0D8A move.w #$3,d7 */
    for (;;) {
        uint32_t off = (uint32_t)(int32_t)(int16_t)d7 * 4u; /* 0x0B0D8E / 0x0B0D94 index d7.w*4 */
        wr32(m, a5 + 0x6D0Cu + off, 0u);                   /* 0x0B0D8E clr.l $6d0c(a5,d7.w*4) */
        wr32(m, a5 + 0x6D1Cu + off, 0u);                   /* 0x0B0D94 clr.l $6d1c(a5,d7.w*4) */
        d7--;                                              /* 0x0B0D9A dbra d7,$b0d8e */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = saved7;        /* 0x0B0D9E move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;           /* 0x0B0DA0 rts */
    return 0;
}
