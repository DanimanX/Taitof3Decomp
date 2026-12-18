/* ROM 0x02E7AC: roll aggressiveness check via Kk_02AE04 and exit to 0x02E83E on miss; on hit, enter guard/counter task yield via 0x02A8A2/0x02AA3C/0x02A902. */
#include "kk_auto.h"

int Kk_02E7AC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002E7B2u);                                  /* 0x02E7AC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02E7B2 beq.w $2e83e */
        return 0;                                                  /* exits to 0x02E83E (stack untouched) */
    }

    /* 0x02E7B6..0x02E802 (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02AA3C / 0x02A902 -> 0x000A86 (task yield) */
    return -1;
}
