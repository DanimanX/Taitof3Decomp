/* ROM 0x0BE4A8: add offsets from A4+0xE2 and A4+0xE4 to values at A4+0xA0 and A4+0xA4, store results at A4+0xBA and A4+0xBE. */
#include "ea_auto.h"

int Ea_0BE4A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a4 + 0xA0u);                    /* 0x0BE4A8 move.w $a0(a4),d0 */
    v += rd16(m, a4 + 0xE2u);                   /* 0x0BE4AC add.w $e2(a4),d0 */
    wr16(m, a4 + 0xBAu, v);                     /* 0x0BE4B0 move.w d0,$ba(a4) */

    v = rd16(m, a4 + 0xA4u);                    /* 0x0BE4B4 move.w $a4(a4),d0 */
    v += rd16(m, a4 + 0xE4u);                   /* 0x0BE4B8 add.w $e4(a4),d0 */
    wr16(m, a4 + 0xBEu, v);                     /* 0x0BE4BC move.w d0,$be(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;      /* move.w keeps the high word of D0 */

    r->a[7] = sp + 4u;                          /* 0x0BE4C0 rts pops the return address */
    return 0;
}