/* ROM 0x0AE450: time a music request and release its effect record. */
#include "bb_auto.h"

int Bb_0AE450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t timer = rd16(m, a4 + 0x26u);              /* 0x0AE450 */
    wr16(m, a4 + 0x26u, (uint16_t)(timer - 1u));
    if (timer == 0u) {                                /* 0x0AE454 */
        if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0AE456–0x0AE462 */
            wr16(m, a5 + 0x20C8u, rd16(m, a4 + 0x2Cu)); /* 0x0AE464 */
            push_long(m, r, 0x0AE470u);                /* 0x0AE46A */
            if (Bb_045B5C(m, r) < 0)
                return -1;
        }
        wr32(m, a4, 0u);                              /* 0x0AE470 */
    }
    r->a[7] += 4u;                                    /* 0x0AE472 */
    return 0;
}
