/* ROM 0x003936: set bits 2 and 3 of -$5D87(A5) (0x402279) if *(uint16_t*)A2 < 9, else clear them. */
#include "gl_auto.h"

int Gl_003936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;          /* 0x402279 */

    if (rd16(m, r->a[2]) < 9u) {                /* 0x003936 cmpi.w #$9, (a2) ; 0x00393A bcs.b $394a */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x04u)); /* 0x00394A bset.b #$2, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x08u)); /* 0x003950 bset.b #$3, -$5d87(a5) */
    } else {
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x04u)); /* 0x00393C bclr.b #$2, -$5d87(a5) */
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x08u)); /* 0x003942 bclr.b #$3, -$5d87(a5) */
    }

    r->a[7] += 4u;                              /* 0x003948 / 0x003956 rts */
    return 0;
}
