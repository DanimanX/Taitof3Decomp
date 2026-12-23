/* ROM 0x02A618: debug input toggle/command check gated by A5+0x13CB (reads fighter input buffers via 0x02A5A2). */
#include "kk_auto.h"

int Kk_02A618(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x13CBu) == 0u) {                         /* 0x02A618 tst.b $13cb(a5) ; 0x02A61C bne.b $2a620 */
        r->pc = rd32(m, r->a[7]);                                  /* 0x02A61E rts */
        r->a[7] += 4u;
        return 0;
    }
    r->pc = 0x02A620u;                                             /* goes on in the next routine, which can yield */
    return Kk_02A620(m, r);
}
