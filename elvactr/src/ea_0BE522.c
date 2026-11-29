/* ROM 0x0BE522: check value at A4+0x836, call 0xC27E0 if >0, then clear A4+0x62, A4+0x826, A4+0x5A */
#include "ea_auto.h"

int Ea_0BE522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t sp = r->a[7];

    d0 = rd32(m, a4 + 0x836u);          /* 0x0BE522 */
    r->d[0] = d0;

    if ((int32_t)d0 <= 0) goto skip;    /* 0x0BE526 ble.b */

    push_long(m, r, 0x0BE52C);          /* 0x0BE528 bsr.w */
    Ea_0C27E0(m, r);

    wr32(m, a4 + 0x0062u, 0u);          /* 0x0BE52C clr.l */
    wr16(m, a4 + 0x0826u, 0u);          /* 0x0BE530 clr.w */
    wr32(m, a4 + 0x005Au, 0u);          /* 0x0BE534 clr.l */

skip:
    r->a[7] = sp + 4u;                  /* 0x0BE538 rts */
    return 0;
}
