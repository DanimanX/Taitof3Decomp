/* ROM 0x0C2922: script-VM predicate -- set D0's low word to 0xFFFF when the
 * signed word at A4+0x32 is zero or positive, to 0x0000 when it is negative
 * (spl + ext.w); the rest of D0 and every other register are untouched.
 *
 *   0C2922  tst.w $32(a4)
 *   0C2926  spl.b d0        ; N==0 (word >= 0) -> 0xFF, N==1 -> 0x00
 *   0C2928  ext.w d0        ; sign-extend that byte into D0's low word
 *   0C292A  rts
 *
 * Callers 0BFFB8 / 0BFFCE / 0C0044 jsr it as a condition test on the script
 * context at A4 and branch on Z; 0C19DE uses the same test mid-routine. */
#include "ea_auto.h"

int Ea_0C2922(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = rd16(m, r->a[4] + 0x32u);         /* 0x0C2922 tst.w $32(a4) */
    int8_t   b = (int16_t)w < 0 ? 0 : (int8_t)-1;  /* 0x0C2926 spl.b d0     */
    uint16_t v = (uint16_t)(int16_t)b;             /* 0x0C2928 ext.w d0     */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (v ? 0x0008u : 0x0004u));
    r->a[7] += 4u;                                 /* 0x0C292A rts */
    return 0;
}
