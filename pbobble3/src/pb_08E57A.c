/* ROM 0x08E57A: wait D7+1 frames (re-arming A5-0x3DA to 0x08E57A), then set
 * A5-0x3F6 = 5, D7 = 0x2C, and advance coroutine pointer to 0x08E592. */
#include "pb_auto.h"

int Pb_08E57A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E57A dbra d7, $8e570 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E57Au);         /* 0x08E570 move.l #$8e57a, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E578 rts */
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 0x0005u);                 /* 0x08E57E move.w #$5, -$3f6(a5) */
    r->d[7] = set_word(r->d[7], 0x002Cu);           /* 0x08E584 move.w #$2c, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E592u);             /* 0x08E588 move.l #$8e592, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E590 rts */
    return 0;
}
