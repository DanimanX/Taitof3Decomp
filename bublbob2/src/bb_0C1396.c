/* ROM 0x0C1396: advance object Y by 1.0 until bit 1 of +2 is set, then switch handler A4 to 0x0C13B0. */
#include "bb_auto.h"

int Bb_0C1396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 2u) {                /* 0x0C1396 btst.b #1,$2(a6) ; 0x0C139C beq */
        wr32(m, r->a[4], 0x000C13B0u);         /* 0x0C139E move.l #$c13b0,(a4) */
    } else {
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x00010000u); /* 0x0C13A6 addi.l #$10000,$a(a6) */
    }
    r->a[7] += 4u;                             /* 0x0C13AE rts */
    return 0;
}
