/* ROM 0x0C2904: probe the signed word at A4+0x30 and return its "plus" flag
 * in D0's low word: 0xFFFF when the word is non-negative (N==0), else 0x0000.
 *
 *   0C2904  tst.w $30(a4)
 *   0C2908  spl.b d0          ; byte = 0xFF if plus (N==0), else 0x00
 *   0C290A  ext.w d0          ; sign-extend that byte into the low word
 *   0C290C  rts
 *
 * Only D0's low word changes; the high word of D0 and every other register
 * are preserved. No memory is written. */
#include "ea_auto.h"

int Ea_0C2904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t w;
    uint8_t b;

    w = rd16(m, r->a[4] + 0x30u);                   /* 0x0C2904 tst.w $30(a4) */

    b = (w & 0x8000u) ? 0x00u : 0xFFu;              /* 0x0C2908 spl.b d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)b;

    /* 0x0C290A ext.w d0: sign-extend the byte into D0's low word */
    d0 = (d0 & 0xFFFF0000u) | ((b & 0x80u) ? (0xFF00u | (uint32_t)b) : (uint32_t)b);
    r->d[0] = d0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((b & 0x80u) ? 0x0008u : 0x0004u));

    r->a[7] = r->a[7] + 4u;                         /* 0x0C290C rts */
    return 0;
}
