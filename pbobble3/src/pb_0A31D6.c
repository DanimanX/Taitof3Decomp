/* ROM 0x0A31D6: select mode name string pointer in A1 from 0x41F76C and 0x41F76E. */
#include "pb_auto.h"

int Pb_0A31D6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);              /* 0x0A31D6..0x0A31DE */

    if (mode == 1u) {
        if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0A31E0..0x0A31E8 */
            /* 0x0A31EA (no capture reaches it yet, not counted) */
            r->a[1] = 0x000A322Eu;                      /* 0x0A31EA lea.l $a322e.l, a1 */
        } else {
            r->a[1] = 0x000A3226u;                      /* 0x0A31F2 lea.l $a3226.l, a1 */
        }
    } else if (mode == 2u) {                            /* 0x0A31FA..0x0A3202 */
        /* 0x0A3204 (no capture reaches it yet, not counted) */
        r->a[1] = 0x000A323Eu;                          /* 0x0A3204 lea.l $a323e.l, a1 */
    } else if (mode == 3u) {                            /* 0x0A320C..0x0A3214 */
        /* 0x0A3216 (no capture reaches it yet, not counted) */
        r->a[1] = 0x000A3236u;                          /* 0x0A3216 lea.l $a3236.l, a1 */
    } else {
        /* 0x0A321E (no capture reaches it yet, not counted) */
        r->a[1] = 0x000A3242u;                          /* 0x0A321E lea.l $a3242.l, a1 */
    }

    r->a[7] += 4u;                                      /* 0x0A3224 rts */
    return 0;
}
