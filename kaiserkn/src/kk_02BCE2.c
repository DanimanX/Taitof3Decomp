/* ROM 0x02BCE2: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

int Kk_02BCE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002BCE8u);                                  /* 0x02BCE2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02BCE8 beq.w $2c01a */
        d0w = rd16(m, a5 + 0x13BCu);                               /* 0x02C01A move.w $13bc(a5),d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x02C01E add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x011Eu,                                      /* 0x02C020 move.w $2c02a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002C02Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02C026 bra.w $2ae64 (stack untouched) */
    }

    /* 0x02BCEC..0x02BDA2 (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02A96A / 0x02AAB8 -> 0x000A86 */
    return -1;
}
