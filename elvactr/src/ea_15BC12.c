/* ROM 0x15BC12: install the ROM table 0x15BBD8 into A4+0xDA and copy the
 * table's first field word at +2 (0x0000) into A4+0xD8:
 *
 *   15BC12  lea.l   -0x3C(PC),A0        (A0 = 0x15BBD8)
 *   15BC16  move.l  A0,$DA(A4)
 *   15BC1A  move.w  $2(A0),$D8(A4)      (word from ROM 0x15BBDA)
 *   15BC20  rts
 *
 * Only A0, A4+0xD8 and A4+0xDA change. */
#include "ea_auto.h"

int Ea_15BC12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->a[0] = 0x0015BBD8u;                          /* 0x15BC12 lea.l $15bbd8(pc),a0 */
    wr32(m, a4 + 0x00DAu, r->a[0]);                 /* 0x15BC16 move.l a0,$da(a4) */
    wr16(m, a4 + 0x00D8u, rd16(m, r->a[0] + 2u));   /* 0x15BC1A move.w $2(a0),$d8(a4) */

    r->a[7] = sp + 4u;                              /* 0x15BC20 rts */
    return 0;
}
