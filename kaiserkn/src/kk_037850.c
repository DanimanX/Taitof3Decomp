/* ROM 0x037850: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x037B5A and exit to 0x0367D6. */
#include "kk_auto.h"

int Kk_037850(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00037856u);                                  /* 0x037850 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x037856 beq.w $37b4a */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x037B4A..0x037B4E move.w $13bc(a5),d0 ; add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x037B50 move.w $37b5a(pc,d0.w),$11e(a2) */
             rd16(m, 0x00037B5Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x037B56 bra.w $367d6 (stack untouched) */
    }

    /* 0x03785A..0x0378BC (no capture reaches it yet, not counted) -> 0x02A770 / 0x02A8A2 / 0x02A96A -> 0x000A86 (task yield) */
    return -1;
}
