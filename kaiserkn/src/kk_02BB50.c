/* ROM 0x02BB50: AI aggressiveness check via Kk_02AE04 (cooldown from 0x02C02A on miss), then Kk_02A770 and exit to 0x02AE64 when A3+0x5C != 2. */
#include "kk_auto.h"

int Kk_02BB50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002BB56u);                                  /* 0x02BB50 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02BB56 beq.w $2c01a */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02C01A..0x02C01E move.w $13bc(a5),d0 ; add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x02C020 move.w $2c02a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002C02Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02C026 bra.w $2ae64 (stack untouched) */
    }

    push_long(m, r, 0x0002BB60u);                                  /* 0x02BB5A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) {                          /* 0x02BB60..0x02BB66 cmpi.w #$2,$5c(a3) ; bne.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    /* 0x02BB6A..0x02BBBA (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02A902 / 0x02AA3C -> 0x000A86 (task yield) */
    return -1;
}
