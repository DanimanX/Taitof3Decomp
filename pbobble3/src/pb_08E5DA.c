/* ROM 0x08E5DA: decrement D7 wait counter; while non-negative re-arm A5-0x3DA to 0x08E5DA, otherwise advance state A5-0x3F6 to 9 and A5-0x3DA to 0x08E5EE. */
#include "pb_auto.h"

int Pb_08E5DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E5DA dbra d7, $8e5d0 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        /* 0x08E5D0 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x03DAu, 0x0008E5DAu);
        r->a[7] += 4u;                              /* 0x08E5D8 rts */
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 0x0009u);                 /* 0x08E5DE move.w #$9, -$3f6(a5) */
    wr32(m, a5 - 0x03DAu, 0x0008E5EEu);             /* 0x08E5E4 move.l #$8e5ee, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E5EC rts */
    return 0;
}
