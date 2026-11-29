/* ROM 0x0CD6BE: reset the effect record at A1 (+0x22 word, +0x28/+0x30/+0x38/
 * +0x40 longs, +0x7C word) and arm it with +0x4A = -2, +0x0A = -1, +0x06 = 0x80. */
#include "ea_auto.h"

int Ea_0CD6BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t sp = r->a[7];

    wr16(m, a1 + 0x0022u, 0x0000u);      /* 0x0CD6BE */
    wr32(m, a1 + 0x0028u, 0u);           /* 0x0CD6C2 */
    wr32(m, a1 + 0x0038u, 0u);           /* 0x0CD6C6 */
    wr32(m, a1 + 0x0030u, 0u);           /* 0x0CD6CA */
    wr32(m, a1 + 0x0040u, 0u);           /* 0x0CD6CE */
    wr16(m, a1 + 0x007Cu, 0x0000u);      /* 0x0CD6D2 */
    wr16(m, a1 + 0x004Au, 0xFFFEu);      /* 0x0CD6D6 */ /* 0xFFFE = -2 */
    wr16(m, a1 + 0x000Au, 0xFFFFu);      /* 0x0CD6DC */
    wr16(m, a1 + 0x0006u, 0x0080u);      /* 0x0CD6E2 */

    r->a[7] = sp + 4u;                   /* 0x0CD6E8 rts */
    return 0;
}
