/* ROM 0x02A500: set D0 to zero and return */
#include "kk_auto.h"

int Kk_02A500(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = 0;          /* 0x02A500 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->a[7] = r->a[7] + 4; /* 0x02A502 rts */
    return 0;
}
