/* ROM 0x00190E: set bit 13 (0x2000) on four layer control words at 0x62B1FE..0x62B7FE. */
#include "pb_auto.h"

int Pb_00190E(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t addrs[4] = {
        0x0062B1FEu, 0x0062B3FEu, 0x0062B5FEu, 0x0062B7FEu
    };
    uint16_t d0w = (uint16_t)r->d[0];
    int i;

    push_long(m, r, r->a[0]);                       /* 0x00190E movem.l a0, -(a7) */
    for (i = 0; i < 4; i++) {                       /* 0x001912..0x001948 */
        r->a[0] = addrs[i];
        d0w = (uint16_t)(rd16(m, r->a[0]) | 0x2000u);
        wr16(m, r->a[0], d0w);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, r->a[7]);                     /* 0x00194A movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x00194E rts */
    return 0;
}
