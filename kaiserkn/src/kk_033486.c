/* ROM 0x033486: update fighter status A2+0x67 via Kk_02A770 and exit to 0x030FBC if D2.w exceeds difficulty threshold table 0x03347E[A5+0x13BC]. */
#include "kk_auto.h"

int Kk_033486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0003348Cu);                                  /* 0x033486 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);                  /* 0x03348C..0x033490 move.w $13bc(a5),d0 ; add.w d0,d0 */
    d0w = rd16(m, 0x0003347Eu + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x033492 move.w $3347e(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((uint16_t)r->d[2] > d0w) {                                 /* 0x033496..0x033498 cmp.w d0,d2 ; bhi.w $30fbc */
        return 0;                                                  /* exits to 0x030FBC (stack untouched) */
    }

    /* 0x03349C..0x0334B2 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x000A86 (task yield) */
    return -1;
}
