/* ROM 0x018F08: switch object A6 to action 8 via 0x01B308 and advance state
 * pointer (A4) to 0x018F20. */
#include "bb_auto.h"

int Bb_018F08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->a[7] -= 6u;                              /* 0x018F08 pea (a6); 0x018F0A move.w #8,-(a7) */
    wr32(m, r->a[7] + 2u, a6);
    wr16(m, r->a[7], 8u);
    push_long(m, r, 0x00018F14u);               /* 0x018F0E jsr $1b308.l */
    Bb_01B308(m, r);
    r->a[7] += 6u;                              /* 0x018F14 adda.w #6,a7 */
    wr32(m, r->a[4], 0x00018F20u);              /* 0x018F18 move.l #$18f20,(a4) */
    r->a[7] += 4u;                              /* 0x018F1E rts */
    return 0;
}
