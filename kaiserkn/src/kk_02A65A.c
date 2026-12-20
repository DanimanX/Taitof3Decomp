/* ROM 0x02A65A: restore D0-D1/A0-A1 from the stack and return (shared epilogue for 0x02A620). */
#include "kk_auto.h"

int Kk_02A65A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = rd32(m, sp + 0u);                                    /* 0x02A65A movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;

    r->a[7] += 4u;                                                 /* 0x02A65E rts */
    return 0;
}
