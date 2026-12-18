/* ROM 0x032880: check projectile approach via Kk_03277E and exit to 0x030FBC if neither projectile flag is negative. */
#include "kk_auto.h"

int Kk_032880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x00032886u);                                  /* 0x032880 jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x032886 beq.w $3285c */
        if ((int16_t)rd16(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {      /* 0x03285C..0x032864 tst.w ([$2c, a3], $1) ; bmi.b $32872 */
            /* 0x032872 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
            return -1;
        }
        if ((int16_t)rd16(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {     /* 0x032866..0x03286E tst.w ([$30, a3], $1) ; bpl.w $30fbc */
            return 0;                                              /* exits to 0x030FBC (stack untouched) */
        }
        /* 0x032872 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* 0x03288A (no capture reaches it yet, not counted) -> 0x03268C -> 0x000A86 */
    return -1;
}
