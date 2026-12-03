/* ROM 0x0CE7AC: increment byte A6+0x70; once it reaches >= 0x40 (signed),
 * advance A6+0x74, clear A6+0x64, and clear A5+0x6F00. */
#include "bb_auto.h"

int Bb_0CE7AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t c = (uint8_t)(rd8(m, a6 + 0x70u) + 1u); /* 0x0CE7AC addq.b #$1,$70(a6) */

    wr8(m, a6 + 0x70u, c);
    if ((int8_t)c >= 0x40) {                    /* 0x0CE7B0 cmpi.b #$40,$70(a6) ; blt */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE7B8 addq.b #$1,$74(a6) */
        wr32(m, a6 + 0x64u, 0u);                /* 0x0CE7BC clr.l $64(a6) */
        wr8(m, a5 + 0x6F00u, 0u);               /* 0x0CE7C0 clr.b $6f00(a5) */
    }
    r->a[7] += 4u;                              /* 0x0CE7C4 rts */
    return 0;
}
