/* ROM 0x0C2A20: object flag predicate -- returns -1 in D0.w when the signed word
 * at A4+0x38 is negative, 0 when it is zero or positive; the high half of D0 is
 * left alone (smi.b/ext.w only touch the low word) and the condition codes come
 * from the tst.w:
 *
 *   0C2A20  tst.w $38(a4)
 *   0C2A24  smi.b d0          ; 0xFF when N (word negative), else 0x00
 *   0C2A26  ext.w d0          ; sign-extend the byte into D0.w -> 0xFFFF/0x0000
 *   0C2A28  rts
 *
 * Only D0.w changes; no memory is written. */
#include "ea_auto.h"

int Ea_0C2A20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[4] + 0x38u);          /* 0x0C2A20 tst.w $38(a4) */
    uint8_t b = (int16_t)v < 0 ? 0xFFu : 0x00u;     /* 0x0C2A24 smi.b d0 */
    uint32_t w = (uint16_t)(int16_t)(int8_t)b;      /* 0x0C2A26 ext.w d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->a[7] += 4u;                                  /* 0x0C2A28 rts */
    return 0;
}
