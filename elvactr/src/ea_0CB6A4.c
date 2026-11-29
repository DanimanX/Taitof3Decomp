/* ROM 0x0CB6A4: per-frame tick for the A5+0x1C4A page band — pure relay, it
 * calls 0x0CB6AE (ages the A5+0x1C60/0x1C5E record counters, publishes the
 * A5+0x1C9E depth value and, when inside its window, emits an 18-byte record)
 * and then 0x0CB71E (window-sprite walk over the 0x0CB790 list). Nothing else
 * is touched: the only observable effects are the callees' plus the two
 * return addresses they push on the caller's stack.
 *
 *   0CB6A4  bsr.w $cb6ae          ; return address 0x0CB6A8
 *   0CB6A8  bsr.w $cb71e          ; return address 0x0CB6AC
 *   0CB6AC  rts */
#include "ea_auto.h"

int Ea_0CB6A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    push_long(m, r, 0x000CB6A8u);   /* 0x0CB6A4 bsr.w $cb6ae */
    Ea_0CB6AE(m, r);
    push_long(m, r, 0x000CB6ACu);   /* 0x0CB6A8 bsr.w $cb71e */
    Ea_0CB71E(m, r);

    r->a[7] = sp + 4u;              /* 0x0CB6AC rts */
    return 0;
}
