/* ROM 0x0027E2: check whether a player can start / coin credits are available,
 * returning D0.b = 0xFF (ready/free) or remaining coins needed or 0. */
#include "pb_auto.h"

int Pb_0027E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd16(m, a5 - 0x240Eu) != 0u) {          /* 0x0027E2 tst.w -$240e(a5) */
        if (rd16(m, a5 - 0x2420u) != 0u) {      /* 0x0027E8 tst.w -$2420(a5) */
            r->d[0] = 0u;                       /* 0x002800 moveq #0,d0 */
            r->a[7] = sp + 4u;                  /* 0x00280A rts */
            return 0;
        }
        uint16_t d0 = rd16(m, a5 - 0x241Eu);    /* 0x0027EE move.w -$241e(a5),d0 */
        if (d0 != 0u) {                         /* 0x0027F2 bne $27f8 */
            d0 = (uint16_t)(0u - d0);           /* 0x0027F8 neg.w d0 */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x240Cu)); /* 0x0027FA add.w -$240c(a5),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->a[7] = sp + 4u;                  /* 0x00280A rts */
            return 0;
        }
        r->d[0] = 0xFFFFFFFFu;                  /* 0x0027F4 moveq #$ff,d0 */
    }
    /* 0x002804 tst.w -$2420(a5); seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((rd16(m, a5 - 0x2420u) == 0u) ? 0xFFu : 0x00u);
    r->a[7] = sp + 4u;                          /* 0x00280A rts */
    return 0;
}
