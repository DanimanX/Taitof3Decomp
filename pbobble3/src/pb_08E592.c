/* ROM 0x08E592: wait D7+1 frames (re-arming A5-0x3DA to 0x08E592), then set
 * A5-0x3F6 = 6, D7 = 0x3B, and advance coroutine pointer to 0x08E5AA. */
#include "pb_auto.h"

int Pb_08E592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E592 dbra d7, $8e588 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E592u);         /* 0x08E588 move.l #$8e592, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E590 rts */
        return 0;
    }

    /* 0x08E596..0x08E5A8 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x03F6u, 0x0006u);
    r->d[7] = set_word(r->d[7], 0x003Bu);
    wr32(m, a5 - 0x03DAu, 0x0008E5AAu);
    r->a[7] += 4u;
    return 0;
}
