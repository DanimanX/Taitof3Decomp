/* ROM 0x02D37A: AI aggressiveness check via Kk_02AE04; on miss update A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

int Kk_02D37A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D380u);                                  /* 0x02D37A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02D380 beq.w $2d48a */
        /* 0x02D384..0x02D3D0 (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02A902 / 0x02AA3C -> 0x000A86 (task yield) */
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);                  /* 0x02D48A..0x02D48E move.w $13bc(a5),d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[2] + 0x011Eu,                                     /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
         rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
    return 0;                                                      /* 0x02D496 bra.w $2c068 (stack untouched) */
}
