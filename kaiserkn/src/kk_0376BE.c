/* ROM 0x0376BE: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x037B5A and exit to 0x0367D6; on hit with D2.w > 0xA0 and A3+0x5C != 5 exit to 0x0367D6 (other paths yield via 0x02A96A/0x02AA3C/0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

int Kk_0376BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)r->d[2];

    push_long(m, r, 0x000376C4u);                                  /* 0x0376BE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0376C4 beq.w $37b4a */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x037B4A..0x037B4E move.w $13bc(a5), d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x037B50 move.w $37b5a(pc, d0.w), $11e(a2) */
             rd16(m, 0x00037B5Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x037B56 bra.w $367d6 (stack untouched) */
    }

    if (d2w > 0x0070u) {                                           /* 0x0376C8..0x0376CC cmpi.w #$70, d2 ; bls.b $376fe */
        if (d2w <= 0x00A0u) {                                      /* 0x0376CE..0x0376D2 cmpi.w #$a0, d2 ; bhi.b $376de */
            /* 0x0376D4 (no capture reaches it yet, not counted) -> 0x02AA3C -> 0x02A8A2 -> 0x000A86 (task yield) */
            return -1;
        }
        if (rd16(m, r->a[3] + 0x5Cu) != 5u) {                      /* 0x0376DE..0x0376E4 cmpi.w #$5, $5c(a3) ; bne.w $367d6 */
            return 0;                                              /* exits to 0x0367D6 (stack untouched) */
        }
        /* 0x0376E8 (no capture reaches it yet, not counted) -> 0x02A96A / 0x02A8A2 -> 0x000A86 (task yield) */
        return -1;
    }

    /* 0x0376FE (no capture reaches it yet, not counted) -> 0x02A96A / 0x02A8A2 / 0x02A770 -> 0x000A86 (task yield) */
    return -1;
}
