/* ROM 0x02D410: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068, or exit to 0x02C068 if A3+0x5C != 0xE. */
#include "kk_auto.h"

int Kk_02D410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D416u);                                  /* 0x02D410 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02D416 beq.b $2d48a */
        if (rd16(m, r->a[3] + 0x5Cu) != 0x000Eu) {                 /* 0x02D418..0x02D41E cmpi.w #$e,$5c(a3) ; bne.w $2c068 */
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02D422..0x02D43E (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02A96A -> 0x000A86 (task yield) */
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);                  /* 0x02D48A..0x02D48E move.w $13bc(a5),d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[2] + 0x011Eu,                                     /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
         rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
    return 0;                                                      /* 0x02D496 bra.w $2c068 (stack untouched) */
}
