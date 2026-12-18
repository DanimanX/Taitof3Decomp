/* ROM 0x02FC5E: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02FDA0 and exit to 0x02E88C, or exit to 0x02E88C if A3+0x5C == 0. */
#include "kk_auto.h"

int Kk_02FC5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002FC64u);                                  /* 0x02FC5E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02FC64 beq.w $2fd90 */
        if (rd16(m, r->a[3] + 0x5Cu) == 0u) {                      /* 0x02FC68..0x02FC6C tst.w $5c(a3) ; beq.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        /* 0x02FC70..0x02FC9C (no capture reaches it yet, not counted) -> 0x02A770 / 0x02A8A2 -> 0x000A86 (task yield) */
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);                  /* 0x02FD90..0x02FD94 move.w $13bc(a5),d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[2] + 0x011Eu,                                     /* 0x02FD96 move.w $2fda0(pc,d0.w),$11e(a2) */
         rd16(m, 0x0002FDA0u + (uint32_t)(int32_t)(int16_t)d0w));
    return 0;                                                      /* 0x02FD9C bra.w $2e88c (stack untouched) */
}
