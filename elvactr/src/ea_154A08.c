/* ROM 0x154A08: spawn gate. While the countdown word at A5-0x60D6 is below 8
 * (signed), call 0x0B9C36, which steps through the 0x10-byte spawn-record
 * table at A5-0x866 by a random amount and publishes the picked record (or
 * clears A5-0x868); at 8 or more it does nothing at all and just returns. */
#include "ea_auto.h"

int Ea_154A08(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    if ((int16_t)rd16(m, r->a[5] - 0x60D6u) >= 8) {  /* 0x154A08 cmpi.w #8,-0x60D6(a5) */
        r->a[7] = sp + 4u;                           /* 0x154A0E bge.w -> 0x154A18 rts */
        return 0;
    }

    push_long(m, r, 0x00154A18u);                    /* 0x154A12 jsr $0B9C36.l (ret = 0x154A18) */
    Ea_0B9C36(m, r);                                 /* callee pops the jsr return address */
    r->a[7] = sp + 4u;                               /* 0x154A18 rts pops the caller's PC */
    return 0;
}
