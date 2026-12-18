/* ROM 0x0374FC: exit to 0x0367D6 when D6 >= 0 and D2.w > 0x40; otherwise enter yielding AI action loops (0x02A8A2/0x02A902/0x02A96A -> 0x000A86). */
#include "kk_auto.h"

int Kk_0374FC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    if ((int32_t)r->d[6] >= 0) {                                   /* 0x0374FC..0x0374FE tst.l d6 ; bpl.w $37534 */
        if ((uint16_t)r->d[2] > 0x0040u) {                         /* 0x037534..0x037538 cmpi.w #$40, d2 ; bhi.w $367d6 */
            return 0;                                              /* exits to 0x0367D6 (stack untouched) */
        }
        /* 0x03753C (no capture reaches it yet, not counted) -> 0x02A902 -> 0x02A8A2 -> 0x000A86 (task yield) */
        return -1;
    }

    /* 0x037502 (no capture reaches it yet, not counted) -> 0x02A770 / 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}
