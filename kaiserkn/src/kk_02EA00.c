/* ROM 0x02EA00: AI range-approach check via Kk_02AC20 (0x003C00E0) and aggressiveness check via Kk_02AE04, exiting to 0x02E88C. */
#include "kk_auto.h"

int Kk_02EA00(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x003C00E0u;                                         /* 0x02EA00..0x02EA06 move.w #$3c,d0 ; swap d0 ; move.w #$e0,d0 */
    push_long(m, r, 0x0002EA10u);                                  /* 0x02EA0A jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02EA10 beq.w $2e88c */
        /* 0x02EA10 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002EA1Au);                                  /* 0x02EA14 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02EA1A beq.w $2e88c */
        return 0;                                                  /* exits to 0x02E88C (stack untouched) */
    }

    /* 0x02EA1E jsr $2ec32(pc) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
