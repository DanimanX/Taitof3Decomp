/* ROM 0x08E562: decrement D7; while non-negative, flash A5+0x2FD2 between 0x14F
 * and 0x1A4 based on bit 1 of D7 and re-arm A5-0x3DA to 0x08E562, otherwise set
 * A5+0x2FD2 = 0x1A4, D7 = 0x1D, and advance coroutine pointer to 0x08E57A. */
#include "pb_auto.h"

int Pb_08E562(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E562 dbra d7, $8e546 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr16(m, a5 + 0x2FD2u, 0x014Fu);             /* 0x08E546 move.w #$14f, $2fd2(a5) */
        if ((r->d[7] & 2u) != 0u) {                 /* 0x08E54C..0x08E550 btst.b #$1, d7 ; beq.b $8e558 */
            wr16(m, a5 + 0x2FD2u, 0x01A4u);         /* 0x08E552 move.w #$1a4, $2fd2(a5) */
        }
        wr32(m, a5 - 0x03DAu, 0x0008E562u);         /* 0x08E558 move.l #$8e562, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E560 rts */
        return 0;
    }

    wr16(m, a5 + 0x2FD2u, 0x01A4u);                 /* 0x08E566 move.w #$1a4, $2fd2(a5) */
    r->d[7] = set_word(r->d[7], 0x001Du);           /* 0x08E56C move.w #$1d, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E57Au);             /* 0x08E570 move.l #$8e57a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E578 rts */
    return 0;
}
