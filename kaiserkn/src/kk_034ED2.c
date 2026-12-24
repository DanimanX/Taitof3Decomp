/* ROM 0x034ED2: compute projectile approach threshold via 0x02ADD8 into A2+0x132, check Kk_02ACB4 X delta signed < threshold (0) else -1. */
#include "kk_auto.h"

int Kk_034ED2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00034ED8u);                                  /* 0x034ED2 jsr $2add8.l */
    Kk_02ADD8(m, r);

    wr16(m, a2 + 0x132u, (uint16_t)r->d[0]);                       /* 0x034ED8 move.w d0, $132(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x034EDC move.w #$8, d0 */

    push_long(m, r, 0x00034EE6u);                                  /* 0x034EE0 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a2 + 0x132u)) { /* 0x034EE6..0x034EEA cmp.w $132(a2), d0 ; blt.w $34ef4 */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x034EF4 clr.w d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x034EEE move.w #$ffff, d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    }
    r->a[7] += 4u;                                                 /* 0x034EF2/0x034EF6 rts */
    return 0;
}
