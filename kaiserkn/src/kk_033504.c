/* ROM 0x033504: if D7 bits 16..17 are set, roll Kk_02AE04 and exit to 0x030FBC on miss; otherwise check range/state via Kk_02AC20 and Kk_0334D6. */
#include "kk_auto.h"

int Kk_033504(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d7 = r->d[7];

    if ((d7 & 0x00010000u) == 0u && (d7 & 0x00020000u) == 0u) {    /* 0x033504..0x033510 btst #$10,d7 ; bne.w $33538 ; btst #$11,d7 ; bne.w $33538 */
        /* 0x033514 (no capture reaches it yet, not counted) */
        r->d[0] = 0x006000B0u;                                     /* 0x033514 move.l #$6000b0,d0 */
        push_long(m, r, 0x00033520u);                              /* 0x03351A jsr $2ac20.l */
        if (Kk_02AC20(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x033520 beq.w $30ff6 */
            return 0;                                              /* exits to 0x030FF6 (stack untouched) */
        }
        push_long(m, r, 0x0003352Au);                              /* 0x033524 jsr $334d6.l */
        if (Kk_0334D6(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x03352A beq.w $30ff6 */
            return 0;                                              /* exits to 0x030FF6 (stack untouched) */
        }
        /* 0x03352E..0x033532 -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
        return -1;
    }

    push_long(m, r, 0x0003353Eu);                                  /* 0x033538 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x03353E beq.w $30fbc */
        return 0;                                                  /* exits to 0x030FBC (stack untouched) */
    }

    /* 0x033542..0x033570 (no capture reaches it yet, not counted) -> 0x02AA22 / 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}
