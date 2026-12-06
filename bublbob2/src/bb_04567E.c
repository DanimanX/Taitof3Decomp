/* ROM 0x04567E: blink phase 1 text pointer: A0 = *(0x0456C8 + (D2.b == 3 ? 4 : 0)). */
#include "bb_auto.h"

int Bb_04567E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x04567E lea 0x0456C8(pc),a0 ; 0x045682 cmpi.b #3,d2 ; 0x045686 bne.s */
    r->a[0] = rd32(m, 0x000456C8u + ((uint8_t)r->d[2] == 3u ? 4u : 0u));
    r->a[7] += 4u;                              /* 0x045696 rts */
    return 0;
}
