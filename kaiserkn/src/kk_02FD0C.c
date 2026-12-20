/* ROM 0x02FD0C: AI aggression check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C. */
#include "kk_auto.h"

int Kk_02FD0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x0002FD12u);                                  /* 0x02FD0C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FD12 beq.w $2fd90 */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02FD90..0x02FD94 move.w $13bc(a5), d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x11Eu,                                      /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
             rd16(m, 0x0002FDA0u + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02FD9C bra.w $2e88c (stack untouched) */
    }

    /* 0x02FD16..0x02FD8E (no capture reaches it yet, not counted) -> 0x02ED28 / 0x02A8A2 / 0x02A96A / 0x02A902 -> 0x000A86 (task yield) */
    return -1;
}
