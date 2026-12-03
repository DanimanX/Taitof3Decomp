/* ROM 0x0CE7F4: when both bits 2 and 3 of A5+0x6F00 are set, clear
 * A5+0x6F00 and advance A6+0x74. */
#include "bb_auto.h"

int Bb_0CE7F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t f = rd8(m, a5 + 0x6F00u);

    if ((f & 0x04u) && (f & 0x08u)) {           /* 0x0CE7F4 btst #2 / 0x0CE7FC btst #3 */
        wr8(m, a5 + 0x6F00u, 0u);               /* 0x0CE804 clr.b $6f00(a5) */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE808 addq.b #$1,$74(a6) */
    }
    r->a[7] += 4u;                              /* 0x0CE80C rts */
    return 0;
}
