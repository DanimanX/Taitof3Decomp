/* ROM 0x03277E: compute projectile approach threshold via 0x02ADD8 into A2+0x132, check Kk_02ACB4 X delta unsigned < threshold (0) else -1. */
#include "kk_auto.h"

int Kk_03277E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00032784u);                                  /* 0x03277E jsr $2add8.l */
    Kk_02ADD8(m, r);

    wr16(m, a2 + 0x132u, (uint16_t)r->d[0]);                       /* 0x032784 move.w d0, $132(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x032788 move.w #$8, d0 */

    push_long(m, r, 0x00032792u);                                  /* 0x03278C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] < rd16(m, a2 + 0x132u)) {                /* 0x032792..0x032796 cmp.w $132(a2), d0 ; bcs.w $327a0 */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x0327A0 clr.w d0 */
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x03279A move.w #$ffff, d0 */
    }
    r->a[7] += 4u;                                                 /* 0x03279E/0x0327A2 rts */
    return 0;
}
