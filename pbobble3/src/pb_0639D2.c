/* ROM 0x0639D2: clear object pool 0x403094..0x406A93 (0xE80 longs) and A5-0x60F0..-0x60E2 state fields. */
#include "pb_auto.h"

int Pb_0639D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00403094u;                      /* 0x0639DA lea.l $403094.l, a0 */
    uint16_t d0 = 0x0E7Fu;                          /* 0x0639E0 move.w #$e7f, d0 */

    wr16(m, a5 - 0x60F0u, 0u);                      /* 0x0639D2 clr.w -$60f0(a5) */
    wr32(m, a5 - 0x60EEu, 0u);                      /* 0x0639D6 clr.l -$60ee(a5) */

    do {                                            /* 0x0639E4..0x0639E8 moveq #0, d1 ; move.l d1, (a0)+ ; dbra d0, $639e6 */
        wr32(m, a0, 0u);
        a0 += 4u;
    } while ((d0 = (uint16_t)(d0 - 1u)) != 0xFFFFu);

    wr32(m, a5 - 0x60E6u, 0u);                      /* 0x0639EC clr.l -$60e6(a5) */
    wr32(m, a5 - 0x60E2u, 0u);                      /* 0x0639F0 clr.l -$60e2(a5) */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = 0u;
    r->a[7] += 4u;                                  /* 0x0639F4 rts */
    return 0;
}
