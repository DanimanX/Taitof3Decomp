/* ROM 0x0C0080: predicate on the 16-bit field at A4+0x3A -- D0 = 0xFFFF when
 * the field is zero, 0x0000 when it is nonzero (only the low word of D0 is
 * rewritten, the high word is kept):
 *
 *   0C0080  tst.w   $3a(a4)        ; Z = (word at A4+0x3A == 0)
 *   0C0084  seq.b   d0             ; D0.b = 0xFF if Z else 0x00
 *   0C0086  ext.w   d0             ; D0.w = 0xFFFF or 0x0000
 *   0C0088  rts
 *
 * No memory is written and no other register changes. */
#include "ea_auto.h"

int Ea_0C0080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t field = rd16(m, a4 + 0x003Au);        /* 0x0C0080 tst.w $3a(a4) */

    /* 0x0C0084 seq.b d0 ; 0x0C0086 ext.w d0: only the low word is replaced */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (field == 0u ? 0x0000FFFFu : 0u);
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (field == 0u ? 0x0008u : 0x0004u));

    r->a[7] = sp + 4u;                             /* 0x0C0088 rts */
    return 0;
}
