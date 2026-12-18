/* ROM 0x02EC66: pop return address into A4; if A2+0x2C projectile is active and D7 >= 0, return via jmp (A4), else roll attack or yield via 0x02A8A2. */
#include "kk_auto.h"

int Kk_02EC66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];

    r->a[4] = rd32(m, sp);                                         /* 0x02EC66 movem.l (a7)+,a4 */
    r->a[7] = sp + 4u;

    if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {           /* 0x02EC6A..0x02EC72 tst.b ([$2c,a2],$1) ; bmi.b $2ec8e */
        /* 0x02EC74 (no capture reaches it yet, not counted) -> 0x001FFA -> 0x02A9E0 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    if ((int32_t)r->d[7] >= 0) {                                   /* 0x02EC8E..0x02EC90 tst.l d7 ; bpl.b $2ec8c */
        return 0;                                                  /* 0x02EC8C jmp (a4) */
    }

    /* 0x02EC92 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
