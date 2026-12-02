/* ROM 0x018F20: when the object A6 finished its animation (bit 7 of +2) it
 * stops falling (bit 6 of +2), clears bit 7 of +1 and restarts script 1
 * (0x01BE54). */
#include "bb_auto.h"

int Bb_018F20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x018F20 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x018F28 */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u)); /* 0x018F2E */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x018F34 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);   /* 0x018F36 */
        push_long(m, r, 0x00018F40u);          /* 0x018F3A jsr 0x01BE54 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x018F40 */
    }
    r->a[7] += 4u;                             /* 0x018F44 rts */
    return 0;
}
