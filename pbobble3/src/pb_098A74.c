/* ROM 0x098A74: decrement D7 countdown and re-arm coroutine A5-0x3DA, or reset D7=0x1D and advance to 0x098A86. */
#include "pb_auto.h"

int Pb_098A74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);        /* 0x098A74 dbra d7, $98a6a */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x00098A74u);         /* 0x098A6A move.l #$98a74, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x098A72 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x001Du);           /* 0x098A78 move.w #$1d, d7 */
    wr32(m, a5 - 0x03DAu, 0x00098A86u);             /* 0x098A7C move.l #$98a86, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098A84 rts */
    return 0;
}
