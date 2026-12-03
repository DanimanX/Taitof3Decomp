/* ROM 0x0ABE2C: item A4 enters state 0x38: set A5+0x1FB = 1, clear bit 2 of
 * (A4), set bit 7 of +1, and set timer +0x26 = 0x1A4. */
#include "bb_auto.h"

int Bb_0ABE2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr8(m, a5 + 0x01FBu, 1u);                  /* 0x0ABE2C */
    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x0ABE32 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABE36 */
    wr16(m, a4 + 0x26u, 0x01A4u);              /* 0x0ABE3C */
    wr8(m, a4 + 0x24u, 0x38u);                 /* 0x0ABE42 */
    r->a[7] += 4u;                             /* 0x0ABE48 rts */
    return 0;
}
