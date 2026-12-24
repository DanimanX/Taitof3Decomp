/* ROM 0x02A516: set D0 to -1 (0xFFFFFFFF) and return. */
#include "kk_auto.h"

int Kk_02A516(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    if (r->pc == 0x02A518u) goto L_02A518;
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02A516 moveq #$ff,d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
L_02A518:
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x02A518 rts */
    return 0;
}
