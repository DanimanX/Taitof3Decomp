/* ROM 0x08E5AA: wait D7+1 frames (re-arming A5-0x3DA to 0x08E5AA), then set
 * A5-0x3F6 = 7, D7 = 0xE, and advance coroutine pointer to 0x08E5C2. */
#include "pb_auto.h"

int Pb_08E5AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E5AA dbra d7, $8e5a0 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E5AAu);         /* 0x08E5A0 move.l #$8e5aa, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E5A8 rts */
        return 0;
    }

    /* 0x08E5AE..0x08E5C0 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x03F6u, 0x0007u);
    r->d[7] = set_word(r->d[7], 0x000Eu);
    wr32(m, a5 - 0x03DAu, 0x0008E5C2u);
    r->a[7] += 4u;
    return 0;
}
