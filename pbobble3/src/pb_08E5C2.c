/* ROM 0x08E5C2: wait D7+1 frames (re-arming A5-0x3DA to 0x08E5C2), then set
 * A5-0x3F6 = 8, D7 = 0, and advance coroutine pointer to 0x08E5DA. */
#include "pb_auto.h"

int Pb_08E5C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E5C2 dbra d7, $8e5b8 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E5C2u);         /* 0x08E5B8 move.l #$8e5c2, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E5C0 rts */
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 0x0008u);                 /* 0x08E5C6 move.w #$8, -$3f6(a5) */
    r->d[7] = set_word(r->d[7], 0x0000u);           /* 0x08E5CC move.w #$0, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E5DAu);             /* 0x08E5D0 move.l #$8e5da, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E5D8 rts */
    return 0;
}
