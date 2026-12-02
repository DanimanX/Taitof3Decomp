/* ROM 0x01C78C: fill 4096 words of graphics RAM from 0x61C000 with the
 * word argument shifted left nine bits. D0, D1 and A0 are preserved. */
#include "bb_auto.h"

int Bb_01C78C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, sp - 12u, r->d[0]);            /* 0x01C78C */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->a[0]);
    uint32_t addr = 0x0061C000u;           /* 0x01C790 */
    uint16_t count = 0x0FFFu;              /* 0x01C796 */
    uint16_t tile = rd16(m, sp + 4u);      /* 0x01C79A */
    uint16_t fill = (uint16_t)((uint32_t)tile << 9); /* 0x01C79E-0x01C7A0 */

    do {
        wr16(m, addr, fill);               /* 0x01C7A2 */
        addr += 2u;
    } while (count-- != 0u);               /* 0x01C7A4 */

    r->a[7] = sp + 4u;                     /* 0x01C7A8-0x01C7AC */
    return 0;
}
