/* ROM 0x0C1266: per-frame arm/timer tick of a small object: stamp 0x1919 into
 * +0x18; if bit 1 of the flags byte +2 is set advance the word at +0xA,
 * otherwise clear bit 7 of the state byte (A6). */
#include "bb_auto.h"

int Bb_0C1266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 0x18u, 0x1919u);                    /* 0x0C1266 move.w #$1919, $18(a6) */
    if ((rd8(m, a6 + 2u) & 0x02u) != 0u) {           /* 0x0C126C btst.b #2, $2(a6) ; beq */
        wr16(m, a6 + 0x0Au, (uint16_t)(rd16(m, a6 + 0x0Au) + 1u)); /* 0x0C1274 addq.w #1, $a(a6) */
        r->a[7] += 4u;                               /* 0x0C1278 rts */
        return 0;
    }
    wr8(m, a6, (uint8_t)(rd8(m, a6) & 0x7Fu));       /* 0x0C127A bclr.b #7, (a6) */

    r->a[7] += 4u;                                   /* 0x0C127E rts */
    return 0;
}
