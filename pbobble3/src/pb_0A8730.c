/* ROM 0x0A8730: set player anim state +0x56(A1) from counter +0x3C(A1) */
#include "pb_auto.h"

int Pb_0A8730(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t v = rd16(m, a1 + 0x3Cu);               /* 0x0A8730 */

    if (v != 0u) {                                  /* 0x0A8734 */
        if (v < 3u) {                               /* 0x0A8736..0x0A873C */
            wr8(m, a1 + 0x56u, 2u);                 /* 0x0A874E */
        } else if (v < 6u) {                        /* 0x0A873E..0x0A8744 */
            wr8(m, a1 + 0x56u, 3u);                 /* 0x0A8756 */
        } else {
            wr8(m, a1 + 0x56u, 4u);                 /* 0x0A8746 */
        }
    }

    r->a[7] += 4u;                                  /* 0x0A875C rts */
    return 0;
}
