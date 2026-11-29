/* ROM 0x0AEE76: re-arm a script/object context at A4 -- store A0 (the
 * handler's own local record, A4+0x34) as the current pointer at A4+0x20 and
 * clear the 16-bit state counter at A4+0x44. It is the shared tail of the
 * 0AEE4E/0AEE80 handlers (they fall through into it after the `lea $34(a4),a0`).
 *
 *   0AEE76  move.l A0,$20(A4)
 *   0AEE7A  clr.w  $44(A4)
 *   0AEE7E  rts
 *
 * No register changes; only those two Work RAM fields move. */
#include "ea_auto.h"

int Ea_0AEE76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0AEE76 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x0AEE7A clr.w $44(a4) */

    r->a[7] = r->a[7] + 4u;                        /* 0x0AEE7E rts */
    return 0;
}
