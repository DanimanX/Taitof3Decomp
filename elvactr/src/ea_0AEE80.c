/* ROM 0x0AEE80: step the A4 object's animation counter A4+0x94 and, while it is
 * below 8, point its script at 0x0AF7A8 (and at 0x4DA6 on the third frame) and
 * reset the A4+0x34 block / A4+0x44 counter. A4+0x94 >= 8 just returns. */
#include "ea_auto.h"

int Ea_0AEE80(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0094u, (uint16_t)(rd16(m, a4 + 0x0094u) + 1u)); /* 0x0AEE80 */
    if ((int16_t)rd16(m, a4 + 0x0094u) >= 8)                 /* 0x0AEE8A bge */
        goto done;
    if (rd16(m, a4 + 0x0094u) == 3u)                         /* 0x0AEE8C/92 */
        wr32(m, a4 + 0x0010u, 0x00004DA6u);                  /* 0x0AEE94 */
    wr32(m, a4 + 0x001Cu, 0x000AF7A8u);                      /* 0x0AEE9C */
    r->a[0] = a4 + 0x0034u;                                  /* 0x0AEEA4 lea.l */
    wr32(m, a4 + 0x0020u, r->a[0]);                          /* 0x0AEEA8 */
    wr16(m, a4 + 0x0044u, 0u);                               /* 0x0AEEAC clr.w */

done:
    r->a[7] += 4u;                                           /* 0x0AEEB0 rts */
    return 0;
}
