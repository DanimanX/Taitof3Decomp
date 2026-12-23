/* ROM 0x0086E8: test menu, FACTORY SETTING (record at 0x007E04): asks SURE ? with the list 0x0086F8, printed by 0x009264 */
#include "kk_auto.h"

int Kk_0086E8(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x000086E8u: goto L_0086E8;
    case 0x000086F6u: goto L_0086F6;
    default: return -1;
    }

L_0086E8:
    r->a[0] = 0x0061CB32u;                                             /* 0x0086E8 lea.l $61cb32.l, a0 */
    r->a[1] = 0x000086F8u;                                             /* 0x0086EE lea.l $86f8(pc), a1 */
    push_long(m, r, 0x000086F6u);                                      /* 0x0086F2 jsr $9264(pc) */
    r->pc = 0x00009264u;
    return 0;
L_0086F6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0086F6 rts  */
    return 0;
}
