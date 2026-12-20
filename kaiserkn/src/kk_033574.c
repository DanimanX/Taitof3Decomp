/* ROM 0x033574: AI range-dispatch state: for D2.w >= 0x78 call Kk_03332C (which yields 1 frame
 * at 0x000A86 via 0x02A8A2); branches for D2.w < 0x58 and 0x58 <= D2.w < 0x78 are not yet captured. */
#include "kk_auto.h"

int Kk_033574(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];

    if (r->pc != 0x033574u) {
        return -1;                  /* resumes inside 02A8A2 (no capture reaches it yet) */
    }

    if (d2w < 0x0058u) {                                            /* 0x033574..0x033578 cmpi.w #$58, d2 ; bcs.w $335a0 */
        /* 0x0335A0 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (d2w < 0x0078u) {                                            /* 0x03357C..0x033580 cmpi.w #$78, d2 ; bcs.w $335de */
        /* 0x0335DE (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0003358Au);                                   /* 0x033584 jsr $3332c.l */
    r->pc = 0x03332Cu;
    return Kk_03332C(m, r);
}
