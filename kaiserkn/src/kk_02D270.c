/* ROM 0x02D270: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068, or exit if A3+0x5C==0 && D4.w>0x44. */
#include "kk_auto.h"

int Kk_02D270(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D276u);                                  /* 0x02D270 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02D276 beq.w $2d48a */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02D48A..0x02D48E move.w $13bc(a5),d0 ; add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02D496 bra.w $2c068 (stack untouched) */
    }

    if (rd16(m, r->a[3] + 0x5Cu) != 0u) {                          /* 0x02D27A..0x02D27E tst.w $5c(a3) ; beq.w $2d2ae */
        /* 0x02D282..0x02D2AA (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[4] > 0x0044) {                     /* 0x02D2AE..0x02D2B2 cmpi.w #$44,d4 ; bgt.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    /* 0x02D2B6..0x02D2D2 (no capture reaches it yet, not counted) -> 0x02A902 -> 0x000A86 */
    return -1;
}
