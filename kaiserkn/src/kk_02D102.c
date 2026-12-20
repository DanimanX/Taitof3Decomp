/* ROM 0x02D102: AI aggressiveness check via Kk_02AE04; on miss, update A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

int Kk_02D102(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D108u);                                  /* 0x02D102 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02D108 beq.w $2d48a */
        /* 0x02D10C..0x02D226 (no capture reaches it yet, not counted) -> 0x02A96A / 0x02AAB8 / 0x02A8A2 / 0x02C3B6 -> 0x000A86 */
        return -1;
    }

    d0w = rd16(m, a5 + 0x13BCu);                                   /* 0x02D48A move.w $13bc(a5),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x02D48E add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[2] + 0x011Eu,                                     /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
         rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
    return 0;                                                      /* 0x02D496 bra.w $2c068 (stack untouched) */
}
